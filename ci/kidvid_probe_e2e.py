"""Synthetic end-to-end capture tooling check, no commercial ROM or tape."""
import csv
import io
import pathlib
import subprocess
import sys
import tempfile
import wave
import struct

exe = sys.argv[1]
with tempfile.TemporaryDirectory(prefix="cipher2600-kidvid-") as tmp:
    p = pathlib.Path(tmp)
    rom = bytearray([0xEA] * 4096)
    # Test cartridge: request motor via RIOT, emit 3 VSYNC lines and 255
    # WSYNC lines. This tests transport and host I/O, not a commercial game.
    code = bytes.fromhex("78 D8 A2 FF 9A A9 01 8D 81 02 8D 80 02 A9 02 85 00 85 02 85 02 85 02 A9 00 85 00 A2 FF 85 02 CA D0 FB 4C 0D F0")
    rom[:len(code)] = code
    rom[-6:] = bytes.fromhex("00 F0 00 F0 00 F0")
    (p / "test.bin").write_bytes(rom)
    (p / "capture.txt").write_text("C2600-KIDVID-EDGES 1\ntick_rate=1000000\nduration_ticks=1000000\ninitial_high=1\nedges:\n100\n20000\n90000\n")
    (p / "inputs.tsv").write_text("C2600-INPUTS 1\n0\t4096\n2\t4112\n4\t4096\n")
    with wave.open(str(p / "voice.wav"), "wb") as w:
        w.setparams((1, 2, 16000, 0, "NONE", "not compressed"))
        w.writeframes(struct.pack("<h", 1234) * 16000)
    args = [exe, "edge", str(p / "test.bin"), str(p / "capture.txt"), str(p / "voice.wav"), "8", "NTSC", "--stop-at", "3", "--play-at", "5", "--inputs", str(p / "inputs.tsv"), "--frame", str(p / "out.ppm"), "--voice", str(p / "out.wav")]
    r = subprocess.run(args, capture_output=True, text=True, check=True)
    rows = list(csv.DictReader(io.StringIO(r.stdout), delimiter="\t"))
    assert len(rows) == 8 and all(row["jam"] == "0" for row in rows), r.stdout
    assert int(rows[-1]["vsync"]) == 8, r.stdout
    assert all(row["motor_request"] == "1" for row in rows)
    assert rows[2]["tape_ticks"] == rows[3]["tape_ticks"] == rows[4]["tape_ticks"], r.stdout
    assert int(rows[5]["tape_ticks"]) > int(rows[4]["tape_ticks"])
    assert all(rows[i]["nonzero_voice"] == "0" for i in (3, 4))
    assert int(rows[5]["nonzero_voice"]) > 0
    assert (p / "out.ppm").read_bytes().startswith(b"P6\n160 ")
    with wave.open(str(p / "out.wav"), "rb") as w:
        assert (w.getnchannels(), w.getsampwidth(), w.getframerate()) == (1, 2, 31400)
        assert w.getnframes() == sum(int(row["voice_samples"]) for row in rows)
        assert len(w.readframes(w.getnframes())) == w.getnframes() * 2
    # Refuse to overwrite an existing file, including ROM inputs.
    assert subprocess.run(args, capture_output=True).returncode == 2
    assert (p / "test.bin").read_bytes() == rom
    with wave.open(str(p / "stereo.wav"), "wb") as w:
        w.setparams((2, 2, 16000, 0, "NONE", "not compressed"))
        w.writeframes(struct.pack("<hh", 15000, 1234) * 16000)
    r = subprocess.run([exe, "stereo", str(p / "test.bin"), str(p / "stereo.wav"), "0", "-1000", "1000", "0", "8", "PAL"], capture_output=True, text=True, check=True)
    rows = list(csv.DictReader(io.StringIO(r.stdout), delimiter="\t"))
    assert len(rows) == 8 and all(row["tick_rate"] == "16000" for row in rows)
    assert int(rows[-1]["nonzero_voice"]) > 0
    assert subprocess.run([exe, "stereo", str(p / "test.bin"), str(p / "voice.wav"), "0", "-1000", "1000", "0", "8", "NTSC"], capture_output=True).returncode == 2
    print("PASS: synthetic CLI edge/stereo replay, inputs, stop/resume, WAV/frame export and rejection")
