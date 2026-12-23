"""Exercise the game object using GCC ms_abi and a mock desk on Linux with real EGL OpenGL."""
from pathlib import Path
import struct
import subprocess as sp,os,re
src=Path('api.h').read_text()
names=[k.split('.')[1] for k in Path('imports.def').read_text().splitlines()[1:]]
Path('aliases.txt').write_text(''.join(f'{k} Mock{k}\n' for k in names))
sp.check_call(['objcopy','--redefine-syms=aliases.txt','game.o','host.o'])
code='';ifs=''
for ret,name,params in re.findall(r'static (\w+) \(\*(\w+)\)\(([^)]+)\);',src):
 args=[] if params=='void' else params.split(',')
 signature=','.join(f'{a} v{j}' for j,a in enumerate(args))
 code+=f'MS {ret} test{name}({signature})'+'{'+f'return (({ret}(*)({params}))eglGetProcAddress("gl{name}"))('+','.join(f'v{j}' for j in range(len(args)))+');}\n'
 ifs+=f' if(!strcmp(k,"gl{name}"))return (void*)&test{name};\n'
code+='MS void* MockwglGetProcAddress(const char *k){\n'+ifs+'return NULL;}\n'
Path('shims.h').write_text(code)
sp.check_call(['gcc','-O2','-maccumulate-outgoing-args','shim.c','host.o','-o','shim','-l:libEGL.so.1','-lm'])
from tempfile import TemporaryDirectory
with TemporaryDirectory() as folder:
 def exercise(step):
  sp.check_call(['./shim',step],env={**os.environ,'EGL_PLATFORM':'surfaceless','FRIENDS_TEST_SLOT':folder})
 slot=Path(folder)/'Eight.sav'
 exercise("play")
 old=slot.read_bytes()
 assert len(old)>600 and not (Path(folder)/'Eight.tmp').exists()
 # Transition saves at the TV switch, exit saves walking towards the table.
 beat,peek,tries,seconds,x,y,yaw,pitch=struct.unpack('<3i5f',old[-76:-44])
 assert (beat,peek,tries)==(2,0,0) and seconds>0 and -2.56<y<-2.4
 exercise("resume")
 assert slot.read_bytes()==old
 magic=(0x5150534).to_bytes(4,'little')
 assert old.count(magic)==1
 native=old
 old=old[:-16]
 prev=old.replace(magic,(0x5150533).to_bytes(4,'little'))
 slot.write_bytes(prev)
 exercise("resume")
 assert slot.read_bytes()==prev
 old=old[:-20]
 last=old.replace(magic,(0x5150532).to_bytes(4,'little'))
 slot.write_bytes(last)
 exercise("resume")
 assert slot.read_bytes()==last
 v9=old[:-8].replace(magic,(0x5150531).to_bytes(4,'little'))
 slot.write_bytes(v9)
 exercise("resume")
 assert slot.read_bytes()==v9
 v8=old[:-40].replace(magic,(0x5150530).to_bytes(4,'little'))
 slot.write_bytes(v8)
 exercise("resume")
 assert slot.read_bytes()==v8
 print('PASS previous development save accepted without rewriting')
 prior=old[:-68].replace(magic,(0x5150529).to_bytes(4,'little'))
 slot.write_bytes(prior)
 exercise("resume")
 assert slot.read_bytes()==prior
 print('PASS V0.7 save accepted without overwriting original bytes')
 slot.write_bytes(old[:118])
 exercise("broken")
 clean=slot.read_bytes()
 assert len(clean)==len(native) and clean!=native
 exercise("resume")
 assert slot.read_bytes()==clean
 print('PASS autosave in opening, resume, truncated save rejected, fresh save reloaded')
