"""Reconcile a staged personal Vortex folder with the build, without including user data."""
from pathlib import Path
from functools import cache
import csv,hashlib,os,sys,stat,re
base=Path(__file__).resolve().parents[1]
name=sys.argv[1] if len(sys.argv)>1 else 'Vortex-0.5.0'
if not re.fullmatch(r"Vortex-[a-zA-Z0-9.]+",name):raise ValueError(name)
dest=base/'out'/name
build=base/'build'
release=build/'Release'
checks=release/'verification'
sources={}
@cache
def regular(path):
    if path.lstat().st_file_attributes & stat.FILE_ATTRIBUTE_REPARSE_POINT:
        raise ValueError(f'Linked path {path}')
def digest(path):
    regular(path)
    with path.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest().upper()
def add(key,origin):
    if key in sources:raise ValueError(key)
    sources[key]=origin
def tree(directory):
    regular(directory)
    for file in directory.iterdir():
        regular(file)
        if file.is_dir():yield from tree(file)
        else:yield file
regular(dest.parent);regular(dest)
for filename in ('Vortex.exe','sfizz.dll','libwinpthread-1.dll'):add(filename,release/filename)
add('Start here.txt',base/'START-HERE.md')
add('Sound catalog.csv',checks/'Sound catalog.csv')
for folder in ('Sounds','Processors'):
    for file in tree(build/folder):add(str(file.relative_to(build)),file)
with (base/'scripts/bank.csv').open(encoding='utf-8-sig',newline='') as stream:
    rows=list(csv.DictReader(stream))
    for row in rows:
        f=build/'Airwindows'/(row['name']+'64.dll')
        if digest(f)!=row['sha256'].upper():raise ValueError(f.name)
        add(str(f.relative_to(build)),f)
if len(rows)!=100:raise ValueError("Incomplete effects")
for file in ('bank.txt','interface.txt','results.txt','sounds.txt','stock.txt','live-editor.txt','library.txt','browser.txt','performance.txt','release04.txt','release05.txt'):add('Checks\\'+file,checks/file)
for file in ('Library.vtxsong','Library.wav','Surge.vtxsong','Surge.wav','Violet Hours.vtxsong','Singularity05.vtxsong','Singularity05.wav','Violet Hours.wav','score.mid'):add('Examples\\'+file,checks/file)
for view in ('Arrange','Automation','Filter','Inserts','Mixer','Pads','Start','Synth','Voicing','Piano','Library','AI','Edit','Pattern1','Pattern2','Pattern3','EQ','Dynamics','Singularity','Inserts05','Projects05'):add('Previews\\'+view+'.png',release/'views'/(view+'.png'))
for f in ('docs/SourceIndex.csv','docs/NativeCatalog.csv','docs/SoundLibrary.md','scripts/instruments.lock.json','third_party/music/sfizz-license','third_party/music/tsf.h'):
    add('Notices\\'+Path(f).name,base/f)
for f,source in {'WebView2-LICENSE.txt':'third_party/webview2/LICENSE.txt','WebView2-NOTICE.txt':'third_party/webview2/NOTICE.txt','Airwindows.txt':'docs/Airwindows-LICENSE.txt','JUCE.md':'third_party/JUCE/LICENSE.md','Granite.txt':'third_party/granite/LICENSE','FST.txt':'third_party/fst/LICENSE','VST3.txt':'third_party/JUCE/modules/juce_audio_processors_headless/format_types/VST3_SDK/LICENSE.txt','Effects.csv':'scripts/bank.csv'}.items():
    add('Notices\\'+f,base/source)
manifest=dest/'Files.csv'
data=[]
for key in sorted(sources,key=str.casefold):
    file=dest/key
    for parent in file.parents:
        if parent==dest:break
        regular(parent)
    sha=digest(file)
    if sha!=digest(sources[key]):raise ValueError(f'Staged content differs from verified source at {key}')
    data.append((key,sha,file.stat().st_size))
if manifest.exists():
    regular(manifest)
    with manifest.open(encoding="utf-8-sig",newline='') as stream:
        captured=[(r['Path'],r['SHA256'],int(r['Size'])) for r in csv.DictReader(stream)]
    if sorted(captured)!=sorted(data):raise ValueError("Existing manifest mismatch")
else:
    temp=build/(name+'-Files.csv.part')
    with temp.open('w',encoding="utf-8",newline='') as stream:
        writer=csv.writer(stream,quoting=csv.QUOTE_ALL)
        writer.writerow(['Path','SHA256','Size'])
        writer.writerows(data)
    temp.rename(manifest)
print(f'Checked {len(data)} files from verified build inputs. {sum(r[2] for r in data):,} bytes. Manifest SHA256 {digest(manifest)}')
