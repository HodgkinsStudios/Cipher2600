"""Independent synthetic ROM: reproducible input, frame, audio and failure evidence."""
import csv
import pathlib
import subprocess
import sys
import tempfile
import wave
exe=sys.argv[1]
with tempfile.TemporaryDirectory(prefix='cipher2600-startup-') as tmp:
    p=pathlib.Path(tmp)
    rom=bytearray([0xea]*4096)
    # SWCHA input copied into COLUBK; constant nonzero audio volume; real VSYNC.
    code=bytes.fromhex('78 D8 A2 FF 9A A9 08 85 19 AD 80 02 85 09 A9 02 85 00 85 02 85 02 85 02 A9 00 85 00 A2 FF 85 02 CA D0 FB 4C 09 F0')
    rom[:len(code)]=code;rom[-6:]=bytes.fromhex('00 F0 00 F0 00 F0')
    (p/'rom.bin').write_bytes(rom)
    schedule='C2600-STARTUP-INPUTS 1\n0 4096 -1 -1 -1 -1 -1 -1 -1 -1\n2 4104 -1 -1 -1 -1 -1 -1 -1 -1\n4 4096 10 300 -1 -1 -1 -1 -1 -1\n6 4096 -1 -1 -1 -1 3 -1 -1 1\n'
    (p/'inputs.txt').write_text(schedule)
    def run(output, extra=(), check=True):
        return subprocess.run([exe,str(p/'rom.bin'),'NTSC','8',str(p/output),*extra],capture_output=True,text=True,check=check)
    opts=['--inputs',str(p/'inputs.txt'),'--capture','1','--capture','3','--capture','5','--capture','7','--blend','50','--audio','1']
    run('out',opts);run('again',opts)
    trace=(p/'out/trace.tsv').read_text();assert trace==(p/'again/trace.tsv').read_text()
    with (p/'out/trace.tsv').open() as f:rows=list(csv.DictReader(f,delimiter='\t'))
    assert len(rows)==8 and int(rows[-1]['vsync'])==8 and all(r['jam']=='0' for r in rows)
    assert rows[1]['frame_hash']!=rows[3]['frame_hash'] and rows[3]['frame_hash']!=rows[5]['frame_hash'], trace
    assert all((p/'out'/f'call-{i}-raw.ppm').read_bytes().startswith(b'P6\n160 ') for i in [1,3,5,7])
    assert all((p/'out'/f'call-{i}-blend.ppm').exists() for i in [1,3,5,7])
    with wave.open(str(p/'out/audio.wav'),'rb') as w:
        assert (w.getnchannels(),w.getsampwidth(),w.getframerate())==(1,2,31400)
        assert w.getnframes()==sum(int(r['audio_samples']) for r in rows)
    assert any(int(r['audio_nonzero']) for r in rows)
    assert (p/'out/inputs.txt').read_text()==schedule
    assert run('out',opts,False).returncode==2
    assert run('bad',['--capture','8'],False).returncode==2 and not (p/'bad').exists()
    assert run('bad',['--capture','0','--capture','0'],False).returncode==2
    assert run('bad',['--firmware',str(p/'rom.bin')],False).returncode==2
    for bad in [schedule.replace('2 4104','0 4104'),schedule.replace('4 4096 10','4 4104 10'),schedule.replace('6 4096','6 32768'),schedule.replace('6 4096','6 4096 extra')]:
        (p/'bad.txt').write_text(bad)
        assert run('bad',['--inputs',str(p/'bad.txt')],False).returncode==2
        assert not (p/'bad').exists()
    v2='C2600-STARTUP-INPUTS 2\n0 4096 -1 -1 -1 -1 -1 -1 -1 -1 0 -1\n2 4104 -1 -1 -1 -1 -1 -1 -1 -1 1 2\n4 4096 -1 -1 -1 -1 -1 -1 -1 -1 3 0\n'
    (p/'v2.txt').write_text(v2)
    run('booster',['--inputs',str(p/'v2.txt')]);assert (p/'booster/inputs.txt').read_text()==v2
    for bad in [v2.replace('1 2\n','4 2\n'),v2.replace('2 4104 -1','2 4096 12'),v2.replace('3 0\n','3\n')]:
        (p/'bad.txt').write_text(bad);assert run('bad',['--inputs',str(p/'bad.txt')],False).returncode==2;assert not (p/'bad').exists()
    v3='C2600-STARTUP-INPUTS 3\n0 4096 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 80 40 0 -2 -2 0\n2 4096 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 80 40 1 -1 -1 0\n4 4096 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -2 0 159 311 1\n'
    (p/'v3.txt').write_text(v3)
    run('gun',['--inputs',str(p/'v3.txt'),'--capture','1','--capture','3','--capture','5']);assert (p/'gun/inputs.txt').read_text()==v3
    with (p/'gun/trace.tsv').open() as f: gunrows=list(csv.DictReader(f,delimiter='\t'))
    assert gunrows[1]['frame_hash']!=gunrows[3]['frame_hash'], gunrows
    for bad in [v3.replace('80 40 0','160 40 0'),v3.replace('80 40 0','-1 40 0'),v3.replace('-2 -2 0','-2 -2 1'),v3.replace('80 40 0','80 40 2'),v3.replace('0 4096','0 4112'),v3.replace('0 4096 -1','0 4096 10'),v3.replace('159 311 1','159 311')]:
        (p/'bad.txt').write_text(bad);assert run('bad',['--inputs',str(p/'bad.txt')],False).returncode==2;assert not (p/'bad').exists()
    assert (p/'rom.bin').read_bytes()==rom
    print('PASS: reproducible controller inputs, raw/persistence captures, audio and strict validation')
