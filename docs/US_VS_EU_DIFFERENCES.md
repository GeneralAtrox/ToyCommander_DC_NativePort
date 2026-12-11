# Toy Commander on Dreamcast: Europe, USA and the September 1999 prototype

**Europe V1.021 is the native port's target.** USA V1.022 has the same music, movies, menu archive and 59 of 64 scene archives. Its executable is closely related, but some code and data moved, English uses a different filename, and two missions change which units can be selected for lock-on. Changing the disc path alone is insufficient.

**The September 9 prototype is a US-region V1.016 build.** It has both English files, older system libraries and a different shared mesh list. All 65 GHQ files differ from retail. Most of those changes are much smaller than the file hashes suggest.

These findings cover the three images identified below. They come from static comparisons of disc contents and SH-4 code. Gameplay, video output on hardware and cross-disc VMU round trips were not tested.

## Disc identity and layout

| Field | Europe (EU) | USA (US) | Prototype |
| --- | --- | --- | --- |
| Product number | `MK-5102050` | `MK-57020` | `MK-57020` |
| Version | V1.021 | V1.022 | V1.016 |
| IP.BIN date | 1999-09-28 | 1999-09-30 | 1999-09-08 |
| ISO creation date | 1999-09-28 | 1999-09-30 | 1999-09-09 |
| Area | `E` (Europe) | `U` (USA/Canada) | `U` (USA/Canada) |
| Product/version CRC | `818A` | `F8A6` | `ED71` |
| Peripherals | `0799A10` | `0799A10` | `0799A10` |
| VGA flag | Set | Set | Set |
| Boot filename | `1GUTH.BIN` | `1GUTH.BIN` | `1GUTH.BIN` |
| Image format | CUE + BIN | CUE + BIN | GDI + BIN/RAW |

