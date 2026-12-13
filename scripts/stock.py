"""Register only Vortex's private builds. Run after the x64 Release build."""
from pathlib import Path
import shutil, subprocess, xml.etree.ElementTree as ET
base=Path(__file__).resolve().parents[1]
root=base/'build/Processors'
lsp=base/'third_party/lsp'
stage=root/'Linux Studio Plugins'
dst=stage/'LSP.vst3/Contents/x86_64-win'
dst.mkdir(exist_ok=True, parents=True)
shutil.copyfile(lsp/'.build/target/lsp-plugin-fw/lsp-plugins-vst3.dll',dst/'LSP.vst3')
for name in ('COPYING','COPYING.LESSER'):shutil.copyfile(lsp/name,stage/name)
runtime=base/'local/toolchain/mingw64/bin/libwinpthread-1.dll'
for dest in [dst,base/'build/Release',base/'build/Debug']:
    if dest.is_dir():shutil.copyfile(runtime,dest/runtime.name)
doc=ET.Element("plugins")
for i,path in enumerate([stage/'LSP.vst3',root/'Surge Synth Team/Surge XT.vst3',root/'Surge Synth Team/Surge XT Effects.vst3']):
    out=base/f'build/stock{i}.xml'
    subprocess.run([str(base/'build/Release/Vortex.exe'),'--probe',str(path),str(out)],timeout=100,check=True,creationflags=subprocess.CREATE_NO_WINDOW)
    classes=ET.parse(out).getroot()
    print(path.name,len(classes),classes[0].attrib,flush=True)
    for el in classes:
        el.set('file',path.relative_to(root).as_posix())
        doc.append(el)
ET.ElementTree(doc).write(root/'Stock.xml',encoding='UTF-8',xml_declaration=True)
