import pathlib,sys,time,re,json,subprocess,datetime
p=pathlib.Path(sys.argv[1]); f=(p/'visible-uart.log').open(); f.seek(0,2); dest=p/('knob-retest-'+datetime.datetime.now().strftime('%H%M%S')+'.jsonl')
def speak(s):
 print(s,flush=True)
 subprocess.run(['/usr/bin/say','-r','210',s],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
for pct,target in [(25,64),(50,128),(75,191),(50,128)]:
 speak(f'Turn knob to volume {target}, approximately {pct} percent. Hold there for two seconds.')
 start=time.monotonic(); last=None; changed=None; ev=[]; ok=False
 while time.monotonic()-start<23:
  pos=f.tell(); l=f.readline()
  if not l or not l.endswith('\n'):
   f.seek(pos)
   if last is not None and abs(last-target)<=13 and time.monotonic()-changed>=2:
    ok=True; break
   time.sleep(.1); continue
  m=re.search(r' Volume (\d+)',l)
  if m:
   last=int(m[1]); changed=time.monotonic(); ev.append(l.strip()); print(f'Current {last} | target {target} | acceptable {target-13} to {target+13}',flush=True)
 result={'target':target,'percent_position':pct,'value':last,'passed':ok,'tolerance':13,'events':ev}
 with dest.open('a') as h: h.write(json.dumps(result)+'\n')
 speak(('Pass. ' if ok else 'Target not verified. ')+('Last volume '+str(last) if last is not None else 'No fresh reading')+'.')
speak('Intermediate knob retest complete. Leave knob in the middle.')
