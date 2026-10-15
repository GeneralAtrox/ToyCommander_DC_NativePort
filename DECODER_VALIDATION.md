# GHQ decoder validation

Verified on 7 October 2026 with the user's European Toy Commander disc data.
No synthetic test cases were created.

## Original-routine comparison

Ghidra 12.1.2 imported the original `1GUTH.BIN` at `0x8c010000` using
`SuperH4:LE:32:default`, with Java 21. Static disassembly and decompilation identified
`0x8c04c928` as the decompressor. The GHQ loader at `0x8c04e3a2` confirmed the
10-byte section header and the type-dependent minimum match length.

Ghidra's P-code emulator then executed the original machine instructions for each
of TRAINING.GHQ's eight compressed sections. The packed payload was loaded at
`0x8c800000`; destination bytes at `0x8c200000`. Registers r4-r7 received destination,
source, declared size, and compression type plus one. PR was set to `0x8c04c992` as
a controlled return address. No routine instructions were replaced. The final r4
and r5 values matched the declared output and packed lengths for every section.

All eight emitted buffers were compared directly, byte-for-byte, with the C++ CLI
output: **zero differences**. The ninth, stored section was compared with its raw
payload and also matched. This validates this decompression routine and input;
it is not a full-game capture or evidence of scene/model interpretation.

Training source SHA-256:
`399a1d72fd9818e661d40ed4441cf455461cde7fc0221940212a1e3af02c6c0f`.
Executable SHA-256:
`cb9bdedd499c43d288a35fbd5d272e4ac05ff7d535172595d4eff47799d8f59b`.

| Section | Decoded bytes | Matching C++ / reference SHA-256 |
| --- | ---: | --- |
| section-00 | 101,840 | `c8af1e4bccae0e4a4dcb217afc15e4b982ae0dfaed1a31bf85ec84d9a3f7fa17` |
| section-01 | 1,250,876 | `b21b1deee88d7894944e74f31faef62ed6eb37aa70e073fd355ceaac7ba3c16d` |
| section-02 | 1,026,072 | `c71986bdc5561cbe437c7843f10ec948626b53de157393549d963042cae84c83` |
| section-03 | 4,420 | `c74502640bcf07bc5c4a2b651073655925eaf5bd77c594a8b7a8d83c34b91d55` |
| section-04 | 518,324 | `18585addea4f695df14b9952a88f31a852750652e3403a1deaa00f9733b2e260` |
| section-05 | 26,032 | `1a3a0a3c813af9547724f2b6af96828d0abc2d72da0b40aaac66afba5fd47f9c` |
| section-06 | 21,116 | `bc1b1c0dddf24699a698b50f20a134627774d48582af9986c1883d9210d76dc1` |
| section-07 | 8,672 | `3f64d7fc0273f73bd3a8c72aa1b97cc345f9b795a12fe476985ac345b014e9a6` |
| section-08 | 4 | `df3f619804a92fdb4057192dc43dd748ea778adc52bc498ce80524c014b81119` |

## Additional real archives

The native C++ `verify` command successfully decoded every section in:

| Archive | Sections | Total decoded bytes | Validation |
| --- | ---: | ---: | --- |
| TRAINING.GHQ | 9 | 2,957,356 | Exact original-routine comparison above |
| MENU.GHQ | 10 | 5,398,272 | Bounds, token references, output lengths and complete input consumption |
| PLANERACING.GHQ | 9 | 2,594,908 | Bounds, token references, output lengths and complete input consumption |

MENU source SHA-256:
`63f0dc98f891bbff73e08dfd9ac4b98d274502a9a6f791c8d100fb292bdaa355`.
PLANERACING source SHA-256:
`0b5fa2563ab41bd1a8c05e5914a21a82aad15879a33bb79323454dad69a3ff42`.
The last two archives were not independently emulated.

The standalone Release build and Phangrade's CMake integration both compiled and
ran successfully. The production executable is `dist/toy_ghq.exe` and has no
Ghidra or Python runtime dependency. Temporary builds, emulator outputs, Ghidra
project databases and validation-only archive copies are removed after checking.

Training section 1 contains 257 `PVRT` signatures. This is a useful lead for the
next scene-format investigation, not a claim that textures or a vehicle model
have been fully interpreted and exported.
