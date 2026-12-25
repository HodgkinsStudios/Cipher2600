# Cipher2600 — Game compatibility

[Documentation index](docs/README.md) · [Project README](README.md)

**HodgkinsStudios · Atari 2600 · Cipher2600 v0.1.0**  
**Tested:** 2026-12-02 21:08 EST · **Source snapshot:** CP020 (cleaned from verified CP019; emulator core/frontend unchanged).

## v0.2 frontend update

CP021 rebuilt the SDL2 desktop and added minimal C++ host bridges. A new 120-step default-mode regression comparison of all 841 images against the CP020 core was identical (load result, mapper, cycles, VSYNC, raster height, framebuffer hash, jam flag, PC, PCM count/hash). The startup survey and individual statuses below remain CP020 historical measurements; they were not reclassified or represented as a fresh v0.2 title-screen sweep. Native SDL2 desktop smoke tests passed with virtual devices, but physical input/audio and full gameplay remain outside this scope.

## v0.3 frontend update (CP002)

The v0.3 frontend upgrade leaves all core source files byte-for-byte unchanged. Separately built v0.2 and v0.3 libraries produced identical 120-step regression outputs for all 841 cartridge images (840 loaded, one existing rejected bad dump); the extra Kid Vid audio-tape archive is not a cartridge. All 841 payload SHA-256 values match the historical register. No statuses below were reclassified. See `docs/verification/` for the actual comparison TSVs and 38/38 final automated tests. This is not a fresh full gameplay or visual startup sweep.

## v0.3 release preparation (CP003)

The core files match the CP002 manifest, and the freshly built Release shared library is byte-for-byte identical to CP002. No individual startup statuses or denominators changed. This release preparation does not represent a new visual survey.

## Scope and results

The December 2, 2026 historical survey records **title-screen / initial-screen / intended diagnostic-equivalent** compatibility for the supplied Atari 2600 collection. The 841-image collection is not exhaustive; additional releases, revisions and homebrew may remain untested. It is deliberately not a full-game, controller, audio-fidelity, timing or pixel-accuracy certification. The previous strict individual gameplay certification process has been suspended; no historic PASS values were copied into this table.

| Status | Count | Meaning |
|---|---:|---|
| PASS | 828 | Recognizable startup equivalent in automatic cartridge mode using the selected regional television setting, ordinary console/joystick inputs, or intended diagnostic output. |
| PASS_WITH_CONFIGURATION | 11 | Startup equivalent demonstrated using a specified accessory, native game mode or explicit cartridge bank. |
| FAIL | 0 | Confirmed failure to reach the startup equivalent under the tested appropriate configuration. |
| INCONCLUSIVE | 0 | Intended startup equivalent not established within the test scope. |
| EXCLUDED_BAD_DUMP | 2 | Previously identified bad-dump image, included in the register but outside the eligible denominator. |
| Total | 841 | All supplied individual ROM images; regional variants, revisions and prototypes counted separately. |

**Startup compatibility (eligible images): 839/839 = 100.00%**, including the 11 explicitly configured images. Automatic/default-mode startup successes: 828/839 = 98.69%. Whole collection including excluded dumps: 839/841 = 99.76%. This is a startup-only result, not a claim that all games are fully playable.

## Method

- Every image was loaded independently from the supplied private collection; the original byte count and full SHA-256 of the raw cartridge payload were independently recalculated and checked against its identity. No ROM data was changed. Names are the exact archive-member filenames (not normalized titles).
- Cleaned CP019 emulator source built with CMake Release, frontend disabled; 35/35 active CTest suites passed. No console BIOS used. The first pass used region selection from the inventory (610 NTSC and 231 PAL entries), automatic mapper, neutral inputs, RESET at zero-based calls 120–127 and joystick FIRE at 160–189, 240 step calls per successfully loaded image. Transient 50% persistence captures at calls 59, 119 and 239 were available; the latter two were visually reviewed in contact sheets covering all 841 images. A step call is not necessarily a software VSYNC. No images are included with the project.
- Initial sweep: 840 loads, one rejected image (excluded bad dump), zero CPU jams, 837 loaded images with VSYNC, three loaded images without VSYNC (Racer automatic bank, audio-only Sound demo, excluded FM Sound Tool). A title, identifiable initial playfield, menu or intended diagnostic screen/audio output—not VSYNC, colors or CPU execution alone—was used to assign status.
- 39 targeted fresh longer runs (720–960 step calls, reset/fire/steering or appropriate accessory); Warplock also retested with targeted capture timing. Sound demo also tested with a neutral 360-call run. Specific observations/configurations are included below. The 17 Supercharger images use the existing decoded fast-start path; original firmware mode was not retested. Startup-only visual review is not a per-pixel comparison to original hardware or a full gameplay test.
- Native wxWidgets/SDL2 desktop build and real input/audio-device testing remain unverified in this environment. The results are from the portable core. Native peripheral calibration is not certified. No new game-specific fixes, ROM alterations or exclusions were made.

## Known limitations

