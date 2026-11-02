#!/usr/bin/env python3
"""Create the labels, milestones, issues and project board for the STM32 Synth repo.

Usage (run from the repo folder):
    python planning/create_github_items.py            # dry run: prints the plan, changes nothing
    python planning/create_github_items.py --apply    # creates everything on GitHub

Safe to rerun: anything that already exists (matched by name or title) is skipped.
Needs: GitHub CLI (gh) logged in with the 'project' scope.
"""
import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

OWNER = "abdul23saboor"
REPO_NAME = "engr844_stm32_synth"
REPO = f"{OWNER}/{REPO_NAME}"
PROJECT_TITLE = "STM32 Synth"

HERE = Path(__file__).resolve().parent
TICKETS_DIR = HERE / "tickets"
REF_RE = re.compile(r"\bT(\d{2})\b")   # ticket references like T05 in issue text
SELF_TOKEN = "{{SELF}}"                # replaced with this issue's own number


# ---------------------------------------------------------------- file parsing

def parse_value(raw):
    raw = raw.strip()
    if raw.startswith("[") and raw.endswith("]"):
        inner = raw[1:-1].strip()
        return [x.strip().strip('"') for x in inner.split(",") if x.strip()]
    if len(raw) >= 2 and raw[0] == raw[-1] == '"':
        return raw[1:-1]
    return raw


def load_yaml_list(path):
    """Tiny parser for our simple 'list of key: value' YAML files."""
    items, cur = [], None
    for line in path.read_text(encoding="utf-8").splitlines():
        s = line.strip()
        if not s or s.startswith("#"):
            continue
        if s.startswith("- "):
            cur = {}
            items.append(cur)
            s = s[2:]
        key, _, val = s.partition(":")
        cur[key.strip()] = parse_value(val)
    return items


def load_tickets():
    tickets = []
    for path in sorted(TICKETS_DIR.glob("T*.md")):
        text = path.read_text(encoding="utf-8")
        parts = text.split("---", 2)
        if len(parts) < 3 or parts[0].strip():
            sys.exit(f"ERROR: {path.name} has no front matter block")
        meta = {}
        for line in parts[1].strip().splitlines():
            key, _, val = line.partition(":")
            meta[key.strip()] = parse_value(val)
        meta["body"] = parts[2].lstrip("\n")
        meta["file"] = path.name
        tickets.append(meta)
    return tickets


def validate(tickets, labels, milestones):
    label_names = {l["name"] for l in labels}
    ms_titles = {m["title"] for m in milestones}
    ids = [t["id"] for t in tickets]
    problems = []
    if len(ids) != len(set(ids)):
        problems.append("duplicate ticket ids")
    for t in tickets:
        if not t["file"].startswith(t["id"]):
            problems.append(f"{t['file']}: id {t['id']} does not match file name")
        for l in t["labels"]:
            if l not in label_names:
                problems.append(f"{t['id']}: unknown label '{l}'")
        if t["milestone"] not in ms_titles:
            problems.append(f"{t['id']}: unknown milestone '{t['milestone']}'")
        for d in t["depends_on"]:
            if d not in ids:
                problems.append(f"{t['id']}: depends on unknown ticket {d}")
        for m in REF_RE.finditer(t["body"]):
            if f"T{m.group(1)}" not in ids:
                problems.append(f"{t['id']}: text mentions unknown ticket T{m.group(1)}")
        if SELF_TOKEN not in t["body"]:
            problems.append(f"{t['id']}: missing {SELF_TOKEN} in the branch line")
    if problems:
        sys.exit("ERROR: ticket files have problems:\n  " + "\n  ".join(problems))


def issue_title(t):
    return f"{t['id']} - {t['title']}"


def resolve_body(body, own_number, id_to_number):
    body = body.replace(SELF_TOKEN, f"#{own_number}")
    def repl(m):
        tid = f"T{m.group(1)}"
        return f"#{id_to_number[tid]}" if tid in id_to_number else m.group(0)
    return REF_RE.sub(repl, body)


