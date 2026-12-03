import pathlib,sys,time,subprocess,json,datetime,re
p=pathlib.Path(sys.argv[1]); stamp=datetime.datetime.now().strftime('%Y%m%d-%H%M%S'); out=p/('guided-'+stamp+'.jsonl'); source=p/'visible-uart.log'
f=source.open(); f.seek(0,2)
def say(msg):
    print('\n'+msg,flush=True)
    try: subprocess.Popen(['/usr/bin/say','-r','205',msg],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    except OSError: pass
def read():
    events=[]
    while True:
        pos=f.tell(); l=f.readline()
        if not l or not l.endswith('\n'):
            f.seek(pos); break
        m=re.search(r'\b(NoteOn|NoteOff|Volume|Heartbeat) (\S+)',l)
        if m: events.append((m[1],m[2],l.strip()))
    return events
results=[]; last_hb=time.monotonic()
def record(name,ok,detail,ev):
    r=dict(test=name,passed=ok,detail=detail,events=ev,time=datetime.datetime.now().astimezone().isoformat())
    results.append(r)
    with out.open('a') as h: h.write(json.dumps(r)+'\n')
    say(('Pass. ' if ok else 'Not verified. ')+name+'. '+detail)
    time.sleep(1.3)
def watch(name,prompt,seconds,check):
    read(); say(prompt); end=time.monotonic()+seconds; ev=[]
    while time.monotonic()<end:
        ev.extend(read()); done,detail=check(ev)
        if done: record(name,True,detail,[x[2] for x in ev if x[0]!='Heartbeat']); return
        time.sleep(.12)
    done,detail=check(ev); record(name,done,detail,[x[2] for x in ev if x[0]!='Heartbeat'])
say('ENGR 844 guided test. Get ready. Keep the buttons released. Starting in five seconds.')
time.sleep(5)
for i,note in enumerate(['C4','D4','E4','F4','G4','A4','B4','C5'],1):
    def check(ev,note=note):
        on=False
        for typ,val,line in ev:
            if val==note and typ=='NoteOn': on=True
            if on and val==note and typ=='NoteOff': return True,'Press and release received.'
        return False,'Missing expected press or release.'
    watch('B'+str(i)+' '+note,'Button '+str(i)+'. Press, hold one second, then release.',9,check)
def chord(ev):
    held=set(); overlap=False; released=set()
    for typ,val,line in ev:
        if val not in ('C4','E4'): continue
        if typ=='NoteOn':
            held.add(val)
            if held=={'C4','E4'}: overlap=True
        if typ=='NoteOff':
            held.discard(val); released.add(val)
    return overlap and released=={'C4','E4'} and not held, 'Both notes overlapped and released.' if overlap and released=={'C4','E4'} and not held else 'Overlap or release not observed.'
watch('Two-button overlap','Press buttons one and three together. Hold two seconds. Release both.',12,chord)
orientation=None
for pct in [0,25,50,75,100,50]:
    name='Knob '+str(pct)+' percent'
    prompt='Turn knob fully counterclockwise. Move away then back if already there.' if pct==0 else ('Turn knob fully clockwise.' if pct==100 else 'Turn knob to '+str(pct)+' percent of its mechanical travel.')
    read(); say(prompt+' Hold it still.'); ev=[]; end=time.monotonic()+10; latest=None; changed_at=None
    while time.monotonic()<end:
        batch=read(); ev.extend(batch)
        for typ,val,line in batch:
            if typ=='Volume': latest=int(val); changed_at=time.monotonic()
        if latest is not None and changed_at is not None and time.monotonic()-changed_at>=2.0:
            if orientation is None and pct==0 and (latest<=26 or latest>=229): orientation=1 if latest<=26 else -1
            target=round(255*(pct if orientation==1 else 100-pct)/100) if orientation else None
            if target is not None and abs(latest-target)<=26: break
        time.sleep(.12)
    if orientation is None and pct==0 and latest is not None and (latest<=26 or latest>=229): orientation=1 if latest<=26 else -1
    target=round(255*(pct if orientation==1 else 100-pct)/100) if orientation else None
    ok=latest is not None and target is not None and abs(latest-target)<=26 and time.monotonic()-changed_at>=2.0
    record(name,ok,('No new volume packet.' if latest is None else f'Last volume {latest} of 255. '+(f'Target {target}, tolerance 26.' if target is not None else 'Direction not established.')),[x[2] for x in ev if x[0]!='Heartbeat'])
passed=sum(r['passed'] for r in results); summary=dict(total=len(results),passed=passed,percent=round(100*passed/len(results),1),orientation=orientation)
with out.open('a') as h: h.write(json.dumps(summary)+'\n')
say(f'Test complete. {passed} of {len(results)} passed. {summary["percent"]} percent. Results saved.')
print(out,flush=True)
