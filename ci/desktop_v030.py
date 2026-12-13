"""Exercise real SDL renderer across v0.3 appearance and navigation views.
No commercial ROMs or real controllers needed. Test a legacy XDG migration.
"""
import os, pathlib, subprocess, sys, tempfile, struct

def png_size(path):
    with path.open('rb') as f:
        h=f.read(24)
    assert h[:8]==b'\x89PNG\r\n\x1a\n'
    return struct.unpack('>II',h[16:24])

with tempfile.TemporaryDirectory(prefix='c2600-v030-') as tmp:
    d=pathlib.Path(tmp)
    home=d/'home';legacy=d/'xdg/HodgkinsStudios/Cipher2600';root=home/'.local/share/HodgkinsStudios/Cipher2600'
    (legacy/'config').mkdir(parents=True);(legacy/'Saves').mkdir();(legacy/'SaveState').mkdir();(root/'Saves').mkdir(parents=True)
    (legacy/'config/controller-v2.ini').write_text('bind 0 65 1 11 0\nport 0 1 0\n')
    (legacy/'Saves/example.sav').write_bytes(b'old flash data');(root/'Saves/example.sav').write_bytes(b'new flash data')
    (legacy/'SaveState/old.state').write_bytes(b'legacy state file sentinel')
    (legacy/'config/desktop.ini').write_text('desktop 2 1 1 900 650 0\n')
    env={**os.environ,'HOME':str(home),'XDG_DATA_HOME':str(d/'xdg'),'SDL_VIDEODRIVER':'dummy','SDL_AUDIODRIVER':'dummy','SDL_RENDER_DRIVER':'software'}
    def run(view,filename):
        file=d/filename
        r=subprocess.run([sys.argv[1],'--preview',str(file),'--view',view],env=env,capture_output=True,text=True,timeout=30)
        assert r.returncode==0,(view,r.stdout,r.stderr);assert png_size(file)==(900,650)
        return file.read_bytes()
    dark=run('preferences','dark.png')
    assert (root/'Saves/example.sav').read_bytes()==b'new flash data'
    assert (root/'SaveState/old.state').read_bytes()==b'legacy state file sentinel'
    assert (legacy/'SaveState/old.state').exists()
    assert 'bind 0 65 1 11 0' in (root/'config/controller-v2.ini').read_text()
    assert (root/'config/.v030-xdg-migrated').exists()
    (root/'SaveState/old.state').unlink()
    config=root/'config/desktop.ini'
    config.write_text(config.read_text().replace('desktop 2 1','desktop 1 1'))
    light=run('preferences','light.png');assert dark!=light
    assert not (root/'SaveState/old.state').exists()
    for view in ['game','controller','controller-port2','controller-shortcuts','preferences-video','preferences-audio','preferences-input','preferences-emulation','preferences-recording','preferences-advanced','about','shortcuts']:
        run(view,view+'.png')
    assert 'desktop 1 1 1 900 650' in config.read_text()
    print('PASS: both explicit themes, all preferences categories, controller tabs, minimum-size previews, legacy migration, no overwrite, one-time migration, and persisted dimensions')