The [Dreamcast boot header](https://mc.pp.se/dc/ip0000.bin.html) records a build date. Retail availability may have started later. The prototype's interpreter timestamp agrees with the September 8 header. The September 9 label agrees with ISO mastering. Product number alone cannot distinguish it from US retail.

Each image has **15 tracks**. Track 01 holds the single-density ISO and 02 is audio. Track 03 starts the high-density area at LBA 45,000 and contains the boot block and game directory. Tracks 04–14 are audio. All regular game files occupy track 15, starting at LBA 377,422 on retail and 377,405 on the prototype. Both retail CUE sheets have the same layout. The prototype's track 03 is 17 sectors shorter.

### CD audio

**EU and US match on all 12 complete audio files**, including the two-second pregaps. The prototype GDI places audio boundaries differently. A direct hash comparison against the retail BINs gives 12 mismatches.

For each prototype RAW file, start 350,012 bytes (87,503 stereo frames) into the corresponding retail BIN. Trim or extend the retail tail with silence to the RAW length. This aligns the recordings, including the different treatment of the gaps. Tracks 02, 07 and 08 then match exactly. The other nine have a combined **596 differing stereo frames** (675 individual 16-bit samples). This is consistent with the same music. The comparison cannot establish the cause of the sparse sample differences.

| Track | Retail sectors | Prototype sectors | Different stereo frames after alignment |
| ---: | ---: | ---: | ---: |
| 02 | 646 | 496 | 0 |
| 04 | 17,812 | 17,812 | 312 |
| 05 | 14,379 | 14,379 | 5 |
| 06 | 21,508 | 21,508 | 54 |
| 07 | 16,418 | 16,418 | 0 |
| 08 | 10,782 | 10,782 | 0 |
| 09 | 20,293 | 20,293 | 71 |
| 10 | 20,260 | 20,260 | 34 |
| 11 | 17,962 | 17,962 | 52 |
| 12 | 15,376 | 15,376 | 26 |
| 13 | 17,511 | 17,511 | 39 |
| 14 | 3,146 | 3,071 | 3 |

Sector counts include everything stored in each file. One sector is 2,352 bytes or 1/75 second. Retail audio starts at CUE index 01, sector 150 of each audio BIN. Track 15 starts its data at sector 225 of its retail BIN. The GDI lists track starts directly. [Raw track hashes](#checksums) use the files as supplied, before alignment.

## ISO 9660 files

A match requires the same volume, path, size and SHA-256. A modified file retains its path. Each side of a rename counts separately.

| Comparison | Files on left / right | Identical | Modified | Left only | Right only |
| --- | ---: | ---: | ---: | ---: | ---: |
| EU vs US, game | 81 / 81 | 71 | 9 | 1 | 1 |
| EU vs prototype, game | 81 / 82 | 10 | 71 | 0 | 1 |
| US vs prototype, game | 81 / 82 | 10 | 71 | 0 | 1 |
| EU vs US, track 01 | 24 / 24 | 24 | 0 | 0 | 0 |
| Either retail vs prototype, track 01 | 24 / 24 | 17 | 7 | 0 | 0 |
| **EU vs US, both volumes** | **105 / 105** | **95** | **9** | **1** | **1** |
| **Either retail vs prototype, both volumes** | **105 / 106** | **27** | **78** | **0** | **1** |

| Game files | EU vs US | Prototype vs retail |
| --- | --- | --- |
| `SCENE/*.GHQ` | 59 identical, 5 modified | All 64 modified |
| `MENU.GHQ` | Identical | Modified |
| Bumper, intro and final AVIs | Both 50 Hz and 60 Hz sets identical | All 6 identical |
| `0GDTEX.PVR`, `NCLOGO.PVR`, `TRUEMOTION.PVR`, `GUTH.LST` | All 4 identical | All 4 identical |
| `AUDIO64.DRV` | Identical, 20,740 bytes | 20,712 bytes |
| `GUTH_*.TXT` | 3 modified, 1 exclusive filename per disc | 4 modified, 1 additional file |
| `1GUTH.BIN` | Modified | Modified |

On track 01, the prototype changes five artwork BMPs, the Toy Commander logo BMP and the multiplayer screenshot. All seven retain their retail sizes. The five icons and three text files match across all three discs.

### Localization

The English filename changes from `GUTH_ENG.TXT` to `GUTH_AM.TXT` in the retail language table at `0x8C0A5B18`. The prototype has **both** files and references both names in its table at `0x8C0A61D8`. This does not establish which options the menu exposes.

The table counts differing values for shared numeric IDs using the [text loader's record boundaries](../decomp/readable/src/8c032610.c). This preserves multiline entries, capitalization and spacing.

| Text file | IDs in EU / US / prototype | Changed EU vs US | Changed EU vs prototype | Changed US vs prototype |
| --- | ---: | ---: | ---: | ---: |
| English, ENG / AM | 462 / 462 / 462 each | 173 (ENG vs AM) | 292 (ENG) | 89 (AM) |
| German, DEU | 462 / 462 / 461 | 54 | 85 | 125 |
| Spanish, ESP | 461 / 462 / 461 | 52 | 170 | 208 |
| French, FR | 461 / 461 / 461 | 68 | 6 | 63 |

US Spanish adds ID `072` relative to both other discs. Both retail German files add ID `352` relative to the prototype. Retail edits include menu capitalization, VMU terminology, names and mission text. The US English file needs more than a filename change to reproduce EU wording.

## What changed inside the GHQs

The [GHQ format](../GHQ.md) preserves numbered slots. The comparison checks slot presence, compression type, decoded length and packed payload, then decodes changed slots and compares the tables in the [scene header](../decomp/readable/include/sys/s02.h). Slot numbers start at zero. Entity and resource IDs start at one.

### Retail scene changes

| Scene under `SCENE/` | Changed slots | Decoded scene bytes, EU → US | Findings |
| --- | --- | ---: | --- |
| `CONVOI.GHQ` | 0, 7 | 137,076 → 137,316 | 50 → 51 layers, 170 → 171 script blobs. 10 of 279 entity records change. IDs 275 and 276 gain a layer. |
| `FIREFIRE2.GHQ` | 0, 7 | 135,820 → 136,036 | 59 → 60 layers, 211 → 212 script blobs. 14 of 433 entity records change, along with occluder data. |
| `LIBERATOR.GHQ` | 0, 7 | 88,280 → 88,376 | One zone record changes. 7 of 206 entity records change, six growing by 16 bytes each. |
| `PORTLABEUR.GHQ` | 7 | Unchanged | Only the sound definition pointers differ. |
| `XFILES_SECOND_SEASON.GHQ` | 0, 7 | 72,160 → 72,240 | 5 of 172 entity records grow by 16 bytes each. |

The new [script assignments](../decomp/readable/src/8c01cdaa.c) in US `LIBERATOR` clear `UnitExt.lockable` at offset `0x12C` on entities 157, 158, 159, 163, 164 and 189. In `XFILES_SECOND_SEASON` they do the same for 104–108. The [target selector](../decomp/readable/src/8c040278.c) skips units with this field clear. These assignments are absent from the corresponding EU and prototype records. This supports a specific targeting change, without establishing a change in mission difficulty. All eight `AIRE*BOSS.GHQ` files match between retail discs.

**Sound banks match across all three discs.** Slot 2 contains the samples. Slot 7 differs in the five retail archives above and all 65 prototype archives compared with EU. Every decoded difference in slot 7 disappears when the four-byte `parts` field at offset `+8` in each sound definition is ignored. The [loader replaces that pointer](../decomp/readable/src/8c041146.c) with the address immediately after the header. These differences do not show a change to sound content.

### Prototype archives relative to EU

The slot layout is stable. Of the 65 archives, 57 change slots 0 and 7, six change 0, 4 and 7, `MENU.GHQ` changes 0, 1, 4 and 7, and `SCENE/FINAL.GHQ` changes only 7.

- **Menu and shared resources.** The prototype has 78 menu meshes. EU has 79. Removing EU mesh 12 leaves the same ordered mesh records as the prototype. Of 268 menu textures, only record 60 differs. In 58 scene archives, including all eight boss scenes, every differing 32-bit word in slot 0 is a shared resource ID of the form `0x400000xx` that increases by one from prototype to EU. This is consistent with the inserted mesh. A changed archive hash alone would overstate the extent of the boss changes.
- **Scene meshes.** Each of the six changed scene mesh tables has just one different record. The one-based indices are `AIRE4BOSS` 49, `CONVOI` 131, `MULTIPLAYERAREA04` 125, `PLANERACING` 103, `PORTLABEUR` 101 and `PORTLABEUR_REPLAY` 100.
- **Other scene data.** Beyond the menu and shared ID changes, `PIPI` gains one layer and one script blob in EU. `FIREFIRE2` changes two script blobs and two entity records. `PATROUILLE_FRANCE` grows three entity records by 20 bytes each. `MILO` and `PLANERACING` change zone data. Scene format version 149 is common to all three builds.

## Executables and behavior

All three boot at the standard [Dreamcast load and entry address](https://dreamcast.wiki/Boot_process), `0x8C010000`. The initial stub jumps to runtime startup, which calls the game's main function. The port begins directly at `Game_Main`.

| Property | EU | US | Prototype |
| --- | --- | --- | --- |
| File size in bytes | 748,444 | 748,444 | 741,548 |
| Runtime startup | `0x8C0B0340` | `0x8C0B0340` | `0x8C0100A0` |
| `Game_Main` | `0x8C02796A` | `0x8C02796A` | `0x8C0279AE` |
| GHQ decompressor | `0x8C04C928` | `0x8C04C930` | `0x8C04A4BC` |
| `Interpreteur` 1.00 build | Sep 28 1999 15:32:48 | Sep 30 1999 10:01:34 | Sep 08 1999 11:34:47 |
| Shinobi / syStart | 1.61 / 1.13 | 1.61 / 1.13 | 1.42 / 1.07 |
| bu / gdFs / pd | 1.47 / 1.08 / 1.50 | 1.47 / 1.08 / 1.50 | 1.44 / 1.07 / 1.46 |
| Kamui2 / kmdk | 16.3.0.0 / 1.3.0.0 | 16.3.0.0 / 1.3.0.0 | 16.3.0.0 / 1.3.0.0 |

| Build | SHA-256 of `1GUTH.BIN` |
| --- | --- |
| EU | `cb9bdedd499c43d288a35fbd5d272e4ac05ff7d535172595d4eff47799d8f59b` |
| US | `ee68a326da964fec5892b7226311f2293fd3a0bbf5bac496ec82991964d49bbd` |
| Prototype | `6620beab0306a31e2463a70acc8635dead7fa0c8f99cc1c6a895148adf0abff0` |

The timestamps belong to the interpreter. The library versions are embedded component identifiers. No unambiguous C compiler version or single SDK package version was found.

### How much code moved?

A straight comparison finds **316,531 differing byte positions** between the two retail files. Much of that is displacement. Using the [EU function ranges](../decomp/state/function_bodies.txt), 4,178 of 4,183 catalogued bodies match US byte for byte when their ranges are compared at offset 0 or +8. Of these, 12 match at both positions. The +8 region includes the save routines, GHQ decompressor and display code. At EU address `0x8C081400`, the code is aligned again.

The five exceptions are the EU entries at `0x8C01C9C4` (script expression), `0x8C027BD6` (includes the name-entry block), `0x8C027F44` (margin preview), `0x8C031DE0` (menu input) and `0x8C032DD4` (progress writer). In the menu input body, all nine changed instructions are relative branches or calls whose absolute destinations stay the same.

For a like-for-like test across all three builds, take EU entries below the [game code boundary](../decomp/project.json) of `0x8C068000` whose longest contiguous range is at least 32 bytes and unique in EU. Locate that range uniquely at an even offset in each candidate, then compare **all** of the function's recorded ranges using that displacement.

| Candidate | Exact bodies out of 1,540 eligible | Distinct displacements |
| --- | ---: | ---: |
| US | 1,536 (99.7%) | 2 (0 and +8 bytes) |
| Prototype | 1,472 (95.6%) | 23 |

The retail releases are close enough for a targeted address map. The prototype has wider layout changes. These counts compare instruction bytes, excluding gaps between recorded ranges. Identical instructions can still load different constants or call different functions through data tables. For example, the shorter US English filename moves the French filename from `0x8C09F768` to `0x8C09F764`, while a function pointer at `0x8C0A7330` moves its target from `0x8C04F7B0` to `0x8C04F7B8`.

### Behavior visible in the code

- **Script expressions.** Integer opcode `0xF5` returns 0 on EU and 1 on US and the prototype. Its [dispatch table](../decomp/readable/src/8c01ca2c.c) points to `0x8C01C9C4` in both retail builds and `0x8C01CB08` in the prototype. The effect depends on the calling script.
- **Name entry.** On the new-player path, US also resets the VMU file-list index after `Save_NewGame`. The extra store at `0x8C031582` clears `0x8C0A729C`. EU proceeds to set the menu choice. This is a concrete menu state change. Its effect on any reported bug is unverified.
- **Screen adjustment.** The [margin preview](../decomp/readable/src/8c027f44.c) draws a sample counter of 21 on EU, 22 on US and 3 on the prototype.
- **Video and aspect.** All three contain the same 17-entry display table, matching [mode selection code](../decomp/readable/src/8c056a50.c), a 640 × 480 fallback and an initial widescreen option of zero. The [movie selector](../decomp/readable/src/8c021fa8.c) chooses the 50 Hz or 60 Hz prefix from the display mode. The AVI headers indicate 25 and approximately 29.97 frames per second respectively. Region flags alone do not demonstrate a hard-coded 50 Hz EU or 60 Hz US game loop.

## VMU compatibility

**The layouts and filenames match. The progress version byte differs.** The [save structures](../decomp/readable/include/sys/s22_save.h) and [VMS container checks](../tools/pack_vmu.py) distinguish payload size from the space used on the card.

| Contents | VMU filename | Payload | Complete VMS |
| --- | --- | ---: | ---: |
| Options, language and records | `TOY_COMM.___` | 1,408 bytes (`0x580`) | 4,096 bytes, 8 blocks |
| Player progress and controls | `TOY_COMM.` + three initials | 384 bytes (`0x180`) | 1,024 bytes, 2 blocks |

The progress flags begin at payload offset `0xCC`, the mask at `0xDC` and the version byte at `0xE3`. The [progress writer](../decomp/readable/src/8c032dd4.c) writes **1 on EU and the prototype, 2 on US**. The writer starts at `0x8C032DD4` on EU, `0x8C032DDC` on US and `0x8C032DF8` on the prototype.

All three [progress readers](../decomp/readable/src/8c033026.c) restore progress before comparing the version against 1. Both versions pass the test for restoring the menu cursor and angle. The settings builder, settings reader and progress reader have matching instruction bodies at their respective addresses. This supports cross-loading in both directions. Use a copy for testing because saves with the same initials occupy the same filename. The port's [unlock utility](../port/tools/unlock_save.py) explicitly requires version 1 and will reject a version 2 US save.

## Implications for the native port

The [decompilation project](../decomp/project.json) identifies EU by executable SHA-256. The [port configuration](../port/game.json) uses EU guest addresses for entry, hooks and dispatch. The [disc path setting](../README.md) only chooses the media.

1. **Reusing assets with EU code.** The common movies, textures, sound samples and retail CD audio can be reused. EU code needs an English path alias for US media. Keep the four changed scene payloads paired with the intended game behavior and test the two targeting changes. This approach still requires the EU executable data.
2. **Supporting a US disc by itself.** Select a profile by executable hash. Map or normalize guest function pointers, string addresses, literal references and hooks, then handle the changed routines and English lookup. Validate menus, saves, video selection and the changed missions. A single global offset cannot account for the observed address changes. A separate host executable is not inherently required.
3. **Supporting the prototype.** Use a separate guest build profile with its own address map, SDK bindings and matched menu/scene set. Verify the older audio driver and five-entry language table. Mixing a prototype scene with the retail menu risks resolving a shared mesh ID to the wrong object.

## Checksums

The following tables identify the source images and every regular file. “All” means the same size and hash on all three discs. Repeated paths list each distinct version. For ISO files, the comparison walked the primary directory trees recursively, removed ISO version suffixes and hashed exactly the directory-record byte count from the 2,048-byte user data of each Mode 1 sector. Directory entries, sector padding and error-correction bytes are excluded. The boot hash covers the first 16 user sectors of track 03. Raw track hashes include all stored bytes.

<details>
<summary>Boot blocks and complete track files</summary>

| Build | Item | Sectors | SHA-256 |
| --- | --- | --- | --- |
| EU | IP.BIN | 16 | `1f5051835801ec30dd666b1c202b7019b7a4df3c785eb9efd1e89fed6700414b` |
| US | IP.BIN | 16 | `dcb2b68f92456fac4261ab8e386875f8f337e40e6e26bd11368f873f55fbc5a6` |
| Prototype | IP.BIN | 16 | `9568ee24a2ee5dc84f32b00aa668b1b4665fe2f7ddf52694754da78513b136c7` |
| EU | 01 | 7,107 | `234c3e907332705928c78498546dcac96d0d4eda3acd80f5d07d329841086570` |
| US | 01 | 7,107 | `1c8bdfe7774badc33476b9b3acfaaf42c9824f81c5c60f87f0af4250d63ed6d3` |
| Prototype | 01 | 7,107 | `99562f71aa895f40c71c97059a81642e5c03c334232cc461f3c3916d738941d6` |
| EU + US | 02 | 646 | `e03d6d82f37469b157ef496a407860ee694a3a8934e590e05f0a4967d0171f3d` |
| Prototype | 02 | 496 | `3ea9ba3b6e0e1be58068cd139ad73f6c4581f6458228ecbacfdeeed4cd1f3579` |
| EU | 03 | 156,750 | `a2847b125192620f89096af54d372ccac34f919edb73b0c7a03daade67e33b89` |
| US | 03 | 156,750 | `ff8c6d602f798c39be10c1737c7e93e58acba9d3f24291d48e809f18d4ce5420` |
| Prototype | 03 | 156,733 | `2b519c7371181eda2f39a923797a7abefb1196d8f28e00fcb053a7d2fe2c715a` |
| EU + US | 04 | 17,812 | `a7284f21bee8bdd8f8c3b6dea1fe07e2ff9dddb09505604a2f3724a71f820ba6` |
| Prototype | 04 | 17,812 | `e8f81425b160f5f5b8eb738a0261dc8d68b3ad0294a53c5e3c1eaf78b6710576` |
| EU + US | 05 | 14,379 | `ab04601eeba4c24af836f8282c6a30ed90d4c5cdd6dd9ff0d5b91978a6126d90` |
| Prototype | 05 | 14,379 | `4cfe98902b3b3c0ab50f77f522c3267c59ec642cffccc983975d5d2474aa11f6` |
| EU + US | 06 | 21,508 | `3e7a1a317013b5cd4c2ed261aa269237bca4f63d34355e825c9acd2b2a9ff637` |
| Prototype | 06 | 21,508 | `df9b2f3ae38646f6c241c598bd98a3554676887f2b4e802cd3584e7aedb2ad51` |
| EU + US | 07 | 16,418 | `b05075cfe470b808193db7df47db4bda954e7b76e5cc5620d6213655e5b37c59` |
| Prototype | 07 | 16,418 | `d098754fd16c32156a71f497f36d08ef6a073e284139664d8562cdaef74f6585` |
| EU + US | 08 | 10,782 | `36818cce0fb8148e6e5dc4cab54cb2cb3776a8d5eb423fbfc4605158b208af0a` |
| Prototype | 08 | 10,782 | `8a7d3b333728436c6979de7cddda782ca65cb722ca7f88222256668d733859e4` |
| EU + US | 09 | 20,293 | `29c6417baf85775d2964625d3bf64a428440321a2f92c576bf4c301709ce2149` |
| Prototype | 09 | 20,293 | `54f823f861ea76c672fd45e91a3b587a2c279c018027c7e1f93f48d008ed06a1` |
| EU + US | 10 | 20,260 | `7e2439650330986f2ec8e104125dce346e886ab1e99072ee3d438966bb782e5a` |
| Prototype | 10 | 20,260 | `96820b8c52289c59ad065c53d016cbf96e4cc986083c17039dc05dc6157b7162` |
| EU + US | 11 | 17,962 | `ba0593a254252955f22cf706ef9bb3f796f0ea754358c91af2fbd0424916ab65` |
| Prototype | 11 | 17,962 | `275e4237d8ab5be00f33eea39e91a8cc5115577c70d3c6fdfdfc28fa25802b93` |
| EU + US | 12 | 15,376 | `5fedceac8937a6af70de88576108fc967f0ef0558947fedee0b59a2459093ee8` |
| Prototype | 12 | 15,376 | `e70c7441838b3d84d45200f418b2e1407d1b5af59201582fb3cf057ddc4b41a9` |
| EU + US | 13 | 17,511 | `3df1f912a33f6dad61aaf790a65bed7017bfb77d220de8fc15e4e9a5e1bb8522` |
| Prototype | 13 | 17,511 | `c90848342e1321d71c5a9559286a73976a4dc94a3ac658c63e5e08c4e86a51a3` |
| EU + US | 14 | 3,146 | `77e6f73a5842bcfe07c313f1cdec6d0d423f804f4026f5c06d8f5537e401e544` |
| Prototype | 14 | 3,071 | `665b470ab89b55e4d72d358a0aee7d8d75d7d872a72f6754371cf156cd57672b` |
| EU | 15 | 171,953 | `a1ff16a7cf1872a7ce6457ac2019131919def0642a9891bbdc4ea2fbc156de55` |
| US | 15 | 171,953 | `e84f6ffb7583f58b910fec429851f3371a7fe27af22d23510463845268982f67` |
| Prototype | 15 | 171,745 | `182b764458d4ef322b08a24dce341e814eb95a35f3df80960f5acdec7bbbcced` |

</details>

<details>
<summary>Game volume — root files</summary>

| Path | Build | Bytes | SHA-256 |
| --- | --- | --- | --- |
| `0GDTEX.PVR` | All | 174,780 | `3f5a4c367e4f8a5eae6470bae4b7685282cf3066e17f092429de839c4ec98904` |
| `1GUTH.BIN` | EU | 748,444 | `cb9bdedd499c43d288a35fbd5d272e4ac05ff7d535172595d4eff47799d8f59b` |
| `1GUTH.BIN` | US | 748,444 | `ee68a326da964fec5892b7226311f2293fd3a0bbf5bac496ec82991964d49bbd` |
| `1GUTH.BIN` | Prototype | 741,548 | `6620beab0306a31e2463a70acc8635dead7fa0c8f99cc1c6a895148adf0abff0` |
| `50HZ_BUMPER_LRTF.AVI` | All | 6,790,706 | `2f9ab63cba414fa27403f669970f61f91cf78d0ce112e69364912146d983da34` |
| `50HZ_FINAL_LRTF.AVI` | All | 47,499,846 | `886bd62fcc98fc92fe63b8d5d65f2d7a8d49a3f4a3c28eba31ef4def0f4f763f` |
| `50HZ_INTRO_LRTF.AVI` | All | 53,910,912 | `5fcf9818fc7564455996b5fc6801e93faf2d14be165acb0bfc06c0699bb00f6d` |
| `60HZ_BUMPER_LRTF.AVI` | All | 7,783,968 | `b17485310e51c292fa3197258622145e850b530dfbb3feeb11b8989fa7bea1fa` |
| `60HZ_FINAL_LRTF.AVI` | All | 38,404,800 | `0bbfa800b28f45afabd59542678d06e16abe05a206925ffb4576084ab96516c8` |
| `60HZ_INTRO_LRTF.AVI` | All | 53,673,400 | `7c06234f79c1fd3ee7ec061bb575f3d1e370e6da16fdb15792f9f948ec9b9c7e` |
| `AUDIO64.DRV` | EU + US | 20,740 | `477ede3766c27fa58e4c14d5218c583b7806a29c328a6e0d4965293375b704e5` |
| `AUDIO64.DRV` | Prototype | 20,712 | `3c84ab87e9790916d90da80ae3fa4398d9a9d0e650dba5794d3a873d6a1e7fcb` |
| `GUTH.LST` | All | 3,951 | `66e20a19d03f72ca1cbf1cb9d605f4c4898dce3f2bc4005486836254e6a7ea41` |
| `GUTH_AM.TXT` | US | 39,163 | `eb4d53b8417cf81950af0230f1cda1bc4a527a4b4be90b123a631f1345c56936` |
| `GUTH_AM.TXT` | Prototype | 39,852 | `8d78ace73e182721c411eb4bed1d73c3b4beb140c6d5e3390f2a7f8b5d54a214` |
| `GUTH_DEU.TXT` | EU | 46,377 | `65233a6cac3ca03e80139f7a052fdec8b8d130b4c97ee5c8302678cdce01ff1a` |
| `GUTH_DEU.TXT` | US | 46,367 | `f1df99472f6f930c8f0b248edee2ac29a319006400d5ae0858e2c6583c3b497e` |
| `GUTH_DEU.TXT` | Prototype | 46,395 | `a48d01537041aaa864af114189c6b3a7b3713efb664b636ba5994c8cfbcd7a9d` |
| `GUTH_ENG.TXT` | EU | 39,717 | `eb01d5ebd8cd1fa32a703ef544305d58ff7efaee0f7200b39a358d02fb8bc2c9` |
| `GUTH_ENG.TXT` | Prototype | 42,103 | `c46857a3b2e9f6953b68a781dfe90183be1b9b56dd4ff1bd10a1c896de690fc5` |
| `GUTH_ESP.TXT` | EU | 43,105 | `43d3c32526546dcb41bb9924328e7982fe03265d9558c178d72b1510e127824f` |
| `GUTH_ESP.TXT` | US | 43,191 | `42b48a8706c17c70295c187d9d93e99849e7a041b716050ed32f6d47ef8315a6` |
| `GUTH_ESP.TXT` | Prototype | 43,311 | `d99d45da02191b5801732da945950f974e470c5ea98c7e2e8a071b65b5432628` |
| `GUTH_FR.TXT` | EU | 43,672 | `e56e86d065e6cdadd43c8d026c2ec730c7a8bed0cf3a3d4d8846531ba90e2052` |
| `GUTH_FR.TXT` | US | 43,725 | `695cecc2948f9fe1e60017bb28ba26c8b4e6a3c24a58d871e4f199204a6474df` |
| `GUTH_FR.TXT` | Prototype | 43,676 | `b3a7b1dfef199a97941783393aa473a2b70362df4a94600b9c7c7596b112e0c6` |
| `MENU.GHQ` | EU + US | 3,214,538 | `63f0dc98f891bbff73e08dfd9ac4b98d274502a9a6f791c8d100fb292bdaa355` |
| `MENU.GHQ` | Prototype | 3,212,814 | `efd22fdb85f5f67b4eb05f7a036388007558eb86953388fb66512c12874d3d84` |
| `NCLOGO.PVR` | All | 67,616 | `508f1554fcfb065d8d9a69b4133b99b4d64a9f3219f069ec60d3ec567aa287b6` |
| `TRUEMOTION.PVR` | All | 67,616 | `5721729b50c25c39bb7b0586c2d7d6825ec373cc221a45d555d9d03f5186225f` |

</details>

<details>
<summary>Game volume — SCENE directory</summary>

| Path | Build | Bytes | SHA-256 |
| --- | --- | --- | --- |
| `SCENE/12SALOPARDS.GHQ` | EU + US | 1,940,418 | `babbcf23e24f7b4824757669046b1a191406004d0e30608b7c15e14f22260dc0` |
| `SCENE/12SALOPARDS.GHQ` | Prototype | 1,940,418 | `672ddbb7abd4ef59484cefdd5ecf318f42de5bebfd529d2deb1056c64bc0a419` |
| `SCENE/AIRE08BOSS.GHQ` | EU + US | 2,387,002 | `68aba69660319fd69cd48d6a8e34bfd4ccc58e7e58649062b1b6eb6c66eb9a8a` |
| `SCENE/AIRE08BOSS.GHQ` | Prototype | 2,387,002 | `f08a427601910ddb5c91a9b8b3fc12e0fb8a9ce071963a3b93a765f7c610ed5c` |
| `SCENE/AIRE09RACE.GHQ` | EU + US | 2,284,378 | `a2345ef7960468a441f17ea27f89b2ab5337eac89116330db54aa45f66056bd3` |
| `SCENE/AIRE09RACE.GHQ` | Prototype | 2,284,382 | `16c3d3eb5f0f0cb18f3f6534b62a11bf867866ef1353b2d33af5d0b3a2600a54` |
| `SCENE/AIRE1BOSS.GHQ` | EU + US | 1,687,766 | `1f14738d42de657c21cbaa45bac5511ddc90cc89996b9b31d56d7b77eaa833a4` |
| `SCENE/AIRE1BOSS.GHQ` | Prototype | 1,687,766 | `f1cd00a1ca4b6eae4becc1ea19a14024a4f1b46744b795b8f589647630f1f0f5` |
| `SCENE/AIRE1BOUILLIR.GHQ` | EU + US | 2,148,530 | `3397eea2c0fd490871e47f8594701030703ce7cf2c67e7fadbe7d23787039886` |
| `SCENE/AIRE1BOUILLIR.GHQ` | Prototype | 2,148,538 | `ce7a67183acfb3658e0d3f5b50168a86273d9e9da500575ae89880dc3870650a` |
| `SCENE/AIRE2BOSS.GHQ` | EU + US | 1,548,014 | `b5e42406236f709eb150c195f84759277a0d4e6bdf3970dc26fb341c42399128` |
| `SCENE/AIRE2BOSS.GHQ` | Prototype | 1,548,018 | `128eb81742a4049c0d9857034861eeecc11890b3451e87fcc7b38e2cf95a5cfb` |
| `SCENE/AIRE2SAVEPRISO.GHQ` | EU + US | 1,932,658 | `ea2d99c15ae78a58ad3c526176f928a764e57bebd1bb8af5fc40cafbda79b8ba` |
| `SCENE/AIRE2SAVEPRISO.GHQ` | Prototype | 1,932,662 | `d3c3e225c827857590313ab2eb3b6367f71a2f1bf2113dedf760756f15139999` |
| `SCENE/AIRE3BOSS.GHQ` | EU + US | 1,862,822 | `acf5a1bdc80d247307c9bbf3962117beabf9a68fe5685388358690b8fc0b59b9` |
| `SCENE/AIRE3BOSS.GHQ` | Prototype | 1,862,826 | `2bca853d99d65f9b236e545a946e3be15826af49a7a9caece5354567d9d2d816` |
| `SCENE/AIRE3_ODEUR.GHQ` | EU + US | 2,040,450 | `4c2b36bdb8fd0c244dbda3674cf8d5a1e799c5d6063c60fc8b6f8ea8153b8eca` |
| `SCENE/AIRE3_ODEUR.GHQ` | Prototype | 2,040,450 | `1b6a5257aa3e35052d7ac38b5fcdc5bd8a900dae4a3e2ae1f85052293e459f3b` |
| `SCENE/AIRE4BOSS.GHQ` | EU + US | 1,379,650 | `cd7747841e9413f5e3d72e9489d95a5703554ad6e8726df5e4f909901450ceb9` |
| `SCENE/AIRE4BOSS.GHQ` | Prototype | 1,379,598 | `168e1d1deb50d452d0ed54ac1694eca1239f2812ef525dc530f77be158add3c9` |
| `SCENE/AIRE5BOSS.GHQ` | EU + US | 2,054,682 | `e21991f45186772722fd6a1483b260de757c603eb94ca518d05bea8aa08a06e1` |
| `SCENE/AIRE5BOSS.GHQ` | Prototype | 2,054,682 | `bd7e9cf1002a2ab289cda966afde043a45a337f73686fdbd29271c9f3a4d4107` |
| `SCENE/AIRE6BOSS.GHQ` | EU + US | 1,942,622 | `93ad0ed3efbbf2687d5399716a76904953a5de151d6e5fe730593b28077e94ac` |
| `SCENE/AIRE6BOSS.GHQ` | Prototype | 1,942,618 | `344386065f2be21cf61065361cbcd9a8d4985df4d516f128791ec1ec90b94739` |
| `SCENE/AIRE7BOSS.GHQ` | EU + US | 2,388,686 | `2a90e73eb524f6868412a4347e7566e8e62e7aa7b2211319b6b3de027ad934b9` |
| `SCENE/AIRE7BOSS.GHQ` | Prototype | 2,388,678 | `91700838ed7216b1c4820700b7944528de8d9261e182bd9a641b22aa34243d6b` |
| `SCENE/AIREINTRO02.GHQ` | EU + US | 1,363,230 | `e3f898e3088e553ae9b8d23cd1b5988509faeb8304855c3f30a7ef2cbebabe85` |
| `SCENE/AIREINTRO02.GHQ` | Prototype | 1,363,226 | `a0777d2169ad38a4593a9d4e920a237bdb7ee304a6e8e831e224703a83a11ed8` |
| `SCENE/ALERTEALERTE.GHQ` | EU + US | 2,644,334 | `9e2935607cfbdb1bd9b50c5b73a38e8a5cf6e1dbd759b232116ae0b38d10b40f` |
| `SCENE/ALERTEALERTE.GHQ` | Prototype | 2,644,342 | `f76447bd12503d042348b8f160e83975fe490a3b65ee29ae6ac15e10a805106b` |
| `SCENE/AREA02GENTILSVSMECHANTS.GHQ` | EU + US | 1,708,922 | `fe6733a01d3c359ca037f48a7a783d36693e9fc6acd0f06bacc68b38a4adaeb5` |
| `SCENE/AREA02GENTILSVSMECHANTS.GHQ` | Prototype | 1,708,926 | `1cd5d5f5e7dc5fc863aa0382eaac10906f2892308da4b44adb59d5f17bb142b4` |
| `SCENE/BACKDRAFT.GHQ` | EU + US | 1,702,374 | `9fbf146fb270ad2e3b5d6cab7d735b6a21e3c7ac88ece153ad0ed637c8ac6caa` |
| `SCENE/BACKDRAFT.GHQ` | Prototype | 1,702,378 | `5191aeca71a4e46b559c4dd78317774a754664a18b726dffb892edca249d9eb4` |
| `SCENE/BOMBARDEMENT.GHQ` | EU + US | 2,574,874 | `353e9724ffc8d30f05f4fbaade56036d22e71c5ced08ff7129584f8bda793f15` |
| `SCENE/BOMBARDEMENT.GHQ` | Prototype | 2,574,874 | `b35755a0349a57de5867f78a7e52c5d9cf78a789b867d59336f8f52a5d19309a` |
| `SCENE/COMBAT_AERO.GHQ` | EU + US | 2,118,654 | `a816b7efec909a0cc581d3f9fa8d6ae3963e70d5c020ff14cf4ab81d09ad8326` |
| `SCENE/COMBAT_AERO.GHQ` | Prototype | 2,118,654 | `6ecfa50780ce80a8dd164590ef187298264aeda5a17912327467fafb5ab1072e` |
| `SCENE/COMBAT_AERO_REPLAY.GHQ` | EU + US | 2,139,238 | `a7d58e13f91cab2c7a108737b947d332b6a65c396a0d46ec78955637dcb531a4` |
| `SCENE/COMBAT_AERO_REPLAY.GHQ` | Prototype | 2,139,230 | `f3d7186b84c09ed8c807a40e8efe705ae95e93ea635dcf8f7fd05a9a7b5074ec` |
| `SCENE/CONVOI.GHQ` | EU | 2,535,094 | `777033ec916ba62e9e193422e77d720b8a8653c0bed28800d9ab834dccdcbb52` |
| `SCENE/CONVOI.GHQ` | US | 2,535,182 | `aaa2026df615eceea4ebd53ef6e1c28fc93385b6d323459bf1a8fda606f4e2a4` |
| `SCENE/CONVOI.GHQ` | Prototype | 2,535,050 | `b3fc9a3c72959a21d6a419e9a23dc39a1793504b0e8a9b3c51f2cf9e4e9a2836` |
| `SCENE/DESTROYBRIDGE.GHQ` | EU + US | 2,211,910 | `9269c9fb8a6469ce4129220882007460b382dad8f396e13bddccba7f788ad1d3` |
| `SCENE/DESTROYBRIDGE.GHQ` | Prototype | 2,211,914 | `d8aaabe0276504b1c2c3e5d6dbcd50883bf8d734383c9e3edbe38428d7a0d215` |
| `SCENE/EAGLE_DAR.GHQ` | EU + US | 2,308,098 | `e86f8390b724e96792150879372ebb151c53c036b56f605fe42860a5587b9586` |
| `SCENE/EAGLE_DAR.GHQ` | Prototype | 2,308,102 | `be75f79f620aa93804a3394a90884404597ff6de0de6e93632e5adb6f849981c` |
| `SCENE/ETEINDREBOUGIES.GHQ` | EU + US | 1,785,770 | `8ff84ed871ee88b24b72999308ad3e74b98641f65aca287adedee0fc46286d18` |
| `SCENE/ETEINDREBOUGIES.GHQ` | Prototype | 1,785,766 | `c1e227018613af8fb0b3df546dba1d06cea4772ee792d9b403d1665d2a1ef5ad` |
| `SCENE/FINAL.GHQ` | EU + US | 2,513,174 | `5b43043ef21635fc89c65a2beebe02345113ad673ba2856a890d74691b9f995d` |
| `SCENE/FINAL.GHQ` | Prototype | 2,513,178 | `151fff5dc2ea36c49566b95d25a73b94c8be45e5ba6c8b9f99e3c1cb929efb0a` |
| `SCENE/FIREFIRE2.GHQ` | EU | 2,643,358 | `50b758dadbe4b35834c32be212c3231300e2e81f478c8aa0b1bf49c50f964b9f` |
| `SCENE/FIREFIRE2.GHQ` | US | 2,643,454 | `4f576a08217d8b6e447869cfd422783226ae21f343aba0221b4d2d98e129a39e` |
| `SCENE/FIREFIRE2.GHQ` | Prototype | 2,643,366 | `92c0666927e82534676ffbaea07f1ad480cbc9ccda30c02e3f72d50881b8f6af` |
| `SCENE/GODZILLA.GHQ` | EU + US | 2,064,082 | `0c962f8d0ba4e610e90377136b6f484fe0f0d934af288fedcab5496d219dafe8` |
| `SCENE/GODZILLA.GHQ` | Prototype | 2,064,082 | `0664ed5526f46051415def62e292590d40cd94c4d6a92e03513f7cbbf56db8b0` |
| `SCENE/GOKIBURI.GHQ` | EU + US | 2,084,986 | `05fc85d76f22c07f07ada3e92e723275b4ac3b162e5ab8d48c96d342bdb52f97` |
| `SCENE/GOKIBURI.GHQ` | Prototype | 2,084,982 | `7bb6608f0f7e9bb225fc4b07337250b844a32a6863c571bf27a7453b47ab74d6` |
| `SCENE/GP.GHQ` | EU + US | 2,039,990 | `8b359787042f394bc118e80b528fda83ffa5f364981707f283b6944d1572e20c` |
| `SCENE/GP.GHQ` | Prototype | 2,039,994 | `8c18c81feadabbb874036bc573e561abd7bd6dc95616b2ab8f2f56ad9fe1469c` |
| `SCENE/GRAVITY_RACING.GHQ` | EU + US | 1,590,110 | `9951878b4ff6315be38ac2d9565bf350c659cd18867a5f5f4049cc9f9a31a33f` |
| `SCENE/GRAVITY_RACING.GHQ` | Prototype | 1,590,110 | `2a70ccc68bca9a954d3ad94cfa2a9fb53e08d1f6037e29ad382eb9fcadc73b4c` |
| `SCENE/GROCS.GHQ` | EU + US | 2,008,602 | `049f713545a2ccf6199249c5894ba34aa4b5e0b86c158bf0786c25f72986e1e2` |
| `SCENE/GROCS.GHQ` | Prototype | 2,008,602 | `bb9add7a1203a165c5e037c7851d8999ecbd9bd44212e418f33c304c62de80d6` |
| `SCENE/HELICO_RACE.GHQ` | EU + US | 2,197,122 | `5d5f481cd030863c326a1c7553095f481db4810c2715395448208b152efd76f6` |
| `SCENE/HELICO_RACE.GHQ` | Prototype | 2,197,122 | `94386f4ccbb3c4c9acfc2724298613f374a0bb72c7db5347271c6adff922969a` |
| `SCENE/HOLDUP.GHQ` | EU + US | 2,359,374 | `6728d0e82151a6db6bf8fdffcd74550d8e64a1110fd0d4e8d81294d4967244c8` |
| `SCENE/HOLDUP.GHQ` | Prototype | 2,359,374 | `1783a399a16c28465e2de82c47edd1ceac4978aa206a5de2cea405d8120949f0` |
| `SCENE/HURRYUP.GHQ` | EU + US | 2,229,570 | `1972971750714b0881920cd24f08ee11c6c31b95c4233c3bcb17af2aa5eb8b6d` |
| `SCENE/HURRYUP.GHQ` | Prototype | 2,229,574 | `9086d1102faaf24c8aad50676b2c6991ada3d4f0583cbd98bf1417354f106756` |
| `SCENE/LAPD.GHQ` | EU + US | 2,196,434 | `2dcddba8bc545841c9da1cb4313a0e143e3ddd012c3bfd54af2da320a8336926` |
| `SCENE/LAPD.GHQ` | Prototype | 2,196,434 | `bdad91acc242a8fd6ea5e0b09684054895fa0d842e4be84b4da83b972945b83d` |
| `SCENE/LIBERATOR.GHQ` | EU | 2,540,034 | `e6d342540cf155b592d90c9c45865fb45fb8477c9010e3c87c1ecb4fe9629fc6` |
| `SCENE/LIBERATOR.GHQ` | US | 2,540,058 | `f3e8fcdbee3d34a7773ad922b5c0d999e41949e0fe109d45813cc3d8acfde9cb` |
| `SCENE/LIBERATOR.GHQ` | Prototype | 2,540,034 | `a3bb95abf0328241117aae181457f61488221102392da1d4aa5fdab1fa2a9c63` |
| `SCENE/MADGUTH.GHQ` | EU + US | 2,511,610 | `4ba835cd716c0762925b349bee53b6a814ac7fde14cd4013689b528f8184daaa` |
| `SCENE/MADGUTH.GHQ` | Prototype | 2,511,610 | `a20812dbc131f745700ecb7de152f2976ddac994212ff9db4efb4c455f375959` |
| `SCENE/MAISONPOUPEE2.GHQ` | EU + US | 1,931,374 | `603b07ea6d279688797490a7f65beb461878b4cd35acac88773f542254f98ecc` |
| `SCENE/MAISONPOUPEE2.GHQ` | Prototype | 1,931,370 | `db75e7ac05f40ece90441aa374feef1a9f8851385a4fd34d18043c977055272b` |
| `SCENE/MILO.GHQ` | EU + US | 2,472,966 | `88c2119d3321f7500750e64f7de65868980d03d2b98108f5a44b87b05a63249e` |
| `SCENE/MILO.GHQ` | Prototype | 2,472,966 | `b59c4a94bc4b1f82440d00a14b4f0d5514e2d99146f492bd1be239f3ee1f37fd` |
| `SCENE/MULTIPLAYERAREA01.GHQ` | EU + US | 2,543,330 | `544b5d6253fec7933a2804194de37b29902ca399918d8b228eb7b54738bdc2ca` |
| `SCENE/MULTIPLAYERAREA01.GHQ` | Prototype | 2,543,338 | `ae65d70cf6982c65d2bba621b4bd8975d59454fe1dabf68cad603065c3dcbac5` |
| `SCENE/MULTIPLAYERAREA02.GHQ` | EU + US | 2,637,946 | `01b5b5ab5c35c546b65c793090250b00821275e3647a1b1e0eb672df6ccc9c1a` |
| `SCENE/MULTIPLAYERAREA02.GHQ` | Prototype | 2,637,950 | `e87499beadb1aacd92165dfc80d280ef4e67da70d691a2f9a0ff3e5848ac3a1e` |
| `SCENE/MULTIPLAYERAREA03.GHQ` | EU + US | 2,453,886 | `eb2384ae6f67ce5e4451bf1e7299ecd01efa5d6732df8cc271397290ca51de4a` |
| `SCENE/MULTIPLAYERAREA03.GHQ` | Prototype | 2,453,898 | `3f2a4a04027ab642bbe9d98eaa8c993c4e8e1524db3f7fa88a711b57bc6cd792` |
| `SCENE/MULTIPLAYERAREA04.GHQ` | EU + US | 2,479,046 | `490e3d24a68fcf27923c3705f137df18297e05ba97103b71265da936402bd5d6` |
| `SCENE/MULTIPLAYERAREA04.GHQ` | Prototype | 2,479,010 | `6fcfcb99fbdbae45c8bbbe4ad6f31e9d42344628d436c39911a01216af38dbac` |
| `SCENE/MULTIPLAYERAREA05.GHQ` | EU + US | 2,689,506 | `6b56317b90f93cff90576c17988502a0f9dd60790e00d00389e1588a488db3f9` |
| `SCENE/MULTIPLAYERAREA05.GHQ` | Prototype | 2,689,510 | `3bb91613e001e066f20787081d35b2dcb2003b9d2593335559876b3e0661a177` |
| `SCENE/MULTIPLAYERAREA06.GHQ` | EU + US | 2,472,766 | `1793187500f0eb7368632623732c79e42f3cc7c735c21d9dbc58411738fbc15d` |
| `SCENE/MULTIPLAYERAREA06.GHQ` | Prototype | 2,472,770 | `34af7cf07c73f4837afacd870e682e42357337c139b1c7da171cd4098ebe3a28` |
| `SCENE/MULTIPLAYERAREA07.GHQ` | EU + US | 2,912,838 | `905359eff48a9c637a212096fa63ce97f7eb52a7fa1323b15e492d9ef6fc4497` |
| `SCENE/MULTIPLAYERAREA07.GHQ` | Prototype | 2,912,842 | `1416e5d54dd41bbc127d34cb50f33d690f95b1777eed3c36533d79b081b0acc7` |
| `SCENE/MULTIPLAYERAREA08.GHQ` | EU + US | 2,825,554 | `de47a6e58b6bcf401d51d4592adfa3a483291fd89258040d7b74232e59dd36cb` |
| `SCENE/MULTIPLAYERAREA08.GHQ` | Prototype | 2,825,550 | `08250e81deb1ab11b4491966892013b47c8b90f15d8ad8e87a99994c66f62347` |
| `SCENE/OUNGAWA.GHQ` | EU + US | 2,325,266 | `51dd76bcb301abf3a9463f18f17e5b32290d1c6a7b249ed1147dbadc274396c6` |
| `SCENE/OUNGAWA.GHQ` | Prototype | 2,325,266 | `deaca3777f2c92a709e627b0343a848fc267069f09d79d27dfe7436bc6b5f3fe` |
| `SCENE/PATROUILLE_FRANCE.GHQ` | EU + US | 1,685,342 | `109635b588f11ff8432266eef95588b935e5c80bf011e8c7640ca45fbc275357` |
| `SCENE/PATROUILLE_FRANCE.GHQ` | Prototype | 1,685,326 | `538d8bf3e0e70d1227ebec9c0dbeec93678da2791599829bdd58cbd8a25449a0` |
| `SCENE/PIPI.GHQ` | EU + US | 2,410,398 | `49e3d8700e378446531f0d3cecb0ed4f1a7e549654a2ee289ab8801cec750bdd` |
| `SCENE/PIPI.GHQ` | Prototype | 2,410,338 | `c15ce73a9b3845dcf7820936c940f4c72c204cef2e6d352fb012eb2142b2eb37` |
| `SCENE/PIRATE.GHQ` | EU + US | 2,204,434 | `b869e8025f4ab322002dbc4eee327534141b3ea353b5f4e986a2107871ce9554` |
| `SCENE/PIRATE.GHQ` | Prototype | 2,204,438 | `3bae753fc214a4fdba9fc5be23c5af78478bd2e2d54d69242a3842bc5349646b` |
| `SCENE/PLANERACING.GHQ` | EU + US | 1,867,278 | `0b5fa2563ab41bd1a8c05e5914a21a82aad15879a33bb79323454dad69a3ff42` |
| `SCENE/PLANERACING.GHQ` | Prototype | 1,867,238 | `cfcb453e0a569880c201ea2d405611048e2ac3558e4c8732c12dac4d5de69617` |
| `SCENE/PORTLABEUR.GHQ` | EU | 2,079,646 | `c42721e59019be9e00ad8d473a26d2fcd2e8a47dad56439994d0830a020befa8` |
| `SCENE/PORTLABEUR.GHQ` | US | 2,079,646 | `cec00d9ab10071885ab13dbf73ec183bd9edd188ad71a051465ca1ff4440569f` |
| `SCENE/PORTLABEUR.GHQ` | Prototype | 2,079,606 | `7711b25ef114befad1e17a70799198c8ca4c9077be5e284b2474a0b03ce25010` |
| `SCENE/PORTLABEUR_REPLAY.GHQ` | EU + US | 2,133,126 | `3136bd69e0df81012a8415b55fafe9af6367961b1ba379a2b117229b7d1cae11` |
| `SCENE/PORTLABEUR_REPLAY.GHQ` | Prototype | 2,133,082 | `b1a321ac146a99d00a800fff2b3234ae620cc970bc961067903beae82262f859` |
| `SCENE/RACING_AERO.GHQ` | EU + US | 2,189,466 | `8ac5544cbfe2e4c072940d3f4c3ad0bff1f74501657baba19b1d1a851dd4c891` |
| `SCENE/RACING_AERO.GHQ` | Prototype | 2,189,470 | `a899d5a9771471bdbd3af7aaf3392bf44215e9a0602a2d5682a160b841521ff0` |
| `SCENE/RUNAWAY_TRAIN.GHQ` | EU + US | 1,841,058 | `345d9e58f3c021e72b0785ad7f53774c85fe57128edbb7726180fcae62ba1519` |
| `SCENE/RUNAWAY_TRAIN.GHQ` | Prototype | 1,841,058 | `74551fee1323fa03201b1d7f3e4e65192060e8679b1e479225543844f012ef55` |
| `SCENE/SPACE.GHQ` | EU + US | 2,417,770 | `9f28665cc7a86c0215a30ef3583772faa8d485d7fe5feb80b8784b96f41bb049` |
| `SCENE/SPACE.GHQ` | Prototype | 2,417,770 | `9d6ae5db0f069b6a06ce53d2c4ca3da9074b270e816e11654cec18fceda5ee69` |
| `SCENE/SPACE_REVENGE.GHQ` | EU + US | 2,472,594 | `0c1551c1508a166f19957a4d00877e38312fb88a6a928a57d33b709709f59ca1` |
| `SCENE/SPACE_REVENGE.GHQ` | Prototype | 2,472,594 | `58d32d0f54c66a40c77e2892336256157c70e6e578d1eafd99cdbf3141476b12` |
| `SCENE/TRAINING.GHQ` | EU + US | 2,181,494 | `399a1d72fd9818e661d40ed4441cf455461cde7fc0221940212a1e3af02c6c0f` |
| `SCENE/TRAINING.GHQ` | Prototype | 2,181,494 | `25f9c411c5b9dbd5d6fa5b9108755030b54fb05c057d19de2eabdcc677047cf0` |
| `SCENE/TRAINING_REPLAY.GHQ` | EU + US | 2,231,110 | `25a60413da576cecf795bae5127c7c5ca0df282dee8f96eba24818add908d40b` |
| `SCENE/TRAINING_REPLAY.GHQ` | Prototype | 2,231,114 | `3c77b0d1b987223dde4c555cb0af8e770848286ac9a5f2be96c486e1dd712774` |
| `SCENE/UBOAT.GHQ` | EU + US | 1,929,078 | `cc4d4fc8dff56cd2da8b59bf9b21790352d5816453cece13f0bcd85f5e31f792` |
| `SCENE/UBOAT.GHQ` | Prototype | 1,929,078 | `bebb5732c7bf13e47b453b76c8850d7d0f416c7037e869a04530356976247f85` |
| `SCENE/WILD_RACE.GHQ` | EU + US | 2,082,890 | `d3ae50fa77f6b8103d85c5354be7202464fd6b165233c82da469893a4a517a89` |
| `SCENE/WILD_RACE.GHQ` | Prototype | 2,082,890 | `0c78bd94348823b6543d03ac37ef0ae261a640bd3d5bfa63317f2475dbb8eb62` |
| `SCENE/XFILES.GHQ` | EU + US | 1,458,642 | `45ebb426c24318d1d751c410b29b59764a46ed96c3b5c67aa493ea9181f60c4c` |
| `SCENE/XFILES.GHQ` | Prototype | 1,458,642 | `217da8cc67fc25d0c71ac85869395364e09b7d6d971738aa1f68498c15512a9a` |
| `SCENE/XFILES_SECOND_SEASON.GHQ` | EU | 2,168,702 | `6208a9071505259ddbec0ba59e55550d3ce374d1c2685552fcc03858110a6c5e` |
| `SCENE/XFILES_SECOND_SEASON.GHQ` | US | 2,168,726 | `e5ffd016014206d6dca5830d418f6bffacfb9e7c07a692b9143c9de82d21fbc2` |
| `SCENE/XFILES_SECOND_SEASON.GHQ` | Prototype | 2,168,698 | `5295e2c9d3d108e60e4404a99b27d12778736c80341961590286fd3721de83bf` |

</details>

<details>
<summary>Single-density volume</summary>

| Path | Build | Bytes | SHA-256 |
| --- | --- | --- | --- |
| `ABSTRACT.TXT` | All | 80 | `d05f6b405800819b5d02fa033d65fa2129ace082a74f01c48b0846bc94a11590` |
| `ARTWORKS/BOSS.BMP` | All | 921,654 | `d87a4c00fad4dfa3f6b1edba25a5b59d9de40b11a7d233aea134c35d1c993c55` |
| `ARTWORKS/CASQUE.BMP` | EU + US | 1,440,056 | `4a1934b7740f3d15db5be58effdff9a82f45b8ae1eed8aeb83f8c7bf1a5e8806` |
| `ARTWORKS/CASQUE.BMP` | Prototype | 1,440,056 | `028db593d22392ba05e8fb029d3175c018e0a1904b1e3dd223449e836a78872c` |
| `ARTWORKS/COVER.BMP` | EU + US | 1,080,056 | `3bd6cae65866fe36ee732a540791724cce454b70e8e4349cce77481ff78069f6` |
| `ARTWORKS/COVER.BMP` | Prototype | 1,080,056 | `5815513f3af42703327f8f36d8edc5b1b87a2868c80405c3ad9e2d7d3fda4ce1` |
| `ARTWORKS/GUTHY_OURS.BMP` | EU + US | 480,056 | `5988216becca78408e60e7922ca65bdd4fbd4f30b1837a711ca000adde63491d` |
| `ARTWORKS/GUTHY_OURS.BMP` | Prototype | 480,056 | `520cff8b33f4cf6096cb713bd0a0c7176a144ee3a4185c2f1ed70b914fd4a8e9` |
| `ARTWORKS/GUTHY_TOYS.BMP` | EU + US | 759,276 | `b61928d7fd4158f7449fa5c2d8846b728b73150be80541199104634a99564420` |
| `ARTWORKS/GUTHY_TOYS.BMP` | Prototype | 759,276 | `08999a7cea8c66ff4199f637d5e222cb246f53791d10512c11860a630012da35` |
| `ARTWORKS/OURS.BMP` | EU + US | 921,656 | `d1810dcfabd4b4ad29ae1e42924dee2a7a3dad7ccba6703b6fe0eb799338fc09` |
| `ARTWORKS/OURS.BMP` | Prototype | 921,656 | `889aa9acb4f636e72a06b725b952a7b87ed31663435a8f184b6a92c29ef9aca3` |
| `BIBLIOGR.TXT` | All | 84 | `549285dc2b1786aa912a529851d2c7f4bf74d440c781e7ed8da5e4644be2160b` |
| `COPYRIGH.TXT` | All | 29 | `fd71045ad0dd3c4f9a2d7d90b571efff4e76574271a00d27b5e2daaa77c5761a` |
| `ICONS/GUTHAV.ICO` | All | 2,238 | `4ff5883d42f0c89e70f505849ba947910d52afadac4643ba6a23c60362c0aa63` |
| `ICONS/GUTHY.ICO` | All | 2,238 | `b85cd4668c2d2a18cdb63938b28892be986b573975e6366c7151f377265ada3c` |
| `ICONS/GUTHYOK.ICO` | All | 2,238 | `e7679521ef2b269e4d76e63115e16c33cd9979ffcd2fc2e3ec5b4bd9378ac37d` |
| `ICONS/NC.ICO` | All | 766 | `053743732e66daa7f924012b7f6bbc0191ccdbb8b5afca07109b3fdb4da3ed26` |
| `ICONS/TOYCO.ICO` | All | 766 | `a85ca50a95e9b568ccff0620f2ea6454980a5444e9b67c0f39084d36d17830cc` |
| `LOGOS/NO.BMP` | All | 441,656 | `1d79bae2874b5dc072488820db65b222059d9608d892f64809856807e425dcd6` |
| `LOGOS/TOYCO.BMP` | EU + US | 729,656 | `e749ad6f61dbca0250a047cefa675cc4b8f281174a2b45d6f69d4bb014952f12` |
| `LOGOS/TOYCO.BMP` | Prototype | 729,656 | `55ac8164c84a158f658e5cfa93dbb47a3f8923142ae3556653e2743fac8e59bf` |
| `SCREENSHOTS/A1.BMP` | All | 921,656 | `24c3cbab5b4cd4ab2ba3277f2cdb83db7da22c01d3d979a2dac4526a9e1565ba` |
| `SCREENSHOTS/A2.BMP` | All | 921,656 | `08db54bba2f9ccb6d64236795a09e5ab5692363a7b0907a36339d1ab88d1edc7` |
| `SCREENSHOTS/A3.BMP` | All | 921,656 | `f87e5b6906a852f65e5c23000e66a22f0df9d6569b90816455ae51a8e10da7a2` |
| `SCREENSHOTS/A4.BMP` | All | 921,656 | `d99e6a12288a75e86ffe3e3374e1e3a82324b03291be24d44aa3ad8751aa7a74` |
| `SCREENSHOTS/A5.BMP` | All | 921,656 | `ebc0af422fad0a6b892ef9c9361dd0790105c975deda438bb85a001d2db45bb6` |
| `SCREENSHOTS/A6.BMP` | All | 921,656 | `df7517917111729d8b16ef68bc5c99a1a6a6d89de51d7b0d42ba948c29d82a75` |
| `SCREENSHOTS/A7.BMP` | All | 921,656 | `f10d142edc2ea17f3e356cd6e9885937b0f9d58fa8199f9ca43cdc6da5a2f7d2` |
| `SCREENSHOTS/MULTI.BMP` | EU + US | 921,656 | `62d5df08204c301a48cf5fc2ecaab8463f78a0d7d32f933651567012ef869f43` |
| `SCREENSHOTS/MULTI.BMP` | Prototype | 921,656 | `f640c88a7e6c2890853c70ab4403caf919bbf24d1acb04626b91ade69a21af58` |

</details>
