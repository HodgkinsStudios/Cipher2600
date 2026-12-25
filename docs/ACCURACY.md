# Cipher2600 — Hardware accuracy

[Documentation index](README.md) · [Project README](../README.md)

## Recorded verification

| Check | Result |
|---|---:|
| Linux Release desktop CTest | 38 / 38 |
| Debug core-only CTest | 35 / 35 |
| v0.2 to v0.3 cartridge regression comparison | 841 / 841 unchanged |
| Installed SDL/X11 smoke | PASS |

The automated suites cover CPU arithmetic and bus behavior, RIOT timers and I/O, TIA graphics and audio, cartridge banking, regional clocks, controller wiring and accessories. Desktop integration covers input, loading, replay-based state restoration, recording and preferences.

## Evidence and reproduction

- [Verification evidence](verification/README.md): build logs, regression methodology and core identity.
- [Core API and diagnostics](CORE_API.md): standalone core and diagnostic interfaces.
- [Build and user manual](MANUAL.md): build commands and CTest procedures.
- [Compatibility register](../COMPATIBILITY.md): individual cartridge identities, SHA-256 hashes, startup verdicts and configuration requirements.

The cartridge regression comparison used 120 neutral-input step calls per loadable image or until jam/stop. It compared execution metrics, framebuffer and PCM hashes. It demonstrates unchanged behavior between builds, not agreement with physical hardware. The historical visual startup survey is separate.

A comprehensive scored external diagnostic ROM register is not established in the published evidence. The desktop and core-only test counts overlap and cannot be combined into a universal hardware accuracy percentage.

## Limitations

Physical audio, controllers, optical calibration and authentic Kid Vid cassette playback remain unverified. Supercharger historical startup results used decoded fast-start loads rather than original firmware mode. Full-game playability and complete hardware timing accuracy are not certified.

See [release notes](../RELEASE_NOTES.md) for version-specific limitations.
