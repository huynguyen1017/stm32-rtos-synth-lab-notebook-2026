import serial,time,pathlib,sys
sys.path.insert(0,str(pathlib.Path(sys.argv[1])/'pc'))
from sniff import decode_message
p=pathlib.Path(sys.argv[2]); buf=bytearray(); start=time.monotonic(); hb=0
with serial.Serial('/dev/cu.usbmodem11103',115200,timeout=.2) as s, (p/'visible-uart.log').open('a',buffering=1) as f, (p/'visible-raw.bin').open('ab',buffering=0) as raw:
 print('ENGR844 CONTROLLER LIVE | Press B1-B8 or turn knob | Ctrl+C stops',flush=True)
 print('USB serial 115200 | C4 D4 E4 F4 G4 A4 B4 C5 | volume 0-255',flush=True)
 while time.monotonic()-start<600:
  b=s.read(s.in_waiting or 1)
  if not b: continue
  raw.write(b); buf.extend(b)
  while len(buf)>=4:
   if buf[0]!=165: del buf[0]; continue
   pkt=bytes(buf[:4]); result=decode_message(pkt)
   if result.startswith('ERROR'): del buf[0]
   else: del buf[:4]
   line=f'{time.monotonic()-start:8.2f}s  {pkt.hex(" ")}  {result}'; f.write(line+'\n')
   if result.startswith('Heartbeat'):
    hb+=1
    if hb%20: continue
   print(line,flush=True)