# ---------------------------------------------------------------- gh helpers

def gh(args):
    try:
        r = subprocess.run(["gh", *args], capture_output=True, text=True,
                           encoding="utf-8", errors="replace")
    except FileNotFoundError:
        sys.exit("ERROR: 'gh' (GitHub CLI) not found. Install it and log in first.")
    if r.returncode != 0:
        raise RuntimeError(f"gh {' '.join(args)}\n{r.stderr.strip()}")
    return r.stdout


def gh_json(args):
    out = gh(args).strip()
    return json.loads(out) if out else None


def write_temp(text):
    f = tempfile.NamedTemporaryFile("w", encoding="utf-8", suffix=".md", delete=False)
    f.write(text)
    f.close()
    return f.name


# ---------------------------------------------------------------- main steps

def check_auth():
    r = subprocess.run(["gh", "auth", "status"], capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    out = r.stdout + r.stderr
    if r.returncode != 0:
        sys.exit("ERROR: gh is not logged in. Run: gh auth login")
    if "project" not in out:
        sys.exit("ERROR: gh token lacks the 'project' scope. Run: gh auth refresh -s project")
    gh(["repo", "view", REPO, "--json", "name"])
    print(f"OK  gh logged in, 'project' scope present, repo {REPO} found")


def do_labels(labels, apply):
    existing = {l["name"] for l in gh_json(["label", "list", "--repo", REPO,
                                            "--limit", "200", "--json", "name"])}
    print("\nLABELS")
    for l in labels:
        if l["name"] in existing:
            print(f"  skip    {l['name']} (already exists)")
            continue
        print(f"  create  {l['name']}")
        if apply:
            gh(["label", "create", l["name"], "--repo", REPO,
                "--color", l["color"], "--description", l["description"]])


def do_milestones(milestones, apply):
    existing = {m["title"] for m in gh_json(
        ["api", f"repos/{REPO}/milestones?state=all&per_page=100"]) or []}
    print("\nMILESTONES")
    for m in milestones:
        if m["title"] in existing:
            print(f"  skip    {m['title']} (already exists)")
            continue
        print(f"  create  {m['title']}")
        if apply:
            gh(["api", f"repos/{REPO}/milestones", "-X", "POST",
                "-f", f"title={m['title']}", "-f", f"description={m['description']}"])


def do_issues(tickets, apply):
    """Returns {ticket id: (number, url)} for every ticket that has an issue."""
    listed = gh_json(["issue", "list", "--repo", REPO, "--state", "all",
                      "--limit", "500", "--json", "number,title,url,body"]) or []
    by_id = {}
    for iss in listed:
        m = re.match(r"^(T\d{2}) - ", iss["title"])
        if m:
            by_id[m.group(1)] = iss

    print("\nISSUES")
    result, needs_links = {}, []
    for t in tickets:
        if t["id"] in by_id:
            iss = by_id[t["id"]]
            result[t["id"]] = (iss["number"], iss["url"])
            print(f"  skip    #{iss['number']} {issue_title(t)} (already exists)")
            if SELF_TOKEN in (iss.get("body") or ""):
                needs_links.append(t)       # created earlier but never linked
            continue
        print(f"  create  {issue_title(t)}  [{', '.join(t['labels'])}] -> {t['milestone']}")
        if apply:
            path = write_temp(t["body"])
            try:
                args = ["issue", "create", "--repo", REPO, "--title", issue_title(t),
                        "--body-file", path, "--milestone", t["milestone"]]
                for l in t["labels"]:
                    args += ["--label", l]
                url = gh(args).strip().splitlines()[-1]
            finally:
                os.remove(path)
            number = int(url.rstrip("/").split("/")[-1])
            result[t["id"]] = (number, url)
            needs_links.append(t)
            print(f"          -> #{number}")

    # Second pass: turn T05-style references into real #links (numbers exist now).
    print("\nLINKS (T05 -> #5 style references, and 'Closes #N')")
    id_to_number = {k: v[0] for k, v in result.items()}
    if not apply:
        print(f"  would fill links in {len(tickets) - len(by_id)} new issue(s) after creating them")
        return result
    for t in needs_links:
        number = result[t["id"]][0]
        path = write_temp(resolve_body(t["body"], number, id_to_number))
        try:
            gh(["issue", "edit", str(number), "--repo", REPO, "--body-file", path])
        finally:
            os.remove(path)
        print(f"  linked  #{number} {t['id']}")
    if not needs_links:
        print("  nothing to link")
    return result


def do_project(tickets, issues, apply):
    print("\nPROJECT BOARD")
    projects = (gh_json(["project", "list", "--owner", OWNER, "--format", "json",
                         "--limit", "100"]) or {}).get("projects", [])
    proj = next((p for p in projects if p.get("title") == PROJECT_TITLE), None)
    if proj:
        print(f"  skip    '{PROJECT_TITLE}' (already exists, #{proj['number']})")
    else:
        print(f"  create  '{PROJECT_TITLE}'")
        if not apply:
            print(f"  would add {len(tickets)} issues with status Todo")
            return
        proj = gh_json(["project", "create", "--owner", OWNER,
                        "--title", PROJECT_TITLE, "--format", "json"])
    if not apply:
        print("  would add any missing issues with status Todo")
        return

    num, pid = str(proj["number"]), proj["id"]
    try:
        gh(["project", "link", num, "--owner", OWNER, "--repo", REPO_NAME])
        print("  linked  board to the repo")
    except RuntimeError as e:
        print(f"  WARN    could not link board to repo (link it on GitHub): {e}")

    fields = gh_json(["project", "field-list", num, "--owner", OWNER,
                      "--format", "json", "--limit", "100"])["fields"]
    status = next(f for f in fields if f["name"] == "Status")
    todo = next(o for o in status["options"] if o["name"].lower() in ("todo", "to do"))

    items = gh_json(["project", "item-list", num, "--owner", OWNER,
                     "--format", "json", "--limit", "500"]).get("items", [])
    on_board = {(it.get("content") or {}).get("url") for it in items}

    for t in tickets:
        number, url = issues[t["id"]]
        if url in on_board:
            print(f"  skip    #{number} (already on the board)")
            continue
        item = gh_json(["project", "item-add", num, "--owner", OWNER,
                        "--url", url, "--format", "json"])
        gh(["project", "item-edit", "--id", item["id"], "--project-id", pid,
            "--field-id", status["id"], "--single-select-option-id", todo["id"]])
        print(f"  added   #{number} {t['id']} -> {todo['name']}")
    print(f"  board:  {proj.get('url', '(see your GitHub profile > Projects)')}")


def main():
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true", help="actually create things on GitHub")
    ap.add_argument("--offline", action="store_true", help="only check the files, no gh calls")
    args = ap.parse_args()

    labels = load_yaml_list(HERE / "labels.yml")
    milestones = load_yaml_list(HERE / "milestones.yml")
    tickets = load_tickets()
    validate(tickets, labels, milestones)
    print(f"OK  files: {len(labels)} labels, {len(milestones)} milestones, {len(tickets)} tickets")

    if args.offline:
        for t in tickets:
            print(f"  {issue_title(t)}  [{', '.join(t['labels'])}] -> {t['milestone']}")
        return

    mode = "APPLY (creating on GitHub)" if args.apply else "DRY RUN (nothing will change)"
    print(f"MODE {mode}")
    check_auth()
    do_labels(labels, args.apply)
    do_milestones(milestones, args.apply)
    issues = do_issues(tickets, args.apply)
    do_project(tickets, issues, args.apply)
    print("\nDONE" if args.apply else "\nDRY RUN DONE. Rerun with --apply to create everything.")


if __name__ == "__main__":
    try:
        main()
    except RuntimeError as e:
        sys.exit(f"\nERROR from gh:\n{e}\n\nFix the problem and rerun; finished steps are skipped.")