- **Berenstain Bears (USA):** recognizable opening scene reached (PASS under the present startup-only scope); authentic Kid Vid cassette digital track still missing. Actual activities and tape playback are not verified. Smurfs Save the Day was tested in its native tape-free mode, not with authentic cassette data.
- Racer requires the explicit generic bank-zero override. No automatic compatibility patch was introduced. The documented initial screen is sufficient here; normal auto bank selection remains unresolved.
- Startup display does not guarantee a playable game, correct mapper behavior throughout gameplay, correct peripheral inputs, or accurate sound/video. Prototypes may have incomplete or unusual startup behavior. Diagnostic programs without conventional titles are evaluated on their intended output.
- Reference for the alternate Texas Chainsaw Massacre prototype: [AtariProtos alternate version](https://www.atariprotos.com/2600/software/texaschainsaw/texaschainsawproto.htm). World End initial scene interpretation: [AtariOnline gameplay description](https://atarionline.org/atari-2600/world-end). These references support interpretation, not emulator execution results.

## Full ROM compatibility register

Alphabetical by archive-member name. All 841 images appear exactly once, including both bad dumps. SHA-256 refers to original uncompressed ROM bytes, not the ZIP or nested archive. Status is limited to the stated startup test.

| ROM filename | SHA-256 | TV | Status | Startup note |
|---|---|---|---|---|
| 3-D Genesis (USA) (Proto).a26 | `66a542dd883a3ba5d5b0b890653224efab5469fa87ee9b396c72e1b569bb0f90` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| 3-D Ghost Attack (USA) (Proto).a26 | `76b6a64a71f869f26133cc6cfdb93ae93579e328e4e43331731ff45a4c7646ca` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| 3-D Havoc (USA) (Proto).a26 | `db682c207848c13eedabd9a5adb12fdc802f9f6b1cdc664f3b379ed0e6d5b114` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| 3-D Tic-Tac-Toe (Europe).a26 | `db41f00e4dfc7bd0e1ed2b8cb76e278589436fe87d5f6afa0678edf12b7fd7cb` | PAL | PASS | Recognizable title, menu or initial game screen. |
| 3-D Tic-Tac-Toe (USA).a26 | `11a486ccc36d81d435d97d50331cebbe7d62e3cfcdd582fed6e5c5b7cc5e0607` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| 3-D Zapper (USA) (Proto) (1982-12-15).a26 | `de9c979a285bff295cce4b1f1e1f0b8b2ecca154560f010cb14cda3e440ad085` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| 3-D Zapper (USA) (Proto) (Earlier).a26 | `bfeb823234eaf3063b0d5a476388e01d3c7cbb00c93a68e0fdb93801b4574cff` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| 32 in 1 Game Cartridge (Europe, Australia).a26 | `67a72189863776cd4ba9f00c9920578e86e5dbfa8d04f3a528b6d37d541f5253` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| 4 Game in One (Europe) (Bit Corporation).a26 | `fb957d57e65b809e0ec55d83f950b6ab8bfd1b595f1fb495a5bab787f4c369b5` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Abre-te, Sesamo! (Brazil) (En) (Unl).a26 | `2555b94f493c8f55a3039f6ab431ecccbfe908d6e37e27978e070897e6ed97ce` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Acid Drop (Europe).a26 | `c9dfed23d2f3c23735b51d55d609179b686187669d458ffbb4f5960627e028d8` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Action Man - Action Force (Europe).a26 | `f7dfe0d2deab3dedb62832d4648dae7159f7e2080ccec200333a63e2ab3659c4` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Actionauts (USA) (Proto) (1984-06-22).a26 | `0121280f89a351d4e62b616cbc046287806b4be2b767941c1b6ba75913306f9d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Activision Decathlon, The (Europe).a26 | `30497cf359fe91e2556a337d73a480fb96588cdae1fe19bf66f2c7ddcaff2a70` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Activision Decathlon, The (France).a26 | `46d79971c485eeb9d2f0704c8754fe64bcf23aebb706055754bd146550a0f73b` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Activision Decathlon, The (USA).a26 | `1015650ea42b10aa5eb46e0a3140df87c134dc949271bf5a477737804f09a181` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Adventure (Europe).a26 | `64cd3bf23a617fc7c14e3b2075297ae045c712c6218c42564ae77dab672e2826` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Adventure (USA).a26 | `b0326b45e5cab066b2d03f1e683708d82de3ffe60b2e968bf88c5494237f0a96` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Adventures of TRON (USA).a26 | `8e8a322feff2cf56e95d161eab5aa7be562546e8103730a813c3d7ef422d708b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Adventures on GX-12 (Europe).a26 | `037630a2598161abaf5cd31818a41af3b9ae733072b4e9394833cb068c83cc57` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Air Raid (USA).a26 | `6b5a22ec074a5d870e0693d8717d2f7fbf559ba970995d75882f902bde1d7c9b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Air Raiders (Europe).a26 | `30aacf4004eae12e33b67d1e579667bda60cf87bd85089c72e012a144e4ada94` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Air Raiders (USA).a26 | `923d70463882d05c39c2e6711f9de1e07d8f417be59f9ffbbd6f3c4ee2a3241a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Air-Sea Battle (Europe).a26 | `09de8ac78875c2b9f9d55d92a1357f31def5e4394070b344eecde684285e5682` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Air-Sea Battle ~ Target Fun (Japan, USA) (En) (Atari Anthology).a26 | `c7139cdea2f02952d65e3e58709188ec7c68991bc4cdc6fb3a90fb3d1b46cb27` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Air-Sea Battle ~ Target Fun (Japan, USA) (En).a26 | `55e2685100ad11c587b2c247f08e109f7e7d92035c0eb41e4a6cc6f98b34de25` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Airlock (Europe).a26 | `99da3e345aeccb2c8dbfaaecb3e765fab7bc6aaedf4b32abe3d47d14b98d80cd` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Airlock (USA) (Proto).a26 | `42939112a1b2dd14e0604a0f9af65d5764d9ea2ce27ddce0282a1d96ceb3c496` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Airlock (USA).a26 | `f8ef7208b0e7227b8b93aff21bfdec6e1d963029157ee913f3b6a44d8d622c36` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Alien (Brazil) (En) (Unl).a26 | `7d1a2d57f99df374bf4320a92274521c02b274b4766d57d6cf0b9b729f7f62ae` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Alien (USA).a26 | `9cd556c7d7f55aeb78fc5add45d74ce889c6e22cba6bb535ef1e8bd6b6c764c1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Alien's Return (Europe).a26 | `895c743da5c6ab585103414420b169995851caea80ff902d645da0374e45cb98` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Alligator People (USA) (Proto).a26 | `5add4f483e3c97b6cd555ec54438a48df9533df0cf66174c31059df2ee3f40a6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Alpha Beam (Europe) (Beta) (1983-06-03).a26 | `01f20e688bda055a9346dc915391ff2edfa607773d9f53cff30690768def0e74` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Alpha Beam (Japan, USA) (En) (Beta) (1982-12-22).a26 | `75f28e4e8901dfa8f2b6c7b3fe3068251d76215b0086979d8d30b8b7663f308b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Alpha Beam with Ernie (Europe) (Alt).a26 | `c5108992294982fa7cefbaf9adee4bdde44f0d548e9f1d6e54833d4a4462d971` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Alpha Beam with Ernie (Europe).a26 | `aca9ad4f06b2a18c39f31a165f4c396964199cf6bc4684e05cd56427355006ed` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Alpha Beam with Ernie (Japan, USA) (En).a26 | `5a8ed1aaa54c2a4634d50b09ff708e888124b136715b1bec0f13b35317da40b1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Amidar (Europe).a26 | `47fe06e14a63ac2e7a365ddab97dd766726454f922d3a122282a01fdb38d8fbe` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Amidar (USA).a26 | `da5b760d3adaeba2cb8fc2367ae96e2b8add4da44cd47199b57ff4d54e682d9f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| AndroMan on the Moon (USA) (Proto).a26 | `48f2bb99e2c3361e7cbea7d9df8844efd1876fcdc54264a698d8215ee6d02bf7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Angriff der Luftflotten (Germany).a26 | `20c0551e215986209fc402b4702a73f442c845d9cc3d813a630c26d48b2cfe10` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Apples and Dolls (Brazil) (En) (Unl).a26 | `223cb548f5a60cda290a6825a5d2d60db92fa7fed4255122ccf68f7bbc764afc` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Aquaventure (Brazil) (En) (Proto) (Unl).a26 | `24f25d84fb0ac37a1d142c3c8c20cf27ede4a6341fb91ec50673ee39de6d54db` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Aquaventure (USA) (Proto) (1983-08-12).a26 | `3e03d3cc8a100ef737415ee602cca7f6a4ae58ff72861104d43e6439f84df478` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Armor Ambush (Europe).a26 | `b7a7a309eb2cf91c958c65d07bce613783c71471720b9d8d27d85c8906c36133` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Armor Ambush (USA).a26 | `df62a4a4f8a61fb4339be0c29b88201266c4dd473f00d92f61f6eca1fca05647` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Artillery Duel (Europe).a26 | `9dbae9a0d4403e2899ff01f1656e98b955fcbf9a140583ef5f84a2ecc0905d19` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Artillery Duel (USA) (Alt).a26 | `1b015d1eb5d98c90d1e78935297632772dd23e253db348a7d33f5744ea8b4e44` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Artillery Duel (USA).a26 | `748d9f8c8142e1ddd5fa16fe8f720755d7f5fc3a3c7fec14afa4610645c98a4f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Assault (USA).a26 | `d32ca4dd9e849af7b776bc73bf464468839ddab66d7e6efacf877fe6eb841dc2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Asteroids (Europe).a26 | `4d422819bc55b97dcccac6be38d0e66f9a8b59117ccac8220a11dea64da74107` | PAL | PASS | Asteroid boulders and score visible after extended input run. |
| Asteroids (Japan, USA) (En).a26 | `d1a6e808412b4535c7e54fc25414943a9418b1095b4d4969dc33290f7eaa72a4` | NTSC | PASS | Asteroids and score visible after extended input run. |
| Asteroids (USA) (Alt).a26 | `fc3c66a43ea519ee0a243d4f27892b5f7dbfa378fc76bcd2164fd3699249c1c6` | NTSC | PASS | Asteroids and score visible after extended input run. |
| Asteroids (USA) (Atari Anthology).a26 | `5ba6f91851b2331a37a3fe6a950c9b464fd764cb035a3d25d4b4388e9b26768f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Astroblast (Europe).a26 | `da7bee06aabd03ebed2f41f7159cc3a45edd9eb1a1c38c87c4022825f962fa68` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Astroblast (USA) (v1.1).a26 | `6d525a63c79533bfeea1114ba9b595f76aac29c7f178a3573e24270d272dc2a4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Astroblast (USA).a26 | `94e99a45b966c8bbcb0e3baef33cafeee2e5b825646a0067b6fd521c0ceaaddb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Astrowar (Brazil) (En) (Unl).a26 | `568710e8133574cd056eb96c5946acc485ed0cdbdecccb5015bf998988c10a54` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Atari Video Cube (USA).a26 | `141adf0b7c8916ab616eecbc14ef05333382eb236fa061926ecaea344f1eae98` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Atari Video Cube (USA, Europe) (Atari Anthology).a26 | `edf214f88332af62770b42298dafed412e9cbabe7f7ad554a1a4d1a50433f91d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Atlantis (Europe).a26 | `065d4a8a838637acdbe61c7dfa90a0cd86fde42ef1cad3d92f8de0be1863f685` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Atlantis (USA).a26 | `cef4b7b91ea245f7827604a1c620a5ca7f94288c2c6b54d90a931de8eeb5227d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Atlantis II (USA).a26 | `40d430eddfd294e56fc8ddd4956509244b2902cd14edf23ec0064f9ed5bd73c1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Atom Smasher (USA) (Proto).a26 | `c5cd661d978a8ac168186cbfe68ab306b317669f2e01d93bb2cc70f5c1a5b17f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bachelor Party (USA).a26 | `a7ebf66b28ced0262179a69ff06513efe7626a146ed4adf1121dd7c56e77252b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bachelorette Party (USA).a26 | `17ac61b9ccb8e53c3bd114034977d5e7e6edf0e0f39e3d2981a702f3a00c4b3c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Backgammon (Europe).a26 | `a22e5b8fc0a9c64635f87d984c9552a3f73c0aedb7c0c4c3023839b3238ad635` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Backgammon (USA).a26 | `2abc8727fe44481528167291d85504c601241fdaa18f7f8038980fc55cce0ed3` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bank Heist (Europe).a26 | `dfeae2cdf4e87adda38452e3b558d253a306b38dd6b62e2b116c27aacf9267e3` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bank Heist (USA).a26 | `c32daffdb926afaa0b11948c85b0b059e26d29af5f9ce213c439727ccf3f3a8f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Barnstorming (Brazil) (En) (Unl).a26 | `71e5d5abd3f285fa2b0a8a8caac792ecc2f7afbc99f20173c04d34ead2bbcb35` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Barnstorming (Europe).a26 | `fa58a0ffd5d5fd49f7dbbc2effb18f0953d82d4f3b87e1593f87ab4d1ae0c8f8` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Barnstorming (USA).a26 | `d03aab997edd6ea7583638fae469250a5c9ed8edbfb337e8963ead51357e524c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Base Attack (Europe).a26 | `c1b72d0c1f083aea57c7a5f3fcaf5b7cf3af9b5c834555eeb2f072a0a51b875b` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Baseball (USA) (Activision Anthology - Remix Edition).a26 | `2d1a5abd1651cd82162b1de55379e8d80f49946b30dc672ad7f2d246c18141cc` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Basic Math (Europe).a26 | `9254719bc0ef68837d2d01d3d7b0e62750cdc6f426ec7fc1206213a9e2755605` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Basic Math (USA).a26 | `53ac8db49b0d25b406226fb294acf97027e6d258c7696de90883f708fcb8c66b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| BASIC Programming (Europe).a26 | `80132c97c5cf821d3e0db7b275c032dcdae2519af8e67bae7ee1af46c10fdde4` | PAL | PASS | BASIC Programming editor/menu display. |
| BASIC Programming (USA).a26 | `2b2a5c6c44254d1b33434970a06ff73e0f7c09ec585c172a8b46772c02381538` | NTSC | PASS | BASIC Programming editor/menu display. |
| Basketball (Europe).a26 | `05dffdc10eebe1a2ad7ecdaf3e2dc426d896fb4140175ff8a9f5f57ef047912b` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Basketball (USA).a26 | `f76b59f6c9c41b9a38ae5b1f2eebbef46991c2487811ebcb72ae892fd2bfa4ae` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Battlezone (Europe).a26 | `56e4e4b4826df137442419af051d101385e2f06190e663638288ef4393d0596c` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Battlezone (Japan, USA) (En) (Beta) (1983-05-02).a26 | `6cdfb1bd4697c9f9c269daceb0779489c32dbc71b048865fc8cab694ef95872c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Battlezone (Japan, USA) (En) (Beta) (1983-05-12).a26 | `4058a89b7d24de6eb41146667e50c5fa99d2b06e3950e5876925b7e3a6a473cd` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Battlezone (Japan, USA) (En).a26 | `efd6f639e724a771a8331d7f408609d0dc0854533b3163b602720754267943ee` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Beamrider (Europe).a26 | `28855147a341e46a21db56c7da5bc2c5e7d5d42ace43d292aac2d846eab54f39` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Beamrider (USA).a26 | `83b30cb52649ddf7a5dd6c3336722421aa435e81e0f85913a1011d81e4e6bb38` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Beany Bopper (Brazil) (En) (Unl).a26 | `ff32237e53d3872d1d8410fcb44e9ab38a47276aef146c86a0e922461256a48b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Beany Bopper (USA).a26 | `c1bd22c6b84c59a00af425a35f43a65f5e64f0fa401bdf277db4106d35170763` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Beat'Em & Eat'Em (Brazil) (En) (Unl).a26 | `8408af60edca2a2322999b932144436f857b7bc8438476296bbf632319508e50` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Beat'Em & Eat'Em (Europe).a26 | `f5bbb20f84a37da2c9e5cde0ff56621d7d902fc640b0e09dfe01b7f1957bbe4b` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Beat'Em & Eat'Em (USA).a26 | `0b38e3f9b10c53f24e384bc2d209a6e8d49919d2afe21eec3e08f8d6f848144c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Berenstain Bears (USA).a26 | `6161ac39cddfe7773c553f1b7a5925b703025ebe6ac18e934b8eb94465ed4548` | NTSC | PASS | Recognizable bear/forest intro visible. STARTUP ONLY: authentic Kid Vid control data missing; activity/gameplay remains unverified. |
| Bermuda Triangle (Europe).a26 | `c4c216eed562344944025aaf67ddcdc73b14c450ecafd6b8b8813a94824dc79a` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bermuda Triangle (USA).a26 | `32f8b5f56ef327d99d27fa3dbbaa917ae13d8d858828a11f2654a4e7ca7dac30` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Berzerk (Brazil) (En) (Unl).a26 | `86353e9f900f590105ad0e21a1d6f96cacc00702dff37f65c1ce68a6fbfb7ee6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Berzerk (Europe).a26 | `188df78a4b02b04a217f3b2d641c3c2d58d1304282537985319c0dc1a55106a1` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Berzerk (Japan, USA) (En).a26 | `cdff0422329de6bdf4ab59176e050fd3fa47d329bc0f065768c4d268838a5fd2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Berzerk (World) (Enhanced Edition).a26 | `d6ba990e024505e4eb2becac74115e2b5fd69ff6d325714f9e7cca590a1fc2b0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Big Bird's Egg Catch (Europe).a26 | `cd726a917c5197d47c4bb8311c490380cc6827d11677682c2a7752d4c59fccc3` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Big Bird's Egg Catch (Japan, USA) (En) (Beta) (1982-12-08).a26 | `9a3a9646b2643378e7f83697b0b2d8026ead0925722b55e9c7b33f92e2b7ba67` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Big Bird's Egg Catch (Japan, USA) (En) (Beta) (1983-05-02).a26 | `9435e8ee443af9a2afc2eb4e929719fc65bc69a5f3cf6648909e73383a5f1abd` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Big Bird's Egg Catch (Japan, USA) (En) (Beta) (1983-05-17).a26 | `578ffb147c2a56b450133a4035b3c60aae4e4bacf5deacc3fadc826b70678f80` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Big Bird's Egg Catch (Japan, USA) (En).a26 | `73a273997549d3fffde5170e52fcff35496dfdbd76bbc28fcabfea73bd83490a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bionic Breakthrough (USA) (Proto).a26 | `cc2761a74d6a988c9c09818053ab9d5abe9910077b4e7e7cdd68e6fe576d0b78` | NTSC | PASS | Bionic Breakthrough prototype selection/body diagram visible. |
| Birthday Mania (USA) (Robert A. Tokar).a26 | `c89ed772486206e398ef58088b27d2e4a5aa6b1a11d4c59a3bacfcc3dfba6102` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Black Jack (Europe).a26 | `d0a82e24ab26a7e8d71ac07fdae615ec8824cf0dda6f1a6eaee092543c78a4a2` | PAL | PASS_WITH_CONFIGURATION | Left paddles: cards and numeric game/bet display visible. |
| Black Jack (USA).a26 | `8333eb40ab694f123f4d3335df8fdde4ea0aa1cf2b35ad89a1aa526ec1ae5163` | NTSC | PASS_WITH_CONFIGURATION | Left paddles: cards and numeric game/bet display visible. |
| Bloody Human Freeway (USA) (Proto).a26 | `648937914a57b1f5288d8f5d8c4ef26fbb8e42c7168f7f0179854f2a7a6a3b9c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Blueprint (Europe).a26 | `24b4bbfbfdb065aad98ef4f06b7d762530460eb00529da494e3a0f2b1859fc4c` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Blueprint (USA) (Beta).a26 | `b2647d5894130bef25672b5fda311b8dbe920adcc78b521db2a9c269128f76d7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Blueprint (USA).a26 | `f3788950dfb236ad06525ebd5a8b9884fb5edc3c73ab7e0a99b9b082bae90a95` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| BMX Air Master (Australia).a26 | `74fd272233defef6c9b20ed2321f72530f0251a87ba1cee5ecbf08c56bc214bf` | PAL | PASS | Recognizable title, menu or initial game screen. |
| BMX Air Master (Europe).a26 | `0df5fa56c2a93608fe705a780f7203b19db4a04e3e562b10e0f196767d1cd643` | PAL | PASS | Recognizable title, menu or initial game screen. |
| BMX Air Master (USA).a26 | `b6150f76d4a5e722a5dc5d368bc26b842cb00754514f7b896ec264360c58216a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bobby Is Going Home (Brazil) (En) (NTSC) (Unl).a26 | `689c696a5ca22010a2762f195bcd9d3d2bcda9c27c8f1ad1ae1240f392f57c14` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bobby Is Going Home (Brazil) (En) (PAL) (Unl).a26 | `36290b861cdf19befa994ffa0c33a30be3bb8d1ce6cd63dbbd5d63cfd52b39fc` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bobby Is Going Home (Europe) (Beta).a26 | `4886d95392fb2146c220b02fbfc7f6530cf8e38244e15b6f494573136ebe562c` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bobby Is Going Home (Europe).a26 | `ca3feb61073ba71f372bcdd088ce988273fa34b8609c1097009c4bedde8f9832` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bobby Is Going Home (USA).a26 | `a968bc445705f3791d102c482161cf703a793c895067e617c7a9d1abcc2562b1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bogey Blaster (Europe).a26 | `9ab191e99ef7edc3205e2fb6a09edba4fedb19e44a911dae8dd2942938eeec47` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Boggle (USA) (Proto) (1978-08-07).a26 | `fa96401005d79911c48c798f09fd3b3b5950b92d262642879cc1595349dadcb7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Boing! (Europe).a26 | `0e0925f396d5d01c91fdda1454e12b3bfc3ab18d463ea9ae7b5092e7465fade4` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Boing! (USA).a26 | `53f0b9f5ebfe0790460eb87b83f86285d4490a041f9b2636ea6a04370a5cc10f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Boom Bang (Europe).a26 | `e3d921831bc70f586ccb9c2747bdaab35e3c00831aa0f5b3424e92de974652d4` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bouncin' Baby Bunnies (USA) (Proto).a26 | `4b02699df4c2f94a7bb7165d6b634406c1aea5fbe710e653c08c271ec48bd872` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bowling (Europe).a26 | `0e6cf7b2bfe854100353687c89ad97cda86ebb2d10d0d004c77b454825755de2` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bowling (USA).a26 | `dff44a85289f5e9f760254e4806d09038326cdfc42eba3e1cd7c64ed6e0b4dce` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Boxen (Germany) (En).a26 | `cee660465ac3a34c8b505c17ead6024f190aaa2b1e7ae178e6157ce6c749d639` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Boxing (Brazil) (En) (Unl).a26 | `54760d7e071049fbef09370e136af270bddb5aa2a4fa9be0f404457e49f47377` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Boxing (Europe).a26 | `e30c045e2bc18de761482eab0427e27a8b69ab9a5dc7ceab6ba550a693f89cab` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Boxing (USA).a26 | `462ab7dae012a175763c4ce88ac7a20d23e8fb68b7125e97c474e0696ed40d95` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Brain Games (Europe).a26 | `609684fcd92b3a588dc8cc015fcd828deb5218e945b30fa815ad17567965ae65` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Brain Games (USA).a26 | `7265a736d0bf337224897a2f6340d1d9c91d96254bde77ce2474a7d196be357a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Breakout (Europe).a26 | `83d44a7c088999ff16356a9949ef954de0116ec82ddd6c09c4de01902fdcea00` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Breakout ~ Breakaway IV (Japan, USA) (En).a26 | `376323f051c3c373c887fd83abead39d87d844ff283d435f4addbfc1710c6fd5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bridge (Europe).a26 | `fd503958b82b36549ae7033945b7b436c5a9cac242129b8260615c5622163e55` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bridge (USA) (v1.1).a26 | `289d9d3f3c6fa753d7cb1e54c0f0dce613344a983ba74289dddf794c74782ac4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bridge (USA).a26 | `530296fcfac9a2b8f206120fd6484e8051c93b67dfa4a33bf09a1b5d664206fb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Buck Rogers - Planet of Zoom (Europe).a26 | `ef8b79dd7565b208e513c12c63a9c526c8604c4eabfabafdee9b51e89141dee3` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Buck Rogers - Planet of Zoom (USA).a26 | `31ca728156cd6805e44e808d25a349fef2cb07b9727131049a7140220d064354` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bugs (Europe).a26 | `19ecb78fc6d6f832872c6727330837c3e4860ced138832a6cd6d00d8aa0d2548` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bugs (USA).a26 | `b399b5292f084ff89dbae6acc8f1e1a6125c59fa66f8815ad8861868d2a13e4a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bugs Bunny (USA) (Proto 1).a26 | `935c3814987b520e887aeef2f484d7fb43b9d6bc9c9b9bdc988a8a19e9f4d0ba` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bugs Bunny (USA) (Proto 2).a26 | `17e3d5e15a34f82e655b64bec37086470ab6ec1d829fb5a6bb2f36e683885312` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bump 'n' Jump (Europe).a26 | `bc16d9049043e18ed49f197519909fd1a870843beef005b5505d01f543d8e2bb` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bump 'n' Jump (USA).a26 | `fd8a0a1af60c34133441e77f05f3cc80b886cdccefb7d830ba8e8e654bbc34b9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Bumper Bash (Europe).a26 | `d1f97dbe9bea34c7af0ec8e5ee9f7161f2968e17877c8c30a7a6e4ab69420c14` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Bumper Bash (USA).a26 | `d1f607705fba63fd7331cc1706119f71fb0fe2604805b73a3150db0e610f2d70` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Burgertime (USA) (PROPER 12K).a26 | `f4197240372e6b64a5542e75b3fc0fd25bbf5143abbba99ca2fcd0e52df34326` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| BurgerTime (USA).a26 | `8261c2bbe11074a60c8bdfe9143813cae4ead1da31bddfce5bce619b3bce57ee` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Burning Desire (Europe).a26 | `bb9917d7a4b7b71cd2befaa5ca0f18125efc7eaf5b4fec940db815faee0777bf` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Burning Desire (USA).a26 | `1117bde396b73d68818aee96a70fe9234629da876dba7cc2bbfa74761ed51583` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cabbage Patch Kids - Adventures in the Park (USA) (Proto) (1984-09-13).a26 | `b36020d1ddb16c80b20129d5d17a24d9679197f04c8dd1f7075ac60509aa065d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cakewalk (Europe).a26 | `88a5b3f70ec451f2a9a4f29f4c8bc49a365255cfa333dbbd72a08fa97bd3a6b8` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Cakewalk (USA).a26 | `3cca55ac63ab80a8b30f12c66608cd773aa04dbef3fd5f977dfc6a080ed7a015` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| California Games (Europe).a26 | `4190fef91c62fa02e19f79b6f224820e5b05a29a1c71a3a04d8e019ce5cdf2ae` | PAL | PASS | Recognizable title, menu or initial game screen. |
| California Games (USA).a26 | `f4f9dd3e8dfe78db4faa88b4497011f175a2fa246a4fd6133f6008cb3717c889` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Canyon Bomber (USA).a26 | `4b373f33bae6fe75f2dcd0d98db0ff805f4e3a72e1258b7430bc1dea253ea593` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Care Bears (USA) (Proto).a26 | `756df7e4be683e43aff14edc348584dcfbe93e029dc78e833deb8d745f8c3c4f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Carnival (Europe).a26 | `6c95e3edac2bf4ad3852579596213eee14963ad0eef999d6f040c6ea5bf310ee` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Carnival (USA).a26 | `80eab759b6bd4fb59e98d4db1295ad89b128a97d2e20ccb212c744ae642c2f76` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Casino (Europe).a26 | `3510d76382b1c44d7d8fdcdcfe44dcabc9f700d39d5c6e74580ae23b47df483a` | PAL | PASS_WITH_CONFIGURATION | Left paddles: cards, bets and WIN display visible. |
| Casino ~ Poker Plus (USA).a26 | `66f671f9bf2df3c970633f8bb59fcccc7d37d1b76febbfeb52ca158fdfb3351d` | NTSC | PASS_WITH_CONFIGURATION | Left paddles: cards, bets and WIN display visible. |
| Cat Trax (USA).a26 | `c9369d02ba1461852caf9924b07127bb9836aaf5f0ef6f9629358258f290b4c8` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cathouse Blues (USA).a26 | `fdbc69d4a8f7e9d9a52f549a6441049a66f44cddcd17c4e2a32cd97e0f3d7e94` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Centipede (Europe) (Beta).a26 | `4409fc329d1e2d2360919cbaae6616a5ba52db25d3ee2ef40d559c07cc9fc632` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Centipede (Europe).a26 | `759c0008f742c2d25313e5fdda66bbb4f7a546078b6447b112400687c3b00a5e` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Centipede (Japan, USA) (En).a26 | `6def669f54bd886f43026e7fc7f82b9acb92680bb3e3aa68da3767f8797c8cbe` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Challenge (Canada).a26 | `ac6c235194f204f44fdbac0925b773a5b86a6842b0b2e0f836062a566e75fdfb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Challenge of.... NEXAR, The (Europe).a26 | `ae40bebe70d7a012e807c1a0726f8fdbcdf07ef216d28e2322cf84b2b18a05d1` | PAL | PASS | NEXAR title and moving lane/target display visible. |
| Challenge of.... NEXAR, The (USA).a26 | `0803ed2a148665aeb3499d9a810e4f739585c4f204859c79eb67a8ba5f639a44` | NTSC | PASS | NEXAR title and moving lane/target display visible. |
| Championship Soccer (Europe).a26 | `78f0dee6e9bc6796fc9cd39bff1898083b7b10de32ae7fb927a381e373617f7c` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Championship Soccer ~ Soccer (USA).a26 | `6b558304ab8438572214a990d1ada3dd0a4ef13dd820511783cca5277571f985` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Chase the Chuck Wagon (USA).a26 | `64d924a5b5c52924d4cd2aa4c6bc86242d99f7ad4147778c78cd680dbaac167d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Checkers (USA).a26 | `140615d6873181e3a9f23338c623b62ee7f8a0c9da78766f7444b846c44201cf` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Chess (Europe).a26 | `4b08c204ec409cc18328e38c1a8021013ab547be5fcd089814080f919bed7ddf` | PAL | PASS | Recognizable title, menu or initial game screen. |
| China Syndrome (Europe).a26 | `7d4bee6b008e272d1a57fa6a0c024dc86b01050dddd3cfddd7ebe08acd54d9a9` | PAL | PASS | Recognizable title, menu or initial game screen. |
| China Syndrome (USA).a26 | `e0a22d78b3bad4cffa2461bf41b54897a4a197ae3ca215437733dc8ecf197e1c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Chopper Command (Europe).a26 | `208edcd63f25bfa507d6760c9c3601849e194d7cad525ce459cd168f4b5f0f47` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Chopper Command (USA).a26 | `055637282252b5378a2b7df573726e85afa91264ffb7243d23fab9518b3c207d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Chuck Norris Superkicks (USA).a26 | `7221f484469c1126ee8800f0a0d5c7cad2cc4c5a509786ca8709e5c22420bb9f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Circus Atari (Europe).a26 | `2301c25d5f317e5ca24ac1338462c9bef4779e2ff64df91981e39cf2538098d4` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Circus Atari (Japan, USA) (En).a26 | `cc1e51048e1cec1c196e823c66435543c7c442272679b0dcc4ea26aae1a6dc9e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Coco Nuts (USA).a26 | `5ff7811b67d962714501e789830b643a131144dd3513e9d8b2617c5d2e8b8111` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Codebreaker (Europe).a26 | `c64c19446d5885d9493c7b214ffa133d339458dab5e92394c17786a4944fa4a1` | PAL | PASS_WITH_CONFIGURATION | Left keypad: numeric entry and response marks visible. |
| Codebreaker (USA).a26 | `9e76b7066338aae57a0d2ddd4c383cb3149fa8af6dcf474c9dccb9b5030d58cc` | NTSC | PASS_WITH_CONFIGURATION | Left keypad: numeric entry and response marks visible. |
| Col 'N' (Europe) (Unl).a26 | `24e3589ab95a72385907b683efb48525d29312eddaca94365df07758a63586df` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Color Bar Generator (USA).a26 | `7d05370d92fd15f7a1ea0233b33b03e304390dbebdd8b5e6e36d1dd522bf5d56` | NTSC | PASS | Color bar generator test pattern visible (diagnostic equivalent). |
| Colors (Europe) (Proto).a26 | `cef5f8c36e1fc99061d44fca53361a4e5269bf011420ded3d23e83cc8aec28e1` | PAL | PASS | Color chart visible (diagnostic equivalent). |
| Colours (USA, Europe) (Demo) (Atari Anthology).a26 | `7e85170aeadbc3d8463951cf2d6c4145b56393030889e15d28ed2756e37c8aa5` | NTSC | PASS | Color/greyscale test pattern changes through successive shades. |
| Combat (Europe).a26 | `b02b038597ca7598112312bd5d68690c1a235c3258795208ad7495fc181a83dc` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Combat (USA, Europe) (Atari Anthology).a26 | `e5dcfb28a92c4f7379a31ecc1a7551e88d479755ff47b0b53f812776e7a15f85` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Combat Two (USA) (Proto).a26 | `2f06583d9d91924fa475b5ed5ce827146e52ea5d4d05a13128c30eaa309074ca` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Combat ~ Tank-Plus (USA).a26 | `509e845d17bb192ba7587cc977411bd43b8ee31385eeefc3fef8c16e249f4820` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Commando (Europe).a26 | `2435890b9d9034f7079382ffe1c429e5901e5d3b7acb52459565c0c4d85ab062` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Commando (USA) (Alt).a26 | `53a2a9e6977d874404a99fed040350a29ef2d1672af8f65aaf72add9b6dbe0fe` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Commando (USA).a26 | `06a2173830c6ed4d384d1dc493db1a2f121e1fa5b263f8db4940bfb6fb61faea` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Commando Raid (Europe).a26 | `91cf621fac966c99b8f5870023ae4d0a87c7bdee7fa7cdad9986b910da3064ae` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Commando Raid (USA).a26 | `e072554c7b6843a94b47a2d880dc7ff6a26964fdeaf7aa7e452510957ec2b763` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Communist Mutants from Space (Europe) (Beta).a26 | `d2e840d07439443b176603e29d95d70e12a00330b9dc44ce8edbe17f0dec5d22` | PAL | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Communist Mutants from Space (Europe).a26 | `18332203f066f61156263edf3f4133b5df195ff725526f1cc8c3ddce31010fb1` | PAL | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Communist Mutants from Space (USA) (Beta).a26 | `ccf2ced2402842594741ca881d3e676f3bedb8e7bb57dc9bc25881f1b5b0c3bd` | NTSC | PASS | Recognizable Communist Mutants title cycle (beta; no gameplay claim). |
| Communist Mutants from Space (USA).a26 | `5e6b027e75b91adb5c4f38b55441c1e65a83667d251e4b714a9ea1fd0178813a` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Computer Chess (USA) (Proto).a26 | `417a1345a9d3094ec7fc4c5eb03ef6fec5fe6fbcece32b7bed1e3f1d7e43d6f6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Condor Attack (USA).a26 | `fabdbcbada37f60142d3f9d3c5df40ca0b3a3c2137c72cc1ab9b440a922a7f9c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Confrontation (USA) (Proto).a26 | `1f9402d77d0393e031ffe63570bc9bc358bbecafbd041acd45ca3621223ff797` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Congo Bongo (USA).a26 | `dfbfe77cec6b876c9f8f995123ce1e35bdfd7499487c805f10cf85b496a555d0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cookie Monster Munch (Europe).a26 | `3e31578e010728cdd00fbd682f8ad95b0939b2d084730b2097c83ac1761f6d44` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Cookie Monster Munch (USA).a26 | `5d10cd2b7e5f536e572f65c1b290095bbfa1b0480f5c9031d145099196f505a2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cosmic Ark (USA) (Rev 1).a26 | `ba90fe141393aed24f28881100da72073a476e82af5c97acae88379c6e8d3db6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cosmic Ark (USA).a26 | `11d050edc88f7d541c401533652f21608a9562578a1ed43328f2e9f2549847bc` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cosmic Commuter (USA).a26 | `cc9c909a6f50e4fb639b937b246ac986e887e8cb4c612a9c63b658b9f729bd12` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cosmic Creeps (USA).a26 | `6469775e167cc9df6e902ecafc17f366a83bc38495220b1926533d0076fc60ed` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cosmic Swarm (USA).a26 | `d2bab9a424280b53a34de5b4325874ddc4cec4d29a1f07399300d414560ad2d2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Crack'ed (USA) (Proto).a26 | `bb56a729563e5d6c9d7a134c8fab1c64e7ff6842fca031c1132e6dbf17d342eb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Crackpots (USA).a26 | `df9fc6dbc9e004d505f945d7167eb08c43ca747cb5559e450302f1914ae527e5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Crash Dive (USA).a26 | `1effca7e27efca791a0d2265c5051c7c5ed4728cb0406292d9df03775b0eafc9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Crazy Climber (USA).a26 | `486ad4cc89569d797dc5feff6e95d1d5f5f8e78331a4925ef3126bd2aa1bcf09` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cross Force (Europe).a26 | `da6d809f2b0600134b561bc8f7e0f379fef88c924a7ab667442e7e234d388be7` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Cross Force (USA).a26 | `35508b1e0367596f395316f6e7295d53e4edab229806c8182c1935e125a06996` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Crossbow (USA).a26 | `c9213e2af893dfc58ef99eb9b82dfbdd4c1cdcf81065db46ab83089a6dbb8683` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Crypts of Chaos (USA).a26 | `c3e6c0171017a78d25f8f6752a621c603e8808780717c094594207ed2eb4fef5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Crystal Castles (Europe).bin | `288e3d6be6e66932ca469f7d68bfbb6b69228954cdf21a663fabe9366ba957bd` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Crystal Castles (USA).a26 | `87c2d9f621a734031ebdb7ec5886c4d3f8e038525354c057573aee662a19eefa` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Cubicolor (USA) (Proto).a26 | `1fecc9eb6b58642b7f2e34e12c75f4dbf5c47041c93be098372237f9216df5bb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Custer's Revenge (USA).a26 | `a0b00221c5c9e292b940e01af91f448c30881162beab329b53cccc4c24b77a85` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dan Kitchen's Tomcat - The F-14 Fighter Simulator (Europe).a26 | `ce811664feabfdd4777e97ef7013987e18ed103bd31271475a95a1c006449047` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Dan Kitchen's Tomcat - The F-14 Fighter Simulator (USA).a26 | `83a66cf9127689f64897c0e8847ac7c7f4296a8c15f262c37419d0406584e863` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dancing Plate (Europe) (Puzzy).a26 | `ef3f230ad3d48d8b0770b946a5c70162c01338c055e30bdeca681a488f0b73c1` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Dark Cavern (USA).a26 | `632a4bc7d7ee3375f41cb4f0acdcf13f89cf302ca1f8053cc18385cec7195c01` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dark Chambers (Europe).a26 | `03c75984aa05ad69f81f0ccd3760046faed8b276cf4219fd44b8c16fc7227a5e` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Dark Chambers (USA).a26 | `40888877f273b7d6781f2dd6e019fa2e5b811a4adea2ae281a04b36b9e5657a4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| David Crane's Pitfall II - Lost Caverns (USA).a26 | `6755784f8f526e33b155e2c3e99e5da14ada6c53e3f203b21a8bb140118d8251` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Deadly Duck (USA).a26 | `640e29f56f44ef1bdd742f73a17f9696b7fe8e3baa8342c8b6f0e843ddaa866e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Death Trap (USA).a26 | `6a76fe0bdd7d7e1ed284c381c6728c022d6d9abe91f463c2ce54443feb246483` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Defender (Europe).a26 | `50cd2155396cb088cada4cc881df8dc50e1fbb5c091acf156733e4b1bb7c58a4` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Defender (USA).a26 | `e3c7ed7a073fe8f4b2711bebd624d0b249957daa0ebb93d78823fe36b235ba8c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Defender II (USA) (Alt).a26 | `d5b9351be7d430a5b9d3111b29f6cea531e10811e9b3e494f2716c7c8337d2cd` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Demolition Herby (USA).a26 | `964f66d95ab37afe86633dd02f3888eb7fc8277dd151522c849efc8ee0371a9c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Demon Attack (Europe).a26 | `cafb362f6c0e25a686e0d684f3c07cd9e1c5f3cb18292afadfdb952b28ae243f` | PAL | PASS | Player gun, enemy formation and score visible in persistence presentation. |
| Demon Attack (USA) (Rev 1).a26 | `a181c5368dd648973b1f270999edaa6cb7ef80eaeb442ce72b4a9232a6eee301` | NTSC | PASS | Player gun, enemy formation and score visible in persistence presentation. |
| Demons to Diamonds (USA).a26 | `f9902b6dcc560e84aff3209094037c4bf80b5f58687fa1f5f584f8eb7cefd5e2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Depth Charge (USA) (Proto).a26 | `ffe9e4120bf0dc71219048b5b3d4ec13a18295758067d819b433db091e65afa8` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Desert Falcon (USA).a26 | `e244b45f2ebe5bf424d7444ed99fdeed3c8454b587b097e02ed8a26019bdba52` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dice Puzzle (Europe).a26 | `864ee1d87a5df4ee416affc3d19cc235a428b16b30d98dce06761a3c009df176` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Dice Puzzle (USA).a26 | `b8dfa4a273f675d52a30252aa7732ca85115fe97d99e44accd2372920ef4cb41` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dig Dug (USA).a26 | `6bc4a9cac205650447a461c5d0bcc99d9baf93edf0d745dd75e147963bcaaaf3` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dishaster (USA).a26 | `139dbb5b9667fcaf3a19afa85257454ba9f68ed74b1c05f01a3549a422241c1a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dodge 'Em (Europe) (Rev 1).a26 | `c57d60b6bb9ae207524201294507a19b2ecfb3f85915fd2e0e5184e87a419681` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Dodge 'Em (Europe).a26 | `70ec380e2ce9dce93cdaa3eb7aa1415edb79f9f6a31b1540f1d670e3386404eb` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Dodge 'Em ~ Dodger Cars (USA).a26 | `f8346a6cab02d88fcffa92a5aa96a77ab0aa25b559a1c21095041032e9e69f37` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dolphin (USA).a26 | `4a1c97d3b3aa2150ae61488ab0d27df747a04bd7454c4a0ba45f593bd9369cde` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Donald Duck's Speedboat (USA) (Proto).a26 | `c9e3217ed0ba5053ffdca1cbccfbf92b9d6d719c20577b429bf3380254f15d86` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Donkey Kong (USA).a26 | `538e271407e649e18634d30d136b452ccbf6741fa800e7af8d46d4bdd57aead1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Donkey Kong Junior (Australia) (En,De).a26 | `b10eba4e6710d58532b0e35ea28b733a8a154496acfc49c86566d224a893e66b` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Donkey Kong Junior (USA).a26 | `3c6f3b5f0d0a5707de1a263a44d6edb49d91fef352fd863e2a9818f427d129bd` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Double Dragon (USA).a26 | `9fcacba921c1bcbefeaf272448a24e634f936027edbc2ebf5ea7e35defe0ad0d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Double Dunk (Europe).a26 | `60f467685a45e7c9b750edafa6fb49dd066887d0142c91caca9ed07bb9c5abcf` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Double Dunk (USA).a26 | `c0ea53a91a396638662e2d37261407d6bc9d1b1f660e3101b2098d7ef2bc3190` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dragon Defender (Europe).a26 | `688022071decab13a08033a71d66cb750af409d7c71f3469eea19947a07bb0a2` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Dragonfire (USA).a26 | `65b2f8f5597e9f00ee5ab34bfecb5efba386e5322092bd465639687aa10b8031` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dragonstomper (USA).a26 | `7db755c70caed4339a7e645dbe7dbe57d9510c7af088d9399e7da7bc2b1dc1f1` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Dragster (Europe).a26 | `33c719ba9e42c18005bc616b38999b920535e2b4bc3bd63f12d1ab1cc87b7c03` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Dragster (USA).a26 | `fa48295f4b171323363cae75d008713d52cd9d3d296863ca1edcfceec6d54abe` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dschungel Boy (Europe).a26 | `7bcbc7767a04b90d8a2b515860c42a0d24b1bd786a0756d53d5e7602e2f1b1c9` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Dukes of Hazzard (USA) (Proto).a26 | `4c07ba23d94a1392bddd3e2773e483fc546f7a0c4df44996a8bd5181bbc7b7a5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dumbo's Flying Circus (USA) (Proto).a26 | `9db5e037acb2fe93fa16ee674b752967af79b016abb7dd0829d465e57c535904` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Dune (USA) (Proto).a26 | `5d196314cff50c7a22e7d56769b23fbb47500ba4a3e8b70ff235fc13008c13ef` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| E.T. - The Extra-Terrestrial (Europe).bin | `2eecc3701d10057e3300bdd66b6a5f69b3e49835ce956c2a7bedc71a4e63a1f1` | PAL | PASS | Recognizable title, menu or initial game screen. |
| E.T. - The Extra-Terrestrial (USA).a26 | `e9539483b4f51853888cc5db075eb0155bbb2e6c016a3e6eadd6f19fc1fa0947` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Earth Dies Screaming, The (USA).a26 | `abf3ef4dca0327df2f4b98a8099d7fac294b877fedd8e900ff58e33921658dae` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Eggomania (USA).a26 | `addf6186403581ca2b51054824d4977ea4b3bd7ef22a5074bbf60da21e3da7cc` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Elevator Action (USA) (Proto).a26 | `f3b3ad03fd8cf9f348d31c1343580a7a9220d1f06c193165df277e47757a8846` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Elf Adventure (USA) (Proto).a26 | `2432d5ab72aec25af6ae0d3735c11b64721fbdd770e3fd9ebc78bc688e82caa9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Eli's Ladder (USA).a26 | `d1ca837c616124cd58e0353fc6ba381bc164c015da09a8027fad23e1403c1d94` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Elk Attack (USA) (Proto).a26 | `e418da9e1f77e0fc53bb0fc1f38c85cc69d44bdfd5d29d6e648089e39a53bd97` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Encounter at L-5 (USA).a26 | `f727e606ef4ba7c6b3672c1dad9e26d013b9d137fbbf1a90c48078945e50cafe` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Enduro (Europe).a26 | `80f68e734bf03f20cbeeca7bf779b408c16dfbdde4be7ba181e9ae5e73f1d810` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Enduro (USA).a26 | `6045c8be78c7d0bec29040022543a8c0b9e3672b50005a94bf0166f0f73be3d9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Ente und der Wolf, Die (Germany).a26 | `004ec2d356f44dca69082788517dce3fcdb44558d9b6bcf351c6ed7385f9ddc2` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Entity, The (USA) (Proto).a26 | `16a6d8719eedb795e70678829ff5adcb185346c0c9ec9a228bfab6216dec5d8d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Entombed (USA).a26 | `0df632c6ceaab13047770d68c65a7e8375cbaedda12b70574d14ca908bb7210b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Escape from the Mindmaster (USA).a26 | `aafc51be42752b59613e29d25e04b5e0d3d67f840cae9211a0a0f7ebb6312093` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Espial (USA).a26 | `378285177a1ba670ff1de07aafeddcb183eba1bfc0f942e658b4123d7389ae70` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Exocet (Europe).a26 | `60209eeb0820843cf137106cfe9a8a63cd7d9c127a086f24dca4f42cc818ef71` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Exocet (Netherlands) (En) (Unl).a26 | `a8045670c17f819ea4642ededd44ec1da7f3a952eed4444bcf7294ce5090199c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Extra Terrestrials (USA).a26 | `7c957c3b95f9614378a9350e29f71b9f206ef5955654e4aac575e82bb5c59a87` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Fantastic Voyage (USA).a26 | `47739550719f69693a946f2ea3c858765863c18f2b049277763c0ea5b4aafd2e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Farmyard Fun (USA).a26 | `74108843ffcd8f20b8aef1402967782d5bdee31647bc9b1c757d413395d91b2d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Fast Eddie (USA).a26 | `b2a39e6ce1e308e2ce089fe17ce300781260089e111f89e257d03e02f89d9840` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Fast Food (USA).a26 | `5cffef3e621571c96416477fb98279baaaedddcec2339325bda78208e2b8f74e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Fatal Run (Europe) (Alt).a26 | `8d6f3564b974f9e281eb684497513f06d172eb0e6a8a18b7775d99da970c4ad2` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Fatal Run (Europe).a26 | `93a93dc5d85279178b9da237828205195ed4dbb9f74604c976c36adf18c6c79f` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Fatal Run (USA).a26 | `57dfbfcb1de7cf122fb9d1844ca634c6843e5b1548dda590526e0fabed4809ba` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Fathom (USA).a26 | `b49c113edf576b9bf074c15279a0bf2b17b0e0f29cad43234e0c0701da461294` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Feuerwehr im Einsatz (Germany).a26 | `0f953f1e53187e99f2f441f1b26b36d3efa16317b329fea15aafa77172fe6052` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Final Approach (USA).a26 | `e62b876795480a00cc5a1f176325000606c33901ff31518ca56c224dcac643e5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Fire Birds (Europe).a26 | `440e2f9a7f2d565179d88df388c4edfeaf655367807c9ebab625f01b55dfe942` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Fire Fighter (Europe).a26 | `651e04c9edfe6f205c0fcf85a68b6e1b705d296309cb157bf802e78c8039b41f` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Fire Fighter (USA).a26 | `2f4568ac6d3742531f5fe5b7abe753fb15b0c75e34debf72b6e9be5e615f57ad` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Fire Fly (USA).a26 | `0fc0dcccc506de37baf09f78e29af0f984ebdc1e3508f650f2ee377fb5cec623` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Fire Spinner (USA).a26 | `7c8264996ae4a6616b70c055770144b573bad742f8c9a1fea93be072617d64f7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Fireball (USA).a26 | `1e07d636e1c6b32ac37e7d9db0a60196dcaf7e9b0e67ccbdc05e9401a0354fe8` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Fishing Derby (USA).a26 | `84753bc6ecb4dd9f47cd267f1fb15e16b18f7b2b54fbb4ea8207750009171cc1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Flag Capture ~ Capture (USA).a26 | `715f5a01788d83a8ae5e5d11959fdbfbf7e94cc156b1a58979a54269b35f3a0b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Flash Gordon (USA).a26 | `fe1509f2781b30156ae2888c9a38c47bb15cedaee1711463e8f92ec102fb1490` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| FM Sound Tool (Unknown) (Proto) [b].a26 | `747dc8c5de678e47e85404c3f0ba8a8d0823eacbe4293c51342073dbff9a8169` | NTSC | EXCLUDED_BAD_DUMP | Archive-labeled bad dump; loads, emits audio, no VSYNC. Expected diagnostic output unknown; no patch applied. |
| Football (USA).a26 | `82089f56f14c63887dbf02a755e6d84ab71258a46cda7dbae3b67c0b116bd6d3` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Forest (Europe).a26 | `aa62f98c53218c5c5275dcce01adf8b7c5cd423fada7d0a147a5aa4a9a6f8240` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Fox & Goat (Europe).a26 | `f46537b38a7301691e52514af7adfc2d60e461fe2e86d29fe736e790b0a18461` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Frankenstein's Monster (USA).a26 | `1bebe4cf0e225c069c2858dbf59652abe7a53eac4aeccc1855f4a1af88a12abf` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Freeway (USA).a26 | `3ef620234b98f22bfd7c06d2467bac9d208e763c9f4309452384d59a741ba893` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Frisco (USA).a26 | `3c1f6d04b81fff71bf77c2c62e7b257b301172cb7b46e3d313c8fcb7fcdd9067` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Frog Demo (Europe) (Demo).a26 | `8d35141eb18dccdf33da52cda03b7e374042622666efb6c0dc114fca981c83b1` | PAL | PASS | Frog demo sprite display visible. |
| Frog Pond (USA) (Proto).a26 | `5291acb8acadc8e5982bbba9ac00fc418c78d74743340232eb0d5a7ef3ad657f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Frogger (USA).a26 | `63e0229b80f871c6fdda8ba389583451cd5cd54be07ca32560edb752280ae04b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Frogger II - Threeedeep! (USA).a26 | `fd4c43d5246fa17a162c0a09d8be88331f8d408e8e86651609d126e5f9ca385e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Frogs and Flies (USA).a26 | `f82653b88b9a5634c35560bc6cf236d68df002b1effc4677837dbb485b771a55` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Front Line (USA).a26 | `62383e6484a3759d81f27fafce42a8b6c6531439665f201ac1847cc908e80cf7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Frostbite (USA).a26 | `cbfdad89480def69d922adf16a1d89d55a6cb515929edf74e5bea884c9fb7834` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Funky Fish (USA) (Proto).a26 | `e6e6f86f8a9f5b6af74f60048ff9a04afb600e30847a0c47e0c98bda1a77be8a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| G.I. Joe - Cobra Strike (USA).a26 | `85601c749c176542d1d1d6c259aa79bcc8fc3ea295373f16881a35c88dc49151` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Galaxian (Europe).a26 | `faf29a4ba137f768c062df95db6ccb442b3aa2dcae7ff290d4deef29c0006e35` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Galaxian (USA).a26 | `157835de83ddfb0008d96ea50ed2d143cbece4ab1b10cfd5050ab91adf34be47` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Gamma-Attack (USA).a26 | `f048a313a976be3bd84b828ca64240a68d925a09c855b0f4910ea97b64f70354` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Gangster Alley (Europe).a26 | `d20c76d734804b24c712474ca4fe7e651f350662f5c72254ef660b7ecf82ee5e` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Gangster Alley (USA).a26 | `4e7550f90d20c4773162345a1a88cd8ccb6bd131dc288b8bcb61d42963999d80` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Garfield (USA) (Proto).a26 | `f34256ede657dedbb060bc22ce48931c42b5cebe3ebdfa489b7afa71780334ec` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Gas Hog (USA).a26 | `c8379798a20a19cd1de0dd65e918482f5d254bf66e90115e50e13a9b576e4b64` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Gauntlet (USA).a26 | `fcf74945c9c79c0037e92e9a5c4443325188b594c23a4320c57c1937cf13c9da` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Ghost Manor (Europe).a26 | `91f978e184c8802a93f01aa30d307579aed251a87845f8853882ca812b1c61e2` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Ghost Manor (USA).a26 | `2a12672674a2b60c0fdbbf0d431953c3fac18edc587d268402fa8cfa495e0704` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Ghostbusters (Europe).a26 | `114fd3cbabc4f0dd1acd342b02bb4abb180b9384f7024faacdce4b4fc31eb876` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Ghostbusters (USA).a26 | `cf9ae300893c7c4d16c81693a3d82de90c6398815855a28229c3941e40919d89` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Ghostbusters II (Europe).a26 | `73fb3045f6e86ad26222b17ea6dfb14f1926d2338723ecbbc0cc0cd5473df46f` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Gigolo (USA).a26 | `8e56281d3591ef94f5687a44d26b9317dfe4068afd34647165f1935f98a4d1e3` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Glacier Patrol (USA).a26 | `e63d596abf69cb96aa4ba258e5761d8eed79e48240e4640b4542603e6afb6932` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Glib - Video Word Game (USA).a26 | `c6c0a2fb0e0ea61975ceb0a0b12475b7b05f6d0e730153947f00c5f3829c5992` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Going-Up (USA) (Proto).a26 | `11a7121717799be26adcfa5e7ce245f8c4760d561fa623c641f6fd963dffdeed` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Golf (USA).a26 | `80a2045195b03bde0b9f5dbb48167df373968fe3d3cd60af6785cd9ec44bd27e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Good Luck, Charlie Brown (USA) (Proto).a26 | `0b508d8a3ff5cfa1b847f23f2fcb39f097aa20d41e5ea7a2641a2535152d2c5d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Gopher (USA).a26 | `b4aff03aeb0fb1c8f4914b5a329f51430f00a2d9350aba24573ad78032dd4697` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Gorf (Europe).a26 | `569e504c01f99f3b32f0d0e62aac008532c4655b2b5e7c3603c805a2cb23ff96` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Gorf (USA).a26 | `426a27d193b27ab95a69df6e91aa63e56206d13800b3d20e0efd7409745d351e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Grand Prix (USA).a26 | `c0d2d12f6e4a8c25af3f007ab040c4c4a6351933157f3e77ec210c4e202505cf` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Gravitar (USA).a26 | `17a19cd7b5cae2b85f3a51fd10e92e141341f3e4238e9ea641cb97656a3ed0a0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Great Escape (Europe).a26 | `4da0b8cdafcd2d66c498732de57c84912217f43ad0e3dc145039ef64bd7c7ec8` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Great Escape (USA).a26 | `d1fc114da38c615e20bd4d63cd23f5b324429441d2e1a48597747c53db2953e6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Gremlins (USA).a26 | `cada899b496603370f1b98a6ed68d340c68f0b9db215342a53fe14c7056ee0bc` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Grover's Music Maker (USA) (Proto).a26 | `c4063f822513246e20970378e052a3a85551e88d73a0614a3eb2bbf27833b6c1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Guardian (USA).a26 | `9cb785255f064ac76643e9fd540f61f01e74ee80abfc925c92fe97bbf3845d19` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Gyruss (USA).a26 | `0ddbefb56007127d38f8e261f27a4b1cc33c6476d5a48ac994c64a85d0e30172` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| H.E.R.O. (Europe).a26 | `13112afc37f8ff533ee806590a0b45e79b408cd02f59fc2b40fb4747aea9f831` | PAL | PASS | Recognizable title, menu or initial game screen. |
| H.E.R.O. (USA).a26 | `75bd02ec75458ea4bc2cba9b85bb281c3f9da106123e4600b054f0934e36b81f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Halloween (USA).a26 | `eee9a72aa4f0d230973cdbbff836048cd698ba00ad5f586969847d3a92a24be5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Hangman ~ Spelling (USA).a26 | `412d5491cf02946e49139e4a435faea14c1678c1c53db1c5def224193be47ad5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Hard-Head (USA) (Proto).a26 | `d2695c4540fc0dd85ecb2934059a5450d9432eb292858736de8b1a37371ed505` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Harem (USA) (Proto).a26 | `1e9d5796eaec837c2668fe4a1ff4a24d74d23c60232efcaa617e115e57734479` | NTSC | PASS | Multivision splash progresses to recognizable forest/character scene. |
| Haunted House (Europe).a26 | `0be527feb2b847ff9e87b9c0f88a9ebc50ffed25cdd836788d430455158580ab` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Haunted House (USA).a26 | `c70550e8bcf6322259104a7e7f7147598a7ed5915f23af05bf78aefb842c06cf` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Hell Driver (Europe).a26 | `027d739cc272e0dfb2a2d1a2a083eddc7a31251696fecaec1a58b71a080e53a5` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Hobo (USA) (Proto).a26 | `aac1207086feb9611a11fd9b78252e76fb09c7ab3cdab180d4e86597e5ad8483` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Hole Hunter (USA).a26 | `61d85c553e91f04685b661906ddb0a2141450586b04716bf8503389c21a9b018` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Holey Moley (USA) (Proto).a26 | `3fc3c8579b823915e80f18024cb6807d25cd2e11a61d4da10c71b6ddb9d83f74` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Home Run ~ Baseball (USA).a26 | `213f3b12201b3d21e8515603cae231438eeac3b67dbb23e88d59aae07191eb2d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Human Cannonball ~ Cannon Man (USA).a26 | `fd6a367a69046ac14f89c6dbd78fc9076666528844735184a59f0def0843f0a7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Hunt & Score ~ Memory Match (USA).a26 | `64ab9b2eb2ae0de5ba078dc28f6f431603dfcb70289534a152cbeab0efa51ae1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| I Want My Mommy (USA).a26 | `c4e12f1c2600547033adf776d94a85d51401752fe487954a2f84ad7d670962c4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| I.Q. 180 (USA).a26 | `0ecffb54a2c78f952cdf8d3994fc97de3a4715ab70020099cf675b8d98c0ef68` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| I.Q. Memory Teaser (Europe).a26 | `7fd94ecc7bb2c3356da13e545ed9f8fd95fdfc4bea2e8d1fe4fde7b0a9316424` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Ice Hockey (USA).a26 | `fc8b861d9cf9c9d5f7f7677f22b39d512d249697b69c1e7dcf238c5dc8f44b60` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Ikari Warriors (USA).a26 | `58997c353bc5afddf86639740d20eef4cc8275eabd7472350581a0cf9da79831` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Immies & Aggies (USA) (Proto).a26 | `138d6cda0309cc4aa25410754c6b249e318d1ccad377e1f163b79e84644cd1e6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Indy 500 (Europe).bin | `706e269801400a549d87bd57cef8a27dfc90ee76272899726957db4dfc74144c` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Indy 500 ~ Race (USA).a26 | `a91dde2f9f989a0ced14a2c5ea1999dac2cf09b5af8c49d0739c048e4670087a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Infiltrate (USA).a26 | `5e76b40e130c43778db2ed4f50dfbf6684ee027b8f707e2cf008756c35f28ec6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| International Soccer (USA).a26 | `e9e29d67af9b8e6b508ab23d97edd4b6549e396ef9069f4ee76394d43019d6a4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| IQ 180 (USA).a26 | `00fdb8d330107e46597e102e3d71f58b683a9eb10aea50d1dd0fc1cf3b4f4d31` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Ixion (USA) (Proto).a26 | `18b62fed5752092bdf7f3f68ee289a5105d69b4aa53adca8e56b80f8382c95f1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| James Bond 007 (USA).a26 | `995253f0d3a2fac712c6ee3518f19fc5e6a8c800e2fd8dbfe49d45ad367a231f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Jawbreaker (USA).a26 | `ac81ffd6a75437c65da604e705da723c252ce3e9957387412982a1f184223419` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Journey Escape (USA).a26 | `963e2d3da52b6ccaff08c833b2d2cb0329a9b9d5f6b3265fcfd7e0830b914df0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Joust (USA).a26 | `4155df902912f18904dce1054d88d14e2533844836db11d92931774fe1224954` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Jr. Pac-Man (USA).a26 | `4faa16c4820cde015dfe9a261787f9ee86904d427bf4aab2bf661acdd0235497` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Jungle Fever (USA).a26 | `651b1915420f0398423899c10587959d37db957409cd8c017743f1b409e0eb19` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Jungle Hunt (Europe).a26 | `17f64bb9793c758391e33652c6327f8cfd39c4c9d9926c5ae409426ef998b971` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Jungle Hunt (USA).a26 | `8b95e99dcec70be036720f2b0c0c3c54e3ef023f2e4685e1588116ccd88a3de9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Kabobber (USA) (Proto).a26 | `c2d35dc8301ed5499985f2b4a8abbf443f21b280e514f0bebd50149e4f4193df` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Kaboom! (USA).a26 | `21363eb5ea5ce8fde85942948212f0ebca62ddd75d9d92238f989ddf8e8de308` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Kamikaze Saucers (USA) (Proto).a26 | `d1a629da219292394abbdad85d81b966c8d28c8e2ab2d491eea054b9ffc5d2e0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Kangaroo (USA).a26 | `a2826eaea3a854b63b4ca1d7423f1b3347311e0552c6b1f35065e50b2cbca523` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Karate (USA).a26 | `31337507b0bc8b2802ac52385353ca2ddbda5b640d9fb2eb2d3bce99619cad02` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Keystone Kapers (USA).a26 | `10fc464822fcc94d5573a772a9a4fdaf17c4d08a2e73015ab010f08ed124b02d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Killer Satellites (USA).a26 | `4c3ec916a153580ed9c2299d8ca20d082af78ee820967a0d30b18cb93c28481c` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| King Kong (USA).a26 | `237207088afebf7d98ef6a18b4a7186adfca9ce8213172569d434fdb6c2dd0a1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Klax (Europe).a26 | `8f3f1968519fa8350922236685060564f671666b755d6ef7222d49cd00e9c90c` | PAL | PASS | KLAX title and tile-lane playfield visible after extended input run. |
| Klax (USA).a26 | `8022285aa992939bca47939ea762aeaae10dba898697017b80fa91096750566b` | NTSC | PASS | KLAX title and tile-lane playfield visible after extended input run. |
| kleine Bar, Der (Germany).a26 | `8f2e6ec54d1e0f02a1a8ef1f63bf80372020de54ae6d9ce8903e27a911d8ade8` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Knight on the Town (USA).a26 | `819a8d60dee5922dda5091b2c48e4c9eae3f29474c37b989a9d69de0d29535ea` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Kool-Aid Man (USA).a26 | `727593fbc0813d563b29bac8712b7b40386db1c372fca3696125bdb6f0f137bd` | NTSC | PASS | Wall opening and recognizable Kool-Aid Man playfield after longer run. |
| Krull (USA).a26 | `b40f10d14217093082b00b302bff8c6faa0d64c5221e9be36ea0ceb12477517a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Kung Fu Superkicks (Europe).a26 | `814fabee2cfd544002a0cc184a9ec8a09cba7dd7ca79e8ea452623cca3c63927` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Kung-Fu Master (USA).a26 | `3f6501a649ad83e970a25827bd492c56128c36535ae2c96f94bab39b27f939ac` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Kyphus (USA) (Proto).a26 | `3fa6044168d06d883c6fc6809410b7c5312f2abc5c261813c3dfd60fc72ced82` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Laaser Voley (Europe) (Pirate).a26 | `81c9709716d97c858a4bce20970f527c57bd01a7497b963e52644ec6792a6d0e` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Labyrinth (Europe).a26 | `8533208a328ad34657b104a6eec7e7973ef44810790b538e976114ac403f70fb` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Lady in Wading (USA).a26 | `16cd3cf7621fc770a277f86c0926df7103c57c26a8bb4cfff61fb911c1c0232a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Laser Blast (USA).a26 | `9c7ef463fda147fd9711e9a1bacce2080d0323b9d6128885183487bdfc977d8c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Laser Gates (Europe).a26 | `af693433df2eca90648b7015dafe9f9c72d603c5c91d980bf196fe3091903619` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Laser Gates (USA).a26 | `b64a3732a9a6cf68d40c99374a3d7fe23287598c020aba69fed4747d470d1b5c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Lasercade (USA) (Proto).a26 | `970973851f0c513cae2c9b22d03c0ba66a740c9c0865d72e506ac2fec753bc9e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Lilly Adventure (Europe).a26 | `6431a0ef0586e411304782da34ddc7d10f3d0028daeb95a6181d2860d1c028e3` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Lilly Adventure (USA).a26 | `df2ca528f523e8c9b77729ce1f82761eebbae2c7152ffd64b3de63a6819e562a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Lochjaw (USA).a26 | `9f22641d54f4fe8b555c58bd30a9a117a86d5ebbad9b473bbe4aa6dbb8ad2781` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Lock 'n' Chase (USA).a26 | `8e3bbcc3e0c5aed55a9cfa01e53b42fd55858d7a0a9619c84e10c56400278a68` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Lock'N'Chase (Europe).a26 | `b767a55b69a9ddb14c722a794506a195717e7268d841a1978ff1b6e159d6e2e2` | PAL | PASS | Recognizable title, menu or initial game screen. |
| London Blitz (USA).a26 | `c3a8849a605f294975cee4758b3178fa42b7217991bfaf14b112c6510f7d430c` | NTSC | PASS | Rank/street-map display visible after spaced fire presses. |
| Looping (USA) (Proto).a26 | `65961646e6c8181bcf5f99aa37f31297d25bbdeb7b22cbab7c207a3c9255ec5e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Lord of the Rings, The - Journey to Rivendell (USA) (Proto).a26 | `30f00bb3373ade3cb032a352a806a597a3a060c5677d9f5a8ec2b1d02e35cdf4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Lost Luggage (USA).a26 | `a112959fa85c9b0654db82f20f434ba733f72407e69442f24ef37776baae1f3a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| M.A.D. (USA).a26 | `40016dafe9b032c4e56caa3d07c01623503677c41c316000bf6f5ec5b7f52453` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| M.A.S.H (USA).a26 | `be74dfaffb5d62a85101c3a02cb3c49596f7a9bc84326f67840e30a60c73ca7a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| MagiCard (USA).a26 | `b63b7945ef4be1a7cb777dc854f88bb578a289b90fe2cdb04a8eb56393af871a` | NTSC | PASS | MagiCard numeric/register display (diagnostic/programming equivalent). |
| Malagai (USA).a26 | `581cff8a71cd20611e74d631d4aa7c0699806df169e1309c11c8739de37b26c1` | NTSC | PASS | Title and maze playfield visible. |
| Mangia' (USA).a26 | `68fdbb7d2df0064f44957276c6e2e8e414909de66cac69a0c91a5501d84f3147` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Marauder (USA).a26 | `2c613d0ef1670d0fd07e119ab50371ad8b9c73486634301d021b26c3291e7361` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Marine Wars (USA).a26 | `12fcea0a9f325c25b58af3e85a85dd271a700efc8c2d83f996246d16fde2eac6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Marineflieger (Europe).a26 | `617313182d593c6d011db42e27022006440b87d632d31804ebcc7d2a58277ea4` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Mario Bros. (USA).a26 | `dc6d9c67879275520a914901e9bd135ac5b4da80ae949ac5333789267348e307` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Master Builder (USA).a26 | `2ec765753f1562a11424f4fd29fcc1bd9fbd2e09c804c617362a8eac768e3f8b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Masters of the Universe - The Power of He-Man (USA).a26 | `970c6a37cce56db2c2a4b676240dff4298598da129c3e0b70ee9e07b5262d17a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Math Gran Prix (Europe).a26 | `5a0026eca6620e1b4214b49d3b194a62151342e545cc19a6b6efa9febaa2eb82` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Math Gran Prix (USA).a26 | `a5ed46b56192432211d5fed390cf74b6effe5ab544a7d27a486c2f40e503cebe` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Maze Craze - A Game of Cops 'n Robbers ~ Maze Mania - A Game of Cops 'n Robbers (USA).a26 | `a2d841d1a8c6c3e2da06606dbd897fa062410457414e5bf865b0c7701ca8615d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mazy Match (USA) (Proto).a26 | `061eecae60d3b391db8c356ecfa5c6a54ab490a27e64a1c98ae01fcbd2695550` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| McDonald's - Golden Arches Adventure (USA) (Proto).a26 | `1ebd8ad31bd975cb7f15d7b104fc3ea059d2b400a50a5934fb97f7a7b45f9dd1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mega Force (USA).a26 | `cd5b8ae212f3a0112f186dea0144cd160a18709508f58b20ff6cb1c5f1dd1cfc` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| MegaBoy (USA).a26 | `1bbbaff7f1f20c077623f7e4052a5ae23e844ad5b96084137a39b3b8e71a4d93` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| MegaMania - A Space Nightmare (USA).a26 | `78e755782a00ac960afbf818f9446918f4938841a91b5d0fe47623b13e62feb1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mein Weg (Germany) (En).a26 | `87e0d6db2a82988c91318c8f883834833f51f92368783759350e6d3af983873d` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Meltdown (USA) (Proto).a26 | `023982896eda3bf7853c3b4ca5ba4c5604338e6866148fa8fead36036b545cdf` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Midnight Magic (Europe).a26 | `c71e0a6109c58e2e2185ebaa305ebcbd43b97117e5bd2cb7b4b6f437396360f8` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Midnight Magic (USA).a26 | `fe6493171a94abd7d43724f8865f8500152d568580a084e769dd2811dd618277` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Millipede (USA).a26 | `f11db0cee34f2ccd7490275954fa0fb2e88ffadeb1031a15d1d9be3e94000bdf` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mind Maze (USA).a26 | `a32beea483f90cbccf0dadda2a3fe894902155c91995f1b98f5b67fb28ce71ff` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Miner 2049er - Starring Bounty Bob (Europe).a26 | `7a19ef5a2cc78cf020f310488d81891dc5ed3df145ca13909b3a21a3b3c1c49f` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Miner 2049er - Starring Bounty Bob (USA).a26 | `61e31eaa5cf4908d3da724624f6e447a534503198927c6cb8f68921bb41a536a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Miner 2049er Volume II (USA).a26 | `d85fbf692981248475a67bf4a805a048cfa1ee6763984984709e6260e8388cda` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mines of Minos (USA).a26 | `4037aa5de115361f6df98a66eca42d7ee8faa039c2ee9b7c61761bb3592cab69` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Miniature Golf ~ Arcade Golf (USA).a26 | `08c03c9ff0b188c20cd0c9d902c5af1c15a3ae1f39a8978f69ab697ae3e63be4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Miss Piggy's Wedding (USA) (Proto).a26 | `2860450e287df3a8101d5e3ebbff8c1ecba8706207fd9564df267c5a850db60b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Missile Command (Europe).a26 | `7af8862d37fadedfb931efebf2b9305bf9b56642259323d6ca595f67e77a1ab3` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Missile Command (USA).a26 | `46c444b91854e3652cc00facf52101d3c9fa3528eaba7674cc790acc3ad59086` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Missile Control (Europe).a26 | `ea1d120615427b489fe8c99d7d2a6bb91adce0d686036af393a5beb69ce4d5e7` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Missile War ~ Astro War (Europe).a26 | `bf4706dd1a3b2c8dab2a0cf14ae67c9084ded61b38ba337c5263c58eea3ed7da` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Mission 3,000 A.D. (USA).a26 | `5e955b2134243b928311c47ebcfcbb6e20f41eb0dc0c23cba7932a19e7b0f073` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mission 3000 (Europe).a26 | `df0570f6a1204a0537f0182fd3b772ddbb9378a1c180749e28e18f2b704ab578` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Mission Survive (Europe).a26 | `d44072ecbcaf96ce26922082137a5da63e7d55dd52829d252b446e240c9ce037` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Mogul Maniac (USA).a26 | `ccb92936fedff331520af14d5728730099b4ed5b5d0117a402566f09bfaef036` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Monkey Music (Unknown) (1982-08-18) (Proto).a26 | `09adf7281dd28f6c249b569e82b32e1bd0728186ac732c710fea8305000046d1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Monster Cise (USA) (Proto).a26 | `289be9be5cb1a0e69207382f02b81b33e7a08ae3bd8708cc7fa20fd04dec8a46` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Montezuma's Revenge - Featuring Panama Joe (USA).a26 | `69d363a747549817599cace65572700dab9ea33f3a5f91979454fdfbeaa837c0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Moon Patrol (Europe).bin | `6edf1a9bd3e180f848919b471c58925d5fb99b394b0520177fa934ee03cb920d` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Moon Patrol (USA).a26 | `da012153f38b49a69abd65dd39bbcb0aa9697d323b413186f02ba628486ecb88` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Moonsweeper (USA).a26 | `16ff2ab329443e9148661938723f2def0d6933bc3ac64cf3acde155e72d06fa6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Morse Code Tutor (USA).a26 | `82fcaf2eed7327cbf56650cc8dd4ba0393000821a3b65dec9e2a2cb54ebb1d73` | NTSC | PASS | Letter/dot-dash exercise display and tone activity after extended input run. |
| Motocross (Europe) (Alt).a26 | `d78be95b575f5d26ccef39078915141402020e1cb1bdb0b91344d8a374034dd8` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Motocross (Europe).a26 | `cca85beed6c3b61cb1cb4c9a6ad467743eedfb5c0bb5614c5c49e5d99da1c244` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Motocross Racer (USA).a26 | `c2bff31e87cbc67f7a4303cfd8a332778eeff2f8722a382f315898fa0b3bad8c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| MotoRodeo (USA).a26 | `d5110a77b3b1679a4d3b8176fc68b625f8ac1cbc79c6b2529a3a31844799c008` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mountain King (USA).a26 | `67719a9641620bdd99a62d1cef858f45ab4656283e8e4df4446385f6a50fad8d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mountain Man (Europe).a26 | `ca4874c450b30666dbada5a563fe1d785bcf284eb98c9c0be1d54d9aebfb3c7b` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Mouse Trap (Europe).a26 | `4b2480f3204d6b37d919e42a1ffb026419e8cab073b001e885930a869fd11dcb` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Mouse Trap (USA).a26 | `a415e358737724bad837dbcf6bd563d064c1f98605d4063db6df8718c0a72a3d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mr. Do! (USA).a26 | `3f7953011c5163f7c687d62831d026208f376f1b63b65650f25f375a3a6767f8` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mr. Do!'s Castle (USA).a26 | `8701859bb0e7deaac3e26c19e5b5e052470e94f822c7da52b83921eae1fc65e2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mr. Postman (Europe).a26 | `02b1881fe22b4023eb0354900c8e29275624471511c8b3d047cb7144a8132b82` | PAL | PASS | Postman/obstacle scene and score/lives visible during extended run. |
| Mr. Postman (USA).a26 | `739b0f98cf5e101a912209ebbd003655cfddf22a5c1bd9af3bc3597e135fc7c9` | NTSC | PASS | Postman/obstacle scene and score/lives visible during extended run. |
| Mr. Run and Jump (World).a26 | `ad7fe7ce6abbbf16967880173fbea67f3210ad5b0d629c6ec3f8c8137a1d0a93` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Mr. T + moderne Ritter, Der (Europe) (En,De).a26 | `c0c89b8f8900ffacbaf1941317602f3e2f533716597f51cd62e1ab18b49b6a1b` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Ms. Pac-Man (Europe).a26 | `5d21507ddf7c0f75283dfaa39848e9af9fdef709cf62ce2b1564b2155c488eed` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Ms. Pac-Man (USA).a26 | `dde0b43c5dee7ce1a35ac8e2f625b32a16118512d9be4064115053b972280b14` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Music Machine, The (USA).a26 | `0f0eb1a0dd86b2d21d8d9ca11cc1ba217d189add1d1350e8b41c763ee255c674` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| My Golf (Germany) (En,De).a26 | `63e340019efc55912b8f2529fec8de66f58a7119458069dc0366e331b08e636a` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Mysterious Thief, A (USA) (Proto).a26 | `2c3d17e6982cd7b71ceb562fe1d2f04e0e0e4ed6f7b9bbc68ae283eab7107367` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Name This Game (USA).a26 | `cc219a7246e8f9454f3bd77345b388fbc2c7343e4ea0c4c864a2eb9b0481882a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Night Driver (Europe).bin | `705ddc635aa6a48fb1feea9648a9f334ebcb0acfef43b070825ff7e5694cf8fb` | PAL | PASS_WITH_CONFIGURATION | Left paddles: continuous accelerator, road markers, dashboard and cars. |
| Night Driver (USA).a26 | `19b9d0d0adbdb452ad7eb24b47017d92dd1d7cdd7b492fb67ab6dfc5a0f5324b` | NTSC | PASS_WITH_CONFIGURATION | Left paddles: continuous accelerator, road markers, dashboard and cars. |
| Nightmare (Europe).a26 | `6abc145905e16885678b11c70342433242e34f9cef17c2af40f972f7047a2983` | PAL | PASS | Recognizable title, menu or initial game screen. |
| No Escape! (USA).a26 | `e316aa27e0a9f5dfdf4fad3c73cd2805264d73013527becb933dc9c6c1daa7fe` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Nuts (Europe).a26 | `8a7f128221a993297b6eada3bc496e31ebd3663e0268ac35b2557fe917d054a6` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Nuts (USA).a26 | `11c8837fd899c6f0d5077ca7dc3cb662223e8284e849a00f0dbdf3d60203c99b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| O Monstro Marinho (Europe).a26 | `874a15c0007e73f8e0bc6470188780a973918b812f3f765d57dd7089bf75aedc` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Obelix (USA).a26 | `ca688cce576e347a2b588bdd1761823cea3d44a3e358f086be72998df0acd8ea` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Off the Wall (Europe).a26 | `ec71dc9faac6fda6a2cacbd0c7a66c50ad6a964f1cd188e28742fba7cd3380a8` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Off the Wall (USA).a26 | `54aa13b4ac9c0f9a74e7faae8d0e1461f5025d1d0b13f2fd9a00992440624f6e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Off Your Rocker (USA) (Proto).a26 | `833558fed85863fdfcd9ee2fa28e810ce5695470c3b80ef561460577399dbd9c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Official Frogger, The (USA).a26 | `1d6a49b08c4ce2370b86594939b203d581ca4e29e106b4f8af5c25b7501582fe` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Oink! (USA).a26 | `16c0c373238d0886c442a713f61883e1bbaf00769d190bf42c33f229c08695d6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Omega Race (USA).a26 | `03421b617b273c0f59df7792d7194537aef66f672e031acd7ca20e4e4dfd6eb7` | NTSC | PASS | Recognizable Omega Race initial arena. Booster Grip gameplay and physical calibration outside this sweep. |
| Open Sesame (Europe) (Goliath).a26 | `1e87f6dc5cdb5c0cdd6461cfc5a0b8b1d1117373c827feec751425bcc1ac3afc` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Oscar's Trash Race (USA).a26 | `ad96fb92c12f3695b907045ea6ca1880fb7ddcd381c651fd262cae0f23c1b28b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Othello (Europe).a26 | `4d97edccd5c95a92df66dc71f281c30306a7528017e0a2bffda8aea5656053a4` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Othello (USA).a26 | `4b6874f3543a5dc1030c9c8e5a65c4eaf9b976e38e53bf1b21158212e4a61213` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Out of Control (USA).a26 | `995bee5fed501f98ece6998cf70c51f025969a11a8cd3c3e26eb24607fd3d99a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Outlaw (Europe).a26 | `7915605c9ec33fe108f64abf80865ab6a12c90c104854ecadf1e25547f2374db` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Outlaw ~ Gunslinger (USA).a26 | `63d022736f4f6310fc64837a85b6f2d7f3a4c0ca32af735c316c0ca5a0b8a51e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pac-Man (USA).a26 | `58e781b472e0583b851b7e56cbfe87bd8294a291e6d39d49d7c999107ed5b918` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Panda Chase (Europe).a26 | `2e0bb70aef57defdf5666d28f3651d7f3c99fd6bdf9abf1c527257a8d6e4791b` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Parachute (Europe).a26 | `8d583309f231702edcaec30890f6913b8707ecba42deb413210eb77e45c3df67` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Party Mix (USA).a26 | `1ed76f375179dece5bb06227adcee6fabd9078354ddd3e7110b09c9cbbebe5e9` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Peek-A-Boo (USA) (Proto).a26 | `021cb6ecc16a127e0c217c7f25fcaefe21515ae96d25734c2af3ea8fe7e6f8c5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pengo (USA).a26 | `e810f5b5ce6d8a4fac09a2a4f962817da0315708812b942d9c11f501de5ede65` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pete Rose Baseball (USA).a26 | `b349896222344b416ce58bb9686af972e313e6ef5e48c8f4cb0eebbe13eb868f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Peter Penguin (Europe).a26 | `82ef295ab2455b7ec7be2d04de0038b71ffef85b61f6bbcf02667b21c0c84565` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Phantom Tank (Europe).a26 | `b849cf392ced370bbb01b4ad775d77640dc607069891f46ce4f53a3ece5995cc` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Phantom UFO (USA).a26 | `628403f991e856566794d154023e0d0e735698675a725738305024cb13c862bd` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Phantom-Panzer + Phantom Tank (Germany).a26 | `51e83f7917be801392f52dcc54e821cbbc0afe0d86c953fe6a06e3755eab8efc` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Pharaoh's Curse (Europe).a26 | `9c26788ed3001394e13413c6ddb93b02500b556b8b8b47d3eb18a32590754ca5` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Pharaoh's Curse (USA).a26 | `b726b4992722ba2bce473e769ab6389a631ded0c8b3942d630356bc78fb4b00e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Phaser Patrol (USA).a26 | `aa75539f8e8b781a6051d75b3c871bc8ccca7d9951f7c5162f2112a42b69cd81` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Phoenix (Europe).a26 | `910a2d93b4f436962e0480b71321ffb5ce42c91e229b2fbe2734146ce18183fd` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Phoenix (USA).a26 | `b01085bc5227a04b974846fe06b4018da84fd3e40ac6d1368f7f6bc07c336dfd` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pick 'n' Pile (Europe).a26 | `68c7a1bf57915cd270f9a587d541e24a27584d4b073229334c2aa9d17062cdc2` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Pick Up (USA) (Proto).a26 | `0706f57afa2b3d93af22100b936bb72a4e3de3a1d107f37549e9f6de305ea38c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Picnic (USA).a26 | `29553e77ca40836574ef7674dad9919091360897638bfd938035f78fa47b6b40` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Piece o' Cake (USA).a26 | `7dd60d116913bbdcc9d509b967188cde2c2d413bb0b32c3ee3ab8d456289e823` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pigs in Space - Starring Miss Piggy (USA).a26 | `1ad34d874970d246fa033d5085656132d0a69791c2b59aba3a10ee55c4bcb631` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Piraten Schiff (Germany).a26 | `98defe83afa74f40fac8b65dad81f303ef34b39bda8b2e1001500df5fddd5084` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Pitfall! - Pitfall Harry's Jungle Adventure (USA).a26 | `c56c99d9e00136a015a485851e0e925c6327ea2b20aa7d3daecfbd7f9afcfdf0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pizza Chef (USA) (Proto).a26 | `0df171e4bb0cc3b987d5dc0408ff11b703cad2bc4b6b8ba6fdf125a8845efa3e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Planet of the Apes (USA) (Proto).a26 | `99568dd9d8359df44293d5a2f2c783ceb985f1e9cccc6edae78ab818e45584fb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Planet Patrol (USA).a26 | `a24c77075df4949bcd6e53dec6d00eb5c841e0fcaa2520da8f8071acc61687c0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Plaque Attack (USA).a26 | `bcb7d5be3bc206e39b300cb9caa7a77def6dc8da9e75c8a2de0b6414ba79a570` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pleiades (USA) (Proto 1) (1983-xx-xx).a26 | `c4b7e4369ba2b4549e401227971cd637c1036b5f69c4d2deba1586abb3b0f26d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pleiades (USA) (Proto 2) (1983-05-06).a26 | `ccc4235c53c32e5014bb77cd8734ef6931a3ca3e34edbc05811d90f3ad75d18c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Polaris (USA).a26 | `07aeaa39381cb08f681039c148534d85af74843c8a70eb9342f5b1e11d619e7e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pole Position (Europe).a26 | `a6f7fe16c209d3b259ec622b0f7f6185c7ce94d1210b093f9df450e6d26a89dd` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Pole Position (USA).a26 | `fa147e3c5b9a908f4fc187dedd189d27573d427d95c30b5dd676bc905c5b4bb9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Polo (USA) (Proto).a26 | `b1583302a0d914984276dea3f3d2920ddca2f2f663fee5edce8265361a61bc2c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pompeii (USA) (Proto).a26 | `5bf23d0292af4d6ad012ff611ba3961470b5b9a9860bf142e602bdfca71f84ca` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pooyan (USA).a26 | `ac9abbfc272deb0305451afa3d5cd58849684691cfa25cede01251fab36c131b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Popeye (Europe).a26 | `e520c10b78dfb45f3597c5894cc9da5a159090226341c3bea94388437ea65b37` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Popeye (USA).a26 | `88d846d9b091676f28ed82c7fe66fc69afa5f76732b6fc9645ccaa3ab5cda4b2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Porky's (USA).a26 | `31e6efc749a7f6091f576384fe4dac77d6a61e8dc1695c1d55ff077158adac50` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Power Lords (USA) (Proto).a26 | `68d0a5b44d736c08cd78d6877825f5e8c5f87592cd78a088e15c89d1e1e47128` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pressure Cooker (USA).a26 | `aaf338d13a082921865159f7b99a4f0dec4bb30d809107d9ef15dd3d7b1fe209` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Private Eye (USA).a26 | `c8f9ce1b2e804b6778dbc20da0c935b2af7d7e998ad372d44df66f16eb4b98ce` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Pursuit of the Pink Panther (USA) (Proto) [b].a26 | `9dba13511622ed22e2e5a481165063c4af8006af9df5089359145c2de7e01485` | NTSC | EXCLUDED_BAD_DUMP | 8195-byte archive-labeled bad dump remains rejected; original valid dump needed. No trimming or ROM alteration. |
| Pygmy (Europe).a26 | `1d18a8fbde340f0db790960af636e5c2dccc0ddb6b52e0bb69c21682b25799d0` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Q-bert (Europe).a26 | `07886ee67ca91287d25d1a22179e77be2a00b334a983baa0d95f62c9f77ecb47` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Q-bert (USA).a26 | `3257221832a7607696b06b9985103c12a4c24c61b0c655e8f52aed8e38194b76` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Q-bert's Qubes (USA).a26 | `c8f1964e569183550ca749d8b84a2947f0ab0bac02acfe3d0d6da1c3475cf301` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Quadrun (USA).a26 | `22fc11ab11f0c348f50643e01ca24bba319b0e40065afe36fd6fd9f81ae67ee9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Quadrun (USA, Europe) (Atari Anthology).a26 | `4537bc83d85d4345d06c1867d82ea510f804aa647c9f3cec2936cbbcfb606b05` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Quest for Quintana Roo (USA).a26 | `a41b9162d4ad4b9f6366a63e7381b76638b0b7d70a15674a7e7484be898144bb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Quick Step (Europe).a26 | `9ab7fe54d3dda8ebf554db937918e0e1b88ff0787c4bac6796687f86ee17b820` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Quick Step! (USA).a26 | `3f2f32ed65aba73f235b7fb53e24e396f2778e57ad708bf05e3a629376f83d36` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| R2D Tank (USA) (Proto).a26 | `5ad2761fe37ea97a632a05817ea41dfe09a604850124b848fa62ebe2ed5acbe7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Rabbit Transit (USA).a26 | `b3142f534dfbc2c2c07c60864a290643455dfcfac96a18d3c6841eee9fe4959d` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Racer (USA) (Proto).a26 | `1e13dce6c877de6d7f627a4fb9b82f06bcd520e3ffcc5b3e02fdae0bb0ca50c6` | NTSC | PASS_WITH_CONFIGURATION | Explicit cartridge start bank 0: car, road boundaries and score. Automatic start bank produces no VSYNC. |
| Racing Car (USA).a26 | `176bc309472457cb949f27648570466d8ee3e8a581ba9364928fd4e78bf46d64` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Racquetball (USA).a26 | `f1a33b5c82e7e1194049defcfa88aa104f712c8f8585705f3648c706f5638821` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Radar (USA).a26 | `88a4fe906973cbbbfe5bc0bcd4acb889188a3fc6cc5cf89607dae44b9f343c3f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Radar Lock (Europe).a26 | `8a2dfa6378d59b17af8a9719a71382d0110132eddf97fbf34c04c7ac7d3bd163` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Radar Lock (USA).a26 | `c7939275b69ea76c605aaa83be69e07d771ad00f5ab6099e8afbcf0d3b845aec` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Raft Rider (USA).a26 | `c9618ac98ae18f00abf211c658ce10a45ea7ecdace6752a54d338fd7b321dd6c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Raiders of the Lost Ark (USA).a26 | `ec9752755bff1896ce16d90d9219fa73aec45033db4da20ac878528eb2fb459c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Ram It (USA).a26 | `83c20d0e6697d7073ed6e6bddb2e2c0a752aa06b2327c25b239e3744241f86b7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Rampage! (USA).a26 | `b8aaf537da127ec2dbc51449b8ccfc5bcee5574b6d62ff3e2420098addd6752f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Raumpatrouille (USA).a26 | `0e65754e0d7faf45160fa5623169a62150c5fa38515f7815a1fd598f83890614` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Reactor (USA).a26 | `1a6b9aeaf867bdfd9f317355fa6ee42bbdeebb60fc2ac2e90ca82815345bd7f8` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| RealSports Baseball (USA).a26 | `701ed6ccb844565c09fe24fbcd94ab3e512469e147fd4bf5ed5af7c5e20b160b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| RealSports Basketball (Europe) (Proto).a26 | `580385425d3db3dcb3b8afa639c07de071b2efed296811dd96d1b15a6459b1d5` | PAL | PASS | Recognizable title, menu or initial game screen. |
| RealSports Boxing (Europe).a26 | `937d0ce035220fbe8c8ba4bc8e7a239f0ae42c6cc1e86493cd094414d4a7f42e` | PAL | PASS | Recognizable title, menu or initial game screen. |
| RealSports Boxing (USA).a26 | `e99de83a134ae363e2aea1ec934ac7ee0f71e5ee1801620222013ad1bd39996f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| RealSports Football (USA).a26 | `f0f352f82192c9c60963fb0a36104122c9f55e16b935f1729462fa9546cd16ec` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Realsports Soccer (Europe).a26 | `70f11f4eaeb0e422aee30025017d857fcff4a7012dfde2d811cf212f2805800b` | PAL | PASS | Recognizable title, menu or initial game screen. |
| RealSports Soccer (USA).a26 | `143944d9d0a3aaedfe0c1bd3d825185d53fad007288b6f1cf51701dd7cd4c187` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| RealSports Tennis (Europe).bin | `272b206d03b200c73f131ab5ac4117e8d7edba21a404d2617917c0c1f5bf3a89` | PAL | PASS | Recognizable title, menu or initial game screen. |
| RealSports Tennis (USA).a26 | `b8a0503ec20b109727a92ac402bc55c2da3598a984a8487474e29d8f08d9765f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Realsports Volleyball (Europe).a26 | `6d4b3a1a80afdd2d17d16ebf173a346f6e5915d5d9643b33f959ef46cad97fe6` | PAL | PASS | Recognizable title, menu or initial game screen. |
| RealSports Volleyball (USA).a26 | `5eb4089fde823a5cf4da04f2dc36460aa9242fa3488ec9588c684de552cf5921` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Red Sea Crossing (USA).a26 | `539ad82b4e76d0cea6fd5a84aedf32601ab2cf675369b319f0352c12c775991b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Rescue Terra I (USA).a26 | `a6129aebad71a329d67a33d3d5701391677614aeb50c1e1159c0c15bedef5fd0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Revenge of the Beefsteak Tomatoes (USA).a26 | `5d287ac1bf8ca272fb4344469ae023ac6b2291a3b2a7ea93fb38b3d99bde335e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Riddle of the Sphinx (USA).a26 | `8951c2884e7893e4c5f9d5060bbb8ec10e2f59fa2d2032f11762016908f71d2b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| River Patrol (USA).a26 | `77bc40fb3bab7494d98b3ac9100411e1d51e6e66e8d41ebb7cf93555fdd9e37e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| River Raid (Europe).a26 | `4081dbae4a2f78abb77bd840453e10d9034de72a345b009141dac6b220fe2166` | PAL | PASS | Recognizable title, menu or initial game screen. |
| River Raid (USA).a26 | `4c6842b8af64fc75e599b773821b3e6bee8e5028f5d63414821b0d63f0b2dfe9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| River Raid II (USA).a26 | `6715a2a0cb2db46665b139dbd5c5224238a3df143465334ad873f3ef9c5d4ee5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Road Runner (USA).a26 | `4b6c2e68d6933b8bc79983f6a3bb11bda695b5dfbeeb8fd63d84406ba3f27b5a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Robin Hood (Europe).a26 | `a53a0ede17e8516ff43ce02263ba724dd155b910b26bbd3ec6f1526e594a5c7a` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Robin Hood (USA).a26 | `067ae01085efdc55297cb8d92fd649ecc42a3e36caf971259846637b44b406d4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Robot Tank (USA).a26 | `c186409481e688401c8a7a9d5f0387ed448d18e297e287fd7c409752fa9a2a0d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Roc 'n Rope (USA).a26 | `d2b2f426e7d0f1657cf4b0b28aed038f215b4ff69ba81038e513cbdb9d0e7bd7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Rocky & Bullwinkle (USA) (Proto).a26 | `14545da2e1575e9f19a4821cb8b58d750267cd766e1e306fcc21e3ef8400a774` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Room of Doom (USA).a26 | `675d4c2aab0d756bc974fe1cd55c7895cf002c53ebf20bef931d01509e4a2dbd` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Rubik's Cube (USA).a26 | `cf0742afef66e5c2bd2ffbe34f19605bfe46a127933056b736464ec06ee75872` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Rubik's Cube 3-D (USA) (Proto).a26 | `d6fc2185ee9956f070d8105e79fc291bd9404a49f11cbfb56f65cd58cc59de36` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Rush Hour (USA) (Proto).a26 | `6826debc43082f186ef6ad7b9b4bcaf7bc04f42f3013a72b21fc5d07dcb8d2b7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| S.A.C. Alert (USA) (Proto).a26 | `981c9533c82cc940b5113087f094575bf0100d09f848137128c25a2a821174f8` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Saboteur (USA) (Proto) (1983-09-02).bin | `a1db38acf46222e8def7a636e8078798a0a8e712525db19d2ff9dbfb04b2f122` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Saboteur (USA) (Proto) (1983-12-20).a26 | `fac84d14993ad6bb2a3facbcdafc1cd2d35615918d5d924a2cd085cf229b4d71` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Save Mary! (USA) (Proto).a26 | `3779cf4c5b0bd05b4eb43eeb9c95d1db95bbc92c2f47a5808daad4c94779f936` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Save Our Ship (Europe).a26 | `836151a65055a926484baa5f1a15597bca0e4c70d2d4dc185fbeaec81e80a8af` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Save Our Ship (USA).a26 | `73dd01f26ffefece3b17519dbaa0a7aa0b6fce083e42b2703e059c3f39c1662b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Save the Whales (USA) (Proto).a26 | `4ab4167ed747d299bd3cf06b9b9a04280f0e11c9018a20fa729a83846926922b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| SCRMNN (USA) (Proto).a26 | `93b847d38637d4c8e31c1c51aeecbfcd951a6f48d2e636738b05b0ae9f9212f5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sea Battle (USA).a26 | `197a10be2aaf993351bbac002e415c0c0df58d72ab588cb6268ae99dbb3dfd7e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sea Hawk (USA).a26 | `88c3ccbb9168752065c7663ff0b693ace0b628d749c6d221a713432b8becf8e0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sea Hunt ~ Scuba Diver (USA).a26 | `9d429029c7e01e456116a952d3c5b9d2141a4a96ec5e8046e8fa4211b315a5e2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sea Monster (USA).a26 | `0af02f4cc3642e486937d00c2fdd152042a32d2d2f1c72d0c2ff9b2031d85116` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Seahawk (Europe).a26 | `0e07225a921242acd429f6d09cf981f1674087f21e301a99f037457878a2323a` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Seaquest (USA).a26 | `fbc29f4678f69ac27fe46da298c8c22f98cba2a3e5491e6b308fd9bf68d2ee43` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Seaquest - International Edition (Europe).a26 | `b3b10bf2fdfa6db4511832fb581fe24411bc16995a349d182b74e059da8036a8` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Secret Agent (USA) (Proto).a26 | `6ccf1adb3a7721f15673e40d190b19761f687e007fa333f7996c43fcd7bbeb3b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Secret Quest (USA).a26 | `13f260a5d1e8de5f7b02deb981163152a3a6c7892abf87e23ab0e80938868946` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| See Saw (Europe).a26 | `02ed3e55e723cb4a88492c31b3cd05f73cf03133fe66780a0ec0ed964f5f8b24` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Sentinel (USA).a26 | `b8c649ec20e99a2376e9ad59327fe185e38dc3a683799619fc79b906dc14475e` | NTSC | PASS | Readable Sentinel title. Optical controller gameplay outside this sweep. |
| Sesam Offne Dich! (Germany).a26 | `5e6ced11534f557c512792cacc95b52270dc97c8c27c4f7d07bba24ca2aaee02` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Shootin' Gallery (Europe) (Proto).bin | `b3fb8eb54144c7e9ec13fb848f385d659b8863a190090df443b7c611afab4702` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Shootin' Gallery (USA).a26 | `7a34cd5a8825351908e6cc7ffe214e803f8a1cc5474e5c418e7e78369886c00b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Shooting Arcade (USA) (Proto).a26 | `7ba010fded9d405c3592f7bd9c17b60ef6b736c1ad65eadcc4e7ccb86576cf14` | NTSC | PASS | Readable Shooting Arcade title and playfield. Optical controller gameplay outside this sweep. |
| Shuttle Orbiter (USA).a26 | `41ffbea5a850e108a950d60f7379dbea40c342b289a625d605a4f92037b3c8aa` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sinistar (USA) (Proto).a26 | `a496a45091e8badaf828d0045e53edb81a7593d64cbf07f40721357edc3937a0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sir Lancelot (Europe).a26 | `a0387e796553b0abf0e171f249ec36f0f17dded4a443a45ccecd20cea8e94fe4` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Sir Lancelot (USA).a26 | `60130cb241ad5edaf57db4f002076b9b264dade397b0b3aa2b71920a420b84cb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Six Pack (USA) (Proto).a26 | `ae42ad9c6316b711bde774a6010e24106722efce872afc08cd69a70e041ba1ac` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Skate Boardin' (USA) (Activision Anthology - Remix Edition).a26 | `3af1e331732a4e6ecaa97fe1e30e9320b8a1de7bff8f64dc1128bc1f46bd38eb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Skate Boardin' (USA).a26 | `de3748c917b71fb246ae3f4c424c47ed87a4ad2666ec82a020bc9b5963fddfb6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Skeet Shoot (USA).a26 | `8a9c7487818b115194d0f0fa02a351772d915b3d1ebc8339315cbdd00f623e6b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Ski Hunt (Europe).a26 | `02aa7f7c4fe1ecbe14b95d86d72074fbe3c3f71a45ed9163c2ae79184df73f1f` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Ski Run (Europe).a26 | `8936b985252b9303372893af8a1b26b917a277817460859a309d13b3d2170952` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Ski Run (USA).a26 | `29abf4a4c4a217a1b8bcce359802a75ab611777938b4809ea621ad81ef01325f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Skiing (USA).a26 | `e8a96a74c05493c5394a097deb7dc339a0cf37fe373d93e4c19f9e6884eff36c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Skindiver (Europe).a26 | `5f4d4bf23aa6b36b8c9c4d6cb078edd64f0ba8f636f4b9de79b1fb9428061d06` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Sky Alien ~ Assault (Europe).a26 | `c31000b9480484ab35935061710a8c91b35fba18ecf3a24b5334cca21459bb08` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Sky Diver (Europe).a26 | `24b1e67b4746afc668d1c1515114460bb70cf8b84d58f981b24e23c848d5563f` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Sky Diver ~ Dare Diver (USA).a26 | `56be53f13a144851357e17a221b544fcc61d4f12ffcbd96138dcda311e88657f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sky Jinks (USA).a26 | `e91792db1413928eb07e4b623d803c3abec5357e3edb9a7303c91963407ec3e2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sky Patrol (USA) (Proto).a26 | `d534a43208b74b50861328b54f126ea3a6b3b758ea4d1a14d72e3d0d101269d8` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sky Skipper (USA).a26 | `16ebfbfe633133cc10ba0fc608895fcd5de1246309aab5f3df93b4589ec6615d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Slot Machine ~ Slots (USA).a26 | `427133af515ebdee1cd302dba18e68051dcca54444172a40ac2b4221043dda25` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Slot Racers (Europe).a26 | `6908440721b4f7dc36b3ac5bebd7fc34b196ac6aac79bc4a07a3d34196cbf402` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Slot Racers ~ Maze (USA).a26 | `c18762339eb7b0748ea57b33914e900269fc80a9243890f14d06700fd74ab3fb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Smurf - Rescue in Gargamel's Castle (USA).a26 | `4b38b0e1be5f12f72cecc685eae27e5bd243420288cd8d7a3be9e9b50d8a4452` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Smurfs Save the Day (USA).a26 | `bbe0f1d952aab334de82db18cd84feb49a7fd9beb60a39c52658483564af78be` | NTSC | PASS_WITH_CONFIGURATION | Native tape-free mode entered with original joystick/console sequence; recognizable Smurf/mushroom activity. Authentic cassette mode not tested. |
| Snail Against Squirrel (Europe).a26 | `67964ceba94888866286b23fb9d5fea68b7a162808c6e5e3b024aa5d6d740b6a` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Sneak 'n Peek (USA).a26 | `aeb440951a9168881f291a170ff01bb06816c7b34c0e90f1654b09bdbc45d01a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Snoopy and the Red Baron (USA).a26 | `8e85c8968dc0a3692f5df6e8dfb59c0890e1f7ba2cdf7a3485f0c9a32bc27c38` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Snow White and the Seven Dwarfs (USA) (Proto).a26 | `240c1d43d729b987b922d84008ae4c7b4a9210e7dfbc05d247f4c375a1a9a54d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Solar Fox (USA).a26 | `d6f4a93f089256810123581f3d7b9039c641d14a2f9ecd7efd5d86f5517c1b6d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Solar Storm (USA).a26 | `7fb7de6d8d2f723d1dabd90b1538e3df85ab6612899bd548c654d7bc6ca82c8d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Solaris (USA).a26 | `0afa36e5f4d8d77e38716673c96cda3ad11d421283f5a5ae77ec7a01e7718a4e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sonar (Unknown) (Proto).a26 | `25ec466af34cfdd19b5494325be682b853321f2a44b86dff9e519cae01fb79bb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sorcerer (USA).a26 | `303a0929ffcf8cebed7bbbd928bffbbc0c7744f7e8e178f8387d1de491e7e984` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sorcerer's Apprentice (USA).a26 | `c66996f41f8f8d8a276db6c52dee161f6787b4a99d1cf125f2260869a60b1aab` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sound (USA, Europe) (Demo) (Atari Anthology).a26 | `613d45a8c5d03236677dd840b89e4e47a36f8720324ab7995b8cc293e4497da1` | NTSC | PASS | Audio-only demo: 188,643 PCM samples, 156,898 nonzero, with changing peaks and silence in neutral 360-call run; no VSYNC expected. Difficulty gate also retested. |
| Space Attack (USA).a26 | `a56696902a19932eca54ebcb8f82cdfc5fdb47e0185a25ad332e914be7b7f3b3` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Space Cavern (USA).a26 | `667c7b2b55faac69c2ac9d52e62181d0146d38db0151883bcd316e2179c760f9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Space Invaders (Europe) (Alt).a26 | `9396590c06d50b573c2bff9153bb26888a092ec5d9271a84a9895737bf2ff29c` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Space Invaders (Europe).a26 | `dd70f7d6b8570347778eb4970ce3aa8f5a9efa5eedd29d9b7e4491a7a8885095` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Space Invaders (USA).a26 | `7224b17462b992d67f4e06a3c85f269c9822b06df6015bf038b55f384ced0301` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Space Jockey (USA).a26 | `bda9652131a4332b12bebb540d462ecf53523ed013d3a63b7c677383f588cbab` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Space Shuttle - A Journey into Space (USA).a26 | `6b83cc89b5324d7b8e36d151029375a383b7b17ceb0a31713745b5804c69caff` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Space Tunnel & Weltraum-Tunnel (Europe).a26 | `120f627e9ee0e80703c15c1315226a644bdfd833909fea5f0cf05946cc387c97` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Space Tunnel (USA).a26 | `f58ab5b8a56c4dc475744b37fd8403e1e4e1c26ff710b83b4d10fb58a1f19b0d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Space War (Europe).bin | `0458ccecd6092f12f012965cafd6cc4ad4d8df18c0774915384b33a41dacab5a` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Space War ~ Space Combat (USA).a26 | `bb7f70cba7386752e19a52ea96c639b5215df89b52fdaae34078cff148306708` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Spacechase (USA).a26 | `d0def2adbf84157dfa7225d61cdff440b16ca7756574cbfb62db914f5b83f5fd` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| SpaceMaster X-7 (USA).a26 | `9bd0a5348de5a5be3a51ff35c104ffad699333c5608b1f28375c71845cc9a8d4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Spider Fighter (USA).a26 | `423277fa64aad16916e6992ed82d8cd72dabdda080b625cb169abbcceb14f203` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Spider Maze (USA).a26 | `0a60f456cbf3dec6f223c2103e337b950e29c68104b54e2625e425fb8e5b35fe` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Spider-Man (Europe).a26 | `a29e55736db16b073f1c6a895f9a2eb0d9a5b102684c558cdca6524be1f3baf1` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Spider-Man (USA).a26 | `624b40ecb1e07794cf0a9cb33a6c217ca9f86b78ba9e9efb09f6ca3de63dac89` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Spiders (USA) (Proto).a26 | `78eb572afe80d4f57c210a25fbf0561982121005f1813b6f22a6079198ca8010` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Spike's Peak (Europe).a26 | `76ed4868036566ec072f84ad298cf18927e51c04e1e350c65e3a782594e8022d` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Spike's Peak (USA).a26 | `1bdc3a059674963f94dc5d999bcc1e0f97843dc7a21484111b27ad972016c252` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Spinning Fireball (USA) (Proto).a26 | `8eace8c08f0ab73a6483d2692005178e434c7eebab813d6a640f36e83eaa3b9c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Spitfire Attack (USA).a26 | `d96358674b875842cd226c67e1cd7ec62e0b51e51baa2b3336c9f86247673659` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Springer (USA).a26 | `8058f632e7fd57c40e607732cd037298c13764849c5d5dd4ae23d8d35cccc9f9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Springteufel, Die (Germany).a26 | `7519c929f270e873d0394055a6e50b67fa4af7684d8b7366d7552c309f766b85` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Sprint Master (USA).a26 | `db62b8f0e50e39919c9634644adb5cf25304cbb32e0827de2a3fbac982660823` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Spy Hunter (USA).a26 | `fc88f1e129f3d1f7d610ae874777b4b4230f3490000047aa40050758a44fb426` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Squeeze Box (USA).a26 | `ef139ae2d81098f03e2145f5ffefd7e055264fb7f5be3c209b2d5d0107542cd9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Squirrel ~ O Esquilo (USA).a26 | `cb6a19822a57adfcaac44660a0aa9ea4859fb0c674fcb609ef738b004cdaddc8` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Squoosh (USA) (Proto).a26 | `04b0e8d78e49f0d1ce02837bd73639a1436d1588a74f6b865332c553f7937421` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sssnake (USA).a26 | `0e4df01aae4853889d93427567e9e072af6871c0d9981f380a7b2e39fcab7574` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Stampede (USA).a26 | `1cd2b3e7477ae563048e1f55261f80a05aa7d7a9610097f33ee951192531a18c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Fox (USA).a26 | `49cdab93b05be9b32711f28b8f0849fa7d7fd914932bef1757e6ee0b5e5740ac` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Raiders (USA).a26 | `09d2dc1512889713da8e9cacdfcfe9d3eab122eb538fe7c0bbb8e97968533e6a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Ship ~ Outer Space (USA).a26 | `b3e83b4217054fc4047467858606e14f733798be8232255167b5d8e504c3c11e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Strike (USA).a26 | `927c51187ea1bad9e7a9608ee71a6277c38771baf8c0746bc91819c930310440` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Trek - Strategic Operations Simulator (USA).a26 | `bb0b13bc047b91640f371d995fcb278f104061a81a66f6eaa709e5ec51fb2745` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Voyager (USA).a26 | `c24e5be9fd94163530925e01228d7a03cfa26c3170b7c83bcaafc5046d7b68a6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Voyager (World).a26 | `3383c784c23d455d8cb9236b98b533d4bbf6ae233917385c69981f542c2622b2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Wars - Jedi Arena (USA).a26 | `7c7bbf95720bdc77b4ec5467086caab4aa3264b40d28502b0e990858b44c3b77` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Wars - Return of the Jedi - Death Star Battle (Europe).a26 | `4f949e383c282aa8fe064fbbc864f5ad793ad7f47641b6b493dc820108c574a6` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Star Wars - Return of the Jedi - Death Star Battle (USA).a26 | `9de7fa3a2ae163903670e0e1069ea28092255fad6795a46f51893dbe9b3d4961` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Wars - Return of the Jedi - Ewok Adventure (USA) (Proto).a26 | `2900d7e144837c93753e588693615bdbe284e0248f6de250b23b886e564f7bdc` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Wars - The Arcade Game (USA).a26 | `723756025960c713bd0bc42bd6320c2c5959a2578a4d2194f8343b8d73b8aa67` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Star Wars - The Empire Strikes Back (Europe).a26 | `596d73fd1f204176d57e900d6a4270eaad2ee8ed3b706a37cae2fc86267c7b83` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Star Wars - The Empire Strikes Back (USA).a26 | `250f37b16769764a51157e2a4d5ef534e9bc28447610ea13d12390192c5f91a4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Stargate (Europe).a26 | `bb044366be7f2cc108d9de358fbe6086740ee629575a4b7f4f3b365ee42a837a` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Stargate (USA).a26 | `d42116de7e4133b718304d0c16acf1f915a8f204730f01e88b4eb4b9645d60cb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Stargunner (USA).a26 | `3ad501a39280de82bd604c6d8ae915fe93c1e6ebfd97685ab097c5dbef9822c3` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| StarMaster (USA).a26 | `df86952c1b3e6bc13edf38256d51fc596ee8af34fa770741275eeabc33a95d5e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Starmaster - International Edition (Europe).a26 | `4a4a39ec6bcfad25650e436875bb2d1e3f2b3e1e1050c15bf857f7fcf12b9bf1` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Steeplechase (Europe).a26 | `16331e338ee6a15e2aeef73cd9e5e0f532c38cc23a2f6c11b2220c38c31b76f2` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Steeplechase (USA).a26 | `94a0092ad511f2a443e99c09310e258b2a0bc06269da3e8d99b773bbaf4df413` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Stellar Track (USA).a26 | `7dfe92738c0aa56d9d422591ace93247ccb728d7b1539393b1ef56b39d8bb78e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Stone Age (USA).a26 | `4b8d698225d493b6af0f752638f0bc7d85b788ae75d140192f36c31a0210e17a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Strahlen der Teufelsvogel (Germany).a26 | `6730a9fd6a480ff2ebeca4a1630aa0192a57222d6c8f6b266c2d4724416e9ee7` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Strategy X (USA).a26 | `7b1b63f0c9224991f84894635c48de14386129ea4b63b679a4bceeda90594768` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Strawberry Shortcake - Musical Match-Ups (USA).a26 | `ba6cc0a0d341531b4543ab5db808cf5f9983b43e448871de87aabe7b8c4b916d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Street Racer - Speedway II (Europe).bin | `62b34da850557a887ea48b6610ac21ba7e83efe6b690b28700b850abdc048a7c` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Street Racer ~ Speedway II (USA).a26 | `e0f132c146221a403af1b992c1278a3b77e67d1996266b4386361b5c18b050a5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Stronghold (USA).a26 | `044bb33d67893395d7799e10cde760bed60c74b3ed10d66126de27a9b04201f7` | NTSC | PASS | Aircraft/enemy formation and score visible after extended input run. |
| Stunt Cycle (USA) (Proto).a26 | `2e4542300d84e1ad1ab3c571f99c36d0fbea4a0aa2c3035ccbee7eb5fa16f87b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Stunt Man (USA).a26 | `77e7776b9a85c034625edb9ca44752d948b4f7d6770c0109ddb4e200501ae1f9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sub-Scan (USA).a26 | `38ec2eb0b4a08116875c70749ff1fe0c3015d12e4bbc4a4bea6403c636514a37` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Submarine Commander (USA).a26 | `9b75916122f23bccf83bc7d824f4d04ed2caa3dce85da18114c71768dc2f8e08` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Subterranea (USA).a26 | `5021fec18443817f379de13e42484de61f08a0077a452b5250df7671043279ba` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Suicide Mission (USA).a26 | `a8ca8b34bb362e74b004d37cccabfa5f7222f89e267ef3923b06886a90c225df` | NTSC | PASS | Suicide Mission title and vector-like asteroid/score display; decoded Supercharger mode. |
| Summer Games (Europe).a26 | `cb5827e9ef2a55d1b980ab080c5c53b5c2949cbc4dd5e52006f805bedf4af709` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Summer Games (USA).a26 | `f74161f6aacd10afbb18dbc9d42eae253d96f867810ec724116d55a6b2fa2872` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Super Baseball (USA).a26 | `c817edb45bde15a553a3fc42495142b99ea2d0b041105f8a55382f8a6b52315b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Super Baseball (USA, Europe) (Atari Anthology).a26 | `8adddb6d3ca6dd691b1974674e6cb51b6f8e6e6b3c92d983a3f1e5ccc5e8e8c4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Super Breakout (Europe).a26 | `1adaf254a61c3a616e3f6b04c8b0cb0d93ad0ddf5957deb2129a8d1e1702bbb5` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Super Breakout (USA) (Alt).a26 | `06495eba11710bc3ed1d8509a7e21cf01f9bc00be5cffff4d9f100e108f8602a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Super Breakout (USA).a26 | `1a52cdf8d3426b5872ffb9616dfa5d9e6e35aeb6db32c8a58da972980fe69f71` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Super Challenge Baseball (USA).a26 | `eb856da77d0449d6f26ab3bde1f96f5f6a4b8b569d32b99d3b9080ab00de2c42` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Super Challenge Football (USA).a26 | `c3843a2b397935673e2b6768794b580b9153443ca439c731d77cb66a45472c36` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Super Cobra (USA).a26 | `66eb4dbe78a6792bbdea5ae928e2ea1869577da355d62bae501c7ebdf435a539` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Super Football (USA).a26 | `8ac21e321badef8f9b7f295577d7de5175f318d4c59837ab45d14ec262454a67` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Super-Ferrari (Germany).a26 | `0d4078117af08a235d7332daa299365f5e41d403efcd0fa57fb31131ed2ab871` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Superman (USA).a26 | `e4a7b640f5d4684d39fd811abcfb28160603e93a5bac66d52f58bc7bb943d9b0` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Surf's Up (USA) (Proto).a26 | `0dfcccfb4ff84f1fac97585f8f0185a1de6d4e0c7c0bd4a6840fcf767cd7413a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Surfer's Paradise - But Danger Below! (Europe).a26 | `30485bf102b44cef52436e8e83375a181f183c1abbdc10bbe6f15b2dcfee4c32` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Surround (Europe).bin | `c6864f5c9f43f0590226b4f2943d00fb8a90a2c6f799963de75016d5c07affc3` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Surround ~ Chase (USA).a26 | `4f157433275f3ffe451617f2dbae1141bf601b018162c80217efb543268af6c5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Survival Island (USA).a26 | `22d0110e07abe308cad727731ac29c93086a2a821b2ae14b3782744f3dbd27d2` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Survival Run (USA) (Proto).a26 | `421d843e7c9e07d82907d5928112c79613e01b5abc4bc2d9ba6c50404cb0d3e3` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Survival Run (USA).a26 | `35295bd13eb87c1a7594e51f7539c2ac6e9b7487d672b0848a88ad500cf0f58c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Sweat! The Decathlon Game (USA).a26 | `6f2f85c03ca65bbdc2bafcd63d7ade32e37d5a42f4728a1bca68367660f3fb0b` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Sword of Saros (USA).a26 | `8f40a6872ec432e9cf176d27d237828743a9f1c9725a95fd01a35364765a57b5` | NTSC | PASS | Recognizable title, menu or initial game screen. Decoded Supercharger startup. |
| Swordfight (USA).a26 | `cc1345893413b54c1cd654deb904dd56dc82d0b81ffe40ffa53ebd17f1a38089` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| SwordQuest - EarthWorld (USA).a26 | `5c39844ffcdbe0cb1765277d3479a0ec4f5d86a995d9c73101d53c151e822481` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| SwordQuest - EarthWorld (USA, Europe) (Atari Anthology).a26 | `fc4caa44b2e8d8c983e5c359c1aa27098a51e4cb469fc255d30a7f6549b58c54` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| SwordQuest - FireWorld (USA).a26 | `969b811403d49d04858cd74472e0dd54751803d1c5a707696ac1420f2845ff26` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| SwordQuest - WaterWorld (USA).a26 | `cf051fc6e291f674d6ba2c5ab63d80e7c069057d7650a5364301678b6d02b35f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tac-Scan (USA).a26 | `3af8ede3480dccc89f516cedb3687e7a5648cead3d8fa6c14d0ff87e49496467` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tanks but No Tanks (USA).a26 | `bc2457432e87382f389a19ec7f90145a043345b0af111d8eaacece21e7a530e9` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tanzende Teller (Germany).a26 | `10b1890bd0d32ef5c89a94116dd100d47aaf3b3057471b13fe93a3f0323b1972` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Tapeworm (USA).a26 | `3f7d629e24d593e539391fa1b0a52104b28b226bf5ce28e3972949087d08bc95` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tapper (USA).a26 | `624d94bad127cbe0cd446bd3fc7ee23b8d5b852cb02f999178728fae19c9d8e1` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tax Avoiders (USA).a26 | `0475164583ee7ad37b5cbceb201e47071110a612c40aae9320595db3c6b6e12d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Taz (USA).a26 | `29eb85e410c9f1d6732bdc0a8aae8d049ae692d5b79e905e59f925cdada76cb8` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Telepathy (USA) (Proto).a26 | `afcca1af5b8ca7d88da9f6e35cc866661ee01016d428b22026efc86f887eb0ec` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tempest (USA) (Proto) (Atari Anthology).a26 | `a6e77c1df83f20be9e5bf866f7accc33f4260e434894493d087aa9ca2ce0d7d2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tempest (USA) (Proto).a26 | `0fb6ede5c6a8c3cdbe24d308926b25eac4982083cf68262ae6de21aaaf019088` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tennis (USA).a26 | `b829e42751fcbc93ad7be8c6bd41e00083aad74d1f9f869f40898d21fb34133b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tennis - International Edition (Europe).a26 | `ced48ec57d97a0c2eaf9bce20b550506af6383cb6736624face3c1120467261c` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Texas Chainsaw Massacre, The (USA) (Beta).a26 | `e6d360eea84e86b9dba6ad42a485b26122b4bfa35498f3494ba1084748410a4a` | NTSC | PASS | Alternate prototype rainbow-block playfield matches documented different prototype design. |
| Texas Chainsaw Massacre, The (USA).a26 | `fbac0f9bcfbe050225836d938be2dc085b27492ef2968193af154963bdc3a9fc` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Threshold (USA).a26 | `257d85a126d54ce3ca5a1a8ed82db3108bf566696a143efda91a217bbc3437cd` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Thunderground (USA).a26 | `37b3c28ddba8e17c091376cbeb2582f9985392763c69c258066c52e558cfb8a7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Thwocker (USA) (Proto).a26 | `1eeac0099d432c02f4820ae0a620c4148f30c2c02f570885097d5396219b1f17` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Time Pilot (USA).a26 | `8ea97e335a2fb122faa591a86e695de1eddb88e9370d3ead6e82d308f6e81c7d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Time Warp (Europe).a26 | `7149ab7a468da6cebd14da8c4b62a841dadfb0875af78d830ff7a4e101631c3e` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Time Warp (USA).a26 | `7680a08c5ab6ceecf0521c7902cb4c69d0c12304c31e576d1196e9d31a132dcc` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Title Match Pro Wrestling (Europe).a26 | `b95123210da5fb34df33110919882594e3624813b8c287491918ea6f7cfc1ba7` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Title Match Pro Wrestling (USA) (Activision Anthology - Remix Edition).a26 | `a3a5ae5edddbbde3ff11be70062ae3cee09dec568907a0d2596a3028ce2723f4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Title Match Pro Wrestling (USA).a26 | `e08c4704e88befbb97bff1d02a9dfdd78782ad1385cc61b51f5afd78e70514e6` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tomarc the Barbarian (USA).a26 | `ae6f4dad43ae598a5c2acd5e2dfb083a197f8b911014f36ab6d952f8e33a2506` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tomcat - The F-14 Fighter Simulator (Europe) (Activision Anthology - Remix Edition) (PAL).a26 | `1a741e976e645f44982eaf6c8634d4180d6d27e08ffe93986c31a6babac68532` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Tooth Protectors (USA).a26 | `793d6ccb5381e8622933437efb6b933c87bb813b00e161fc4dd7dd288753a049` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Top Gun (Germany).a26 | `6e3c8c5c35410ea86f8149395c2edefdf11b2e8014faaed910c92b1a563cabb4` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Towering Inferno (USA).a26 | `3fdd7a686e7536388eef2b55cd85d170baa7cbf4a1f49808d95cbb572de86faa` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Track and Field (USA).a26 | `5f7602b28f37ac2cd0070d4bafe5553f9254fdfaaa9bb146288ab8674a823ce5` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Treasure Below (Europe).a26 | `65823252951bda6460e50f301db8a667497aed768bba5411e3f133ebcf3dfbe5` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Treasure Island (Europe).a26 | `64f12f4065e8633c61a46b4d388fd459ea8cbfff77bce70ee424fc73f5eb5c40` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Trick Shot (Europe).a26 | `0c0a8a09941f3937933bdaca7e7b52b19662d447460aad30b588813137f345eb` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Trick Shot (USA).a26 | `7476b18de6d2e8f811419bcd53f6e39f1d634742831d37390bea72247a9607e8` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| TRON - Deadly Discs (USA).a26 | `ec88c49e99749628990f07e03452032f8e0b405a26ca6ab3edcb4d4e12d6f1fb` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tunnel de L'Espace, Le (Europe).a26 | `5f0ede744edcbc6b9e1410a7c85cdc8fdc5d2bf1f2824670e52835c7e9bf15ff` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Tunnel Runner (USA).a26 | `9c6c22528937f96e754bb85d5c5ab6f8a35eb103acabb3c6351f34b887f71033` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Turbo (USA) (Proto).a26 | `0f079c8d1b922e7c7db9a4f156dbbc2ba702591d70e2805f8d5f593c1776901e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Turmoil (USA).a26 | `a45bc90a4213d1cd1ab4ffb6e253e7b6eaa739d99f5adbfc88ee580096e8171f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Tutankham (USA).a26 | `403397fe85838ebc94bf063e63756b7656b9c962b9c6392b991d37ef4ad4a3d4` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Universal Chaos (Europe).a26 | `987f4167138f8c8f101237fe07d65d952abdd279758d4def2710ec1096f460ba` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Universal Chaos (USA).a26 | `d44bf756d4aba79c9238270f42a81ec6233440375c5c399332c455a8963f377d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Up 'n Down (USA).a26 | `74890a43e59134ea88e0a3aa6cae91615299cc41d74a464e0e31070d5d36062c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Vanguard (USA).a26 | `88f258677b039905c0f37c4a72285c3fad31063479e4af8552c6912f958b89f7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Vault Assault (USA) (Unl).a26 | `fb8d25f5559654eed3f39aaf56215460aa13631b08cea35ca4c39289772e9246` | NTSC | PASS | Central vault and attacking craft visible. |
| Venetian Blinds Demo (USA) (Demo).a26 | `8032b300f5382c4dd182637834d6879941733c124e701aac431c723dcda3d933` | NTSC | PASS | Venetian blinds demo pattern visible (diagnostic equivalent). |
| Venture (Europe).a26 | `1b8df87556ff05573c24149700802ec9e009a7f4506e815b8f0e0dc4532bdf58` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Venture (USA).a26 | `5cdd323b8f817cc5d953910db97c20d9b7203316a8996663fdc953f2e29ee80e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Video Checkers ~ Checkers (USA).a26 | `f69513587548df47060f670c2be8f268942cd673e7de87f2a66c09460276a80b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Video Chess (USA).a26 | `d44f2a115393b0a6cbcd5398d62369e652f3670a9ee585883d183e740edad0f7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Video Jogger (USA).a26 | `743f37dd43f9fa8a64c17d3444ea4042c849583c78cfeead571e61750527d99c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Video Life (USA).a26 | `68d1af65ac22b88b13d58110e3b9d5b7440eaa8ab7c2554806b037145b14a467` | NTSC | PASS | Cellular pattern editor/evolution display and counters visible. |
| Video Olympics ~ Pong Sports (USA).a26 | `41623e3c26148f96cbe77d56512845d224a63c8fe5bf90e38527155e39ec96d3` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Video Pinball (Europe).a26 | `ddd755f728271d602860734f144b697f6d8f751f125e9561bf9ac1295639c9b7` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Video Pinball ~ Arcade Pinball (USA).a26 | `6385d230348f137232ff1ec9722261a9b4d91af89ae68c68036d3f4d0bfee19c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Video Reflex (USA).a26 | `15fbde3f12e71178993cb667a3d7d01b049ea8f2bac3af301c8ce53daae2b06f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Vogel Flieh (Europe).a26 | `277d6971b455ec1795d27743e4bfdef35ef649857d7b06b361561722a1f0940f` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Wabbit (USA).a26 | `fe957ebfdfcfcb2aed19d48cd4c96eda1805f4f757a5dac820ad1fb9bb120592` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Walker ~ Schussel, der Polizistenschreck (Europe).a26 | `b06c2340d441567936040e90a186a02d446bffde9551a8e1f6b398af749d0745` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Wall Ball (USA).a26 | `7f1d10c0d08a82e643cbf6a2f3842076abd89515db0be16f58b7724d65e9253f` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Wall Break (Europe).a26 | `85d3bb27f5fdd81a2441b60a1e03b17838b4045c3f5e121c99ec3dbc3ba55fa5` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Wall-Defender (USA).a26 | `f47093257607c120b41e1d0f0f7fde1810c763a35285a10fff833607626861be` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Warlords (USA).a26 | `9baaaa1fda31bfb5a307ed8b8e14ed7972f6f2a01e188edccae65fbf80c0433a` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Warplock (USA).a26 | `f8f8c30361078ac233a7ae1a67b29ff085dc2d13a7e5ffa1855eeed31e81bca8` | NTSC | PASS_WITH_CONFIGURATION | Left paddles, reset and fire; enemy craft and projectile at call 240. |
| Wing War (Europe).a26 | `90e3514c4a362ba018aca2a5a1a4cda75442bdf8dc3141cfdbee964074c53dce` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Wings (USA) (Proto).a26 | `e0305165b7ead1531e1ac1ff46dd1452794015a46eb043f7d8840b7c9290736c` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Winter Games (Australia).a26 | `55a7d2aa33a04953d9738f3275014b040bdfff2aa17432073b6e64dbb5994f88` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Winter Games (USA).a26 | `d50542dce15b2a14180fe1db9d03cf546e6cd2c2065fb4a2c477e41d24e6cd71` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Wizard (USA) (Proto).a26 | `5abc6364f0a2fea70f2a8bbf1c83dd3f624aabebeb403c21b4d1c1356aaaf170` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Wizard of War (Europe).a26 | `4d5bd188607efc33dd6377514bcefbbeb19757dfe76ecdcc47c526216d82361c` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Wizard of Wor (USA).a26 | `d69ee89e65c34cd3152d98d778de913dd7f59e7309f2bcbd3ebead585065e747` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Word Zapper (USA).a26 | `214d9eb42bcd0a7430c8f41f5c1db26fb23015e09c70650e7c461854e63d30d3` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Words-Attack (Europe) (Proto).a26 | `431b0914009deae555dca15a2fd8126cbf6467cc471ab2da1faf0a3e5849acac` | PAL | PASS | Recognizable title, menu or initial game screen. |
| World Championship Baseball (Europe).a26 | `3f69ffbb400fd703458b50c74086372d52de7242d2052a846deff2faa539b81c` | PAL | PASS | Recognizable title, menu or initial game screen. |
| World End (Europe).a26 | `c7e54ca2661e9fee66849eb1dcc764a712d31107d6ed699a141927fe3d553f66` | PAL | PASS | Initial mothership strip, ground cannon and reserve markers visible; not a claim of enemy-wave accuracy. |
| World End (USA).a26 | `e7f51ba8e0752f0a560413aee7baf1d80ff19190b522a84296b770d130f21db7` | NTSC | PASS | Initial mothership strip, ground cannon and reserve markers visible; not a claim of enemy-wave accuracy. |
| Worm War I (USA).a26 | `ad2300540e4913903953994c6ed59ce157f0b3c0b71d0d961ccc72568c92b66d` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Wustenschlacht (Germany).a26 | `d539a63368c57ab46cd55dbf646b2184f354ef8ccd2e387cbefbdb0144e54f3b` | PAL | PASS | Recognizable title, menu or initial game screen. |
| X-Man (USA).a26 | `7ebbbe67f5a26056cc5c19578a82038fbfdb504640a169201be5d9a66a7ce15b` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Xenophobe (USA).a26 | `2b647bb4526110aafe23fcc757135948a86fd77786dcb319f7259bba5441c07e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Xevious (USA) (Proto) (1983-08-02).a26 | `ce168f18f82f6d4b1120ed9f672f5c86a68467bf531bf41199f7673301b9ca3e` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Xevious (USA) (Proto) (1984-01-18).a26 | `59de98677eb994ee6c615352538749caf959fc2d1f522d71715a3528673042bd` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Yars' Revenge (Europe).a26 | `7ed651ac949648a86d78bea2fb774defd47153df6d4f2eb8ac222e0a44d04b23` | PAL | PASS | Recognizable title, menu or initial game screen. |
| Yars' Revenge (USA).a26 | `ff777c8d4ea06569156fcb2f5ba0e00eebaf2c2c509e5829109e5aefed199c66` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Z-Tack (USA).a26 | `a4d72e40716c4dc6242b1b14955bfa5d821f778fd0a9a06623f37fdf38abb2e2` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Zaxxon (USA).a26 | `e1c323ce00cccdd4bc737fd44abcef35b24fee04fd90bf9c9374e18b3b2ae6bf` | NTSC | PASS | Behind-ship scene and approaching fortress visible after extended run. |
| Zoo Fun (USA).a26 | `c7bbd36e1ec6c162bc5c2865722c202b4819a6a77f58eba413a7a2c88ad821b7` | NTSC | PASS | Recognizable title, menu or initial game screen. |
| Zoo Keeper Sounds (USA) (Proto).a26 | `979b91068ca88622793e419e8092395e020db5db8cb42ca433682479cdf95f0e` | NTSC | PASS | Vertical diagnostic bars change with input; 214,071 nonzero PCM samples over 736 calls; no audio fidelity claim. |

## Excluded bad dumps (separate record)

Both are retained above for collection accounting. The exclusion applies only to these exact images, not future valid dumps. The 8195-byte Pink Panther image was rejected; FM Sound Tool loaded but did not produce VSYNC and carries the archive bad-dump label. No trimming or patching was performed. No other exclusions were added.

| ROM filename | Bytes | SHA-256 | Status |
|---|---:|---|---|
| FM Sound Tool (Unknown) (Proto) [b].a26 | 4096 | `747dc8c5de678e47e85404c3f0ba8a8d0823eacbe4293c51342073dbff9a8169` | EXCLUDED_BAD_DUMP |
| Pursuit of the Pink Panther (USA) (Proto) [b].a26 | 8195 | `9dba13511622ed22e2e5a481165063c4af8006af9df5089359145c2de7e01485` | EXCLUDED_BAD_DUMP |
