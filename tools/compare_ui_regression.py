#!/usr/bin/env python3
"""Compare two independently built Cipher2600 core libraries using the private ROM collection.
Usage: python3 tools/compare_ui_regression.py BASE_BUILD NEW_BUILD ROM_ZIP OUTPUT_DIR
Requires C++17, libarchive, zlib and Python3. Output is explicit diagnostic evidence.
"""
import concurrent.futures as cf
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import zipfile
if len(sys.argv)!=5:
    raise SystemExit(__doc__)
base,new,collection,out=map(lambda x:Path(x).resolve(),sys.argv[1:]);out.mkdir(parents=True,exist_ok=False)
project=Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='c2600-rom-regression-') as d:
    work=Path(d);roms=work/'roms';roms.mkdir()
    with zipfile.ZipFile(collection) as z:
        for info in z.infolist():
            name=Path(info.filename).name
            if not name.lower().endswith('.7z'):continue
            dest=roms/name
            if dest.exists():raise RuntimeError('Duplicate nested archive: '+name)
            dest.write_bytes(z.read(info))
    paths=sorted(roms.glob('*.7z'));assert paths
    for label,build in [('base',base),('new',new)]:
        exe=work/label
        subprocess.run(['g++','-O2','-std=c++17','-I'+str(project/'frontend/include'),'-I'+str(project/'core/include'),str(project/'tools/ui_regression_probe.cpp'),'-L'+str(build),'-Wl,-rpath,'+str(build),'-lCipher2600_Core','-larchive','-lz','-o',str(exe)],check=True)
        def run(batch):
            return subprocess.run([str(exe),*map(str,batch)],check=True,capture_output=True,text=True).stdout.splitlines()
        batches=[paths[i:i+20] for i in range(0,len(paths),20)]
        with cf.ThreadPoolExecutor(max_workers=min(8,os.cpu_count() or 1)) as pool:
            rows=sorted(row for batch in pool.map(run,batches) for row in batch)
        assert len(rows)==len(paths)
        (out/(label+'.tsv')).write_text('\n'.join(rows)+'\n')
    identical=(out/'base.tsv').read_bytes()==(out/'new.tsv').read_bytes()
    print(f'{len(paths)} nested archives, identical outcomes: {identical}')
    raise SystemExit(0 if identical else 1)
