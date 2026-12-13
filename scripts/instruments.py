"""Prepare the personal, pinned Windows sound library. No system installs."""
from pathlib import Path
import json,hashlib,tarfile,zipfile,subprocess,shutil,sys,urllib.request
root=Path(__file__).resolve().parents[1]
vault=root/'local/acquire'
dest=root/'build/Sounds'
third=root/'third_party/music'
plugins=root/'build/Processors'
for folder in (vault,dest,third,plugins):folder.mkdir(exist_ok=True,parents=True)
lock=json.loads((root/'scripts/instruments.lock.json').read_text())
def sha(f):
    with f.open('rb') as stream:return hashlib.file_digest(stream,'sha256').hexdigest()
def take(name):
    ref=lock[name]; f=vault/name
    if not f.exists():
        req=urllib.request.Request(ref['url'],headers={'User-Agent':'Vortex local music library'})
        tmp=f.with_suffix('.part')
        with urllib.request.urlopen(req,timeout=120) as src,tmp.open('wb') as out:shutil.copyfileobj(src,out)
        if sha(tmp)!=ref['sha256']:raise RuntimeError('Check upstream content '+name)
        tmp.replace(f)
    if f.stat().st_size!=ref['size'] or sha(f)!=ref['sha256']:raise RuntimeError(name)
    return f
def put(where,name,src):
    p=(where/name).resolve()
    if not p.is_relative_to(where.resolve()):raise ValueError(name)
    p.parent.mkdir(exist_ok=True,parents=True)
    with p.open('wb') as out:shutil.copyfileobj(src,out)
for name in ('tsf.h','sfizz.h','sfizz_message.h','sfizz-license'):shutil.copyfile(take(name),third/name)
with zipfile.ZipFile(take('sfizz.zip')) as z:
    for name in ('bin/Release/sfizz.dll','lib/Release/sfizz.lib'):put(third,Path(name).name,z.open(name))
shutil.copyfile(take("generaluser.sf2"),dest/'GeneralUser GS.sf2')
shutil.copyfile(take('GeneralUser-LICENSE.txt'),dest/'GeneralUser-LICENSE.txt')
if '--deps' in sys.argv:sys.exit()
print('Preparing FluidR3',flush=True)
subprocess.run(['tar.exe','-xf',str(take('fluid.deb')),'-C',str(vault),'data.tar.xz'],check=True)
with tarfile.open(vault/'data.tar.xz','r|xz') as z:
    for i in z:
        if not i.isfile():continue
        if i.name.endswith('.sf2'):put(dest,'FluidR3 GM.sf2',z.extractfile(i))
        elif i.name.endswith('/copyright'):put(dest,'FluidR3-LICENSE.txt',z.extractfile(i))
print('Preparing Virtual Playing Orchestra and Surge XT',flush=True)
for name in ['waves.zip','standard.zip','performance.zip','surge.zip']:
    with zipfile.ZipFile(take(name)) as z:
        for item in z.infolist():
            if item.is_dir() or item.filename.lower().endswith(('.exe','.clap')):continue
            put(plugins if name=='surge.zip' else dest,item.filename,z.open(item))
shutil.copyfile(take('surge-license'),plugins/'Surge Synth Team/LICENSE.txt')
print('Preparing Salamander',flush=True)
with tarfile.open(take('Salamander.tar.bz2'),'r|bz2') as z:
    for item in z:
        if item.isfile():put(dest/'Salamander',item.name,z.extractfile(item))
(dest/'Salamander'/'Attribution.txt').write_text('Salamander Drumkit by Alexander Holm, CC BY-SA 3.0\nhttps://archive.org/details/SalamanderDrumkit\nhttps://creativecommons.org/licenses/by-sa/3.0/\nOriginal files retained.\n')
print('Complete',flush=True)
