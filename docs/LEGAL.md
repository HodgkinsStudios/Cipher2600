# Legal, copyright and trademark notices

## Cipher2600 source

Copyright © 2026 Jacob Hodgkins / HodgkinsStudios. **All rights reserved.** No open-source licence has yet been granted. Public visibility of repository source does not automatically grant permission for copying, creating derivative works or redistribution. See [COPYRIGHT.md](../COPYRIGHT.md). The project owner must approve a specific licence before this project is described as open source.

## Game ROMs, cassette tapes and firmware

Cipher2600 provides **no** commercial game ROMs, Supercharger firmware, tape recordings or proprietary assets. Users are responsible for obtaining and using game content lawfully. The source archive excludes the private ROM corpus and checkpoint-only reference materials.

## Atari name and branding

Atari, Atari 2600 and associated marks are used solely to identify the system being emulated. **Cipher2600 is unofficial and is not affiliated with, sponsored by or endorsed by Atari or the owners of those trademarks.** All third-party trademarks belong to their respective owners.

## Third-party projects and libraries

- **CipherSMS/CipherNES desktop components:** reused SDL UI primitives, minimal ABI declarations and native chooser retain their MIT notice in [FRONTEND_MIT_LICENSE.txt](FRONTEND_MIT_LICENSE.txt).
- **SDL2:** Separate rendering/input/audio runtime dependency. Refer to its upstream licence and notices.
- **libarchive:** Archive-loading dependency for the desktop. Refer to its upstream licence and notices.
- **GTK3, Cairo and zlib:** file chooser, optional text rendering runtime and compression/checksum dependency; upstream licences apply.
- **Stella:** A distinct Atari 2600 emulator that served as a private reference in earlier development. No Stella code or third-party test ROMs are distributed in this source tree; no unverified code provenance claims are made about other checkpoints. Review licence compatibility carefully before incorporating external code.

Anyone distributing compiled binaries must review their dependency licences and applicable third-party notices. This document is a project notice, not legal advice.
