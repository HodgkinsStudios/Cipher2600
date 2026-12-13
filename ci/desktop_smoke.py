"""Exercise real SDL rendering/audio queue with dummy devices and synthetic ROMs."""
import os, pathlib, subprocess, sys, tempfile, zipfile
with tempfile.TemporaryDirectory(prefix='c2600-desktop-') as d:
    p=pathlib.Path(d)
    rom=bytearray([0xea]*4096)
    code=bytes.fromhex('78 D8 A2 FF 9A A9 08 85 19 AD 80 02 85 09 A9 02 85 00 85 02 85 02 85 02 A9 00 85 00 A2 FF 85 02 CA D0 FB 4C 09 F0')
    rom[:len(code)]=code;rom[-6:]=bytes.fromhex('00 F0 00 F0 00 F0')
    with zipfile.ZipFile(p/'synthetic.zip','w') as z:z.writestr('Synthetic (USA).a26',rom)
    env={**os.environ,'SDL_VIDEODRIVER':'dummy','SDL_AUDIODRIVER':'dummy','SDL_RENDER_DRIVER':'software','HOME':str(p/'home'),'XDG_DATA_HOME':str(p/'legacy')}
    r=subprocess.run([sys.argv[1],str(p/'synthetic.zip'),'--smoke',str(p/'ui')],env=env,text=True,capture_output=True)
    print(r.stdout,r.stderr);assert r.returncode==0,r.returncode
    for n in ['0','1','2','3','4','fullscreen','stretched']:assert (p/'ui'/f'{n}.png').read_bytes().startswith(b'\x89PNG\r\n\x1a\n')
    root=p/'home/.local/share/HodgkinsStudios/Cipher2600'
    assert any(f.read_bytes().startswith(b'C26JNL2\0') for f in (root/'SaveState').rglob('*') if f.is_file())
    assert any(f.read_bytes().startswith(b'C26JNL2\0') for f in (root/'TAS').glob('*.tas'))
    assert any(f.read_bytes()[:4]==b'RIFF' for f in (root/'Videos').glob('*.avi'))
    assert any(f.read_bytes().startswith(b'\x89PNG') for f in (root/'Screenshots').glob('*.png'))
