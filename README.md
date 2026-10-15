# Toy Commander C++ GHQ decoder

Native C++20 reader and decompressor for the original game's GHQ scene archives.
The decoder runs without Python, Ghidra, an emulator, or third-party libraries.
The optional C++ model tool now exports indexed object geometry, normals, UVs,
materials and original PVR textures to OBJ/MTL/PNG. The first reviewed export is
the shared airliner, object 10 in MENU.GHQ. Full game material effects, animation
and scene hierarchy playback are not implemented.

## Build and use

Requires CMake and Visual Studio 2022 with the C++ workload:

```powershell
Set-Location <this repository>
.\scripts\build.ps1
.\dist\toy_ghq.exe list .\artifacts\icon-source\TRAINING.GHQ
.\dist\toy_ghq.exe verify .\artifacts\icon-source\TRAINING.GHQ
.\dist\toy_ghq.exe extract .\artifacts\icon-source\TRAINING.GHQ C:\GameAssets\ToyCommanderTraining
```

`extract` requires a new output directory and writes `section-00.bin`, etc.,
preserving the archive's slot indices. Every section is decoded before writing.
`verify` checks archive bounds, token validity, output lengths and full payload
consumption; it does not compare against the original game at runtime.
Unknown compression types and malformed data fail with an error.

The C++ library interface is in `src/ghq.hpp`. Archive parsing, decompression and
the CLI are separate source files. Phangrade's `icon-maker/CMakeLists.txt` builds
this same implementation through `TOY_COMMANDER_ROOT`; no second decoder is kept
in the launcher project.

## Format recovered from the original executable

The first little-endian 32-bit word gives the first section offset. The preceding
header contains 32-bit section offsets, absent slots represented by zero, a final
file-size offset, and a trailing 16-bit word whose meaning is not yet established.
Each present section starts with:

| Field | Size |
| --- | --- |
| Decoded byte count | 4 bytes, little endian |
| Packed byte count | 4 bytes, little endian |
| Compression type | 2 bytes, little endian |
| Payload | Packed byte count |

Padding between the payload and the next section is excluded from decoding.

- Type 0 stores the bytes directly.
- Types 1 and 2 consume one flag byte for each group of up to eight tokens, least
  significant bit first. A set bit is a literal byte.
- A clear bit is a little-endian 16-bit match token. The backward distance is
  `(token >> 4) + 1`; the length is `(token & 15) + type + 1`.
- Matches copy forward from already decoded bytes, allowing overlapping repeats.
  There is no initialized circular dictionary.

These rules were recovered from European `1GUTH.BIN`, loaded at `0x8c010000`:

- Executable SHA-256:
  `cb9bdedd499c43d288a35fbd5d272e4ac05ff7d535172595d4eff47799d8f59b`.
- Decompression routine: `0x8c04c928` through `0x8c04c990`.
- GHQ loader: `0x8c04e3a2`; its call at `0x8c04e4e4` supplies the destination,
  packed source, decoded size and `type + 1` in SH-4 registers r4-r7.
- This loader treats type 0 as a direct read and rejects types other than 0, 1 and 2.

The C++ implementation rejects out-of-bounds references, token overruns and
unconsumed packed bytes rather than reproducing unchecked memory accesses on
malformed inputs.

See [DECODER_VALIDATION.md](DECODER_VALIDATION.md) for the actual source-data checks.
See [MODEL_EXPORT.md](MODEL_EXPORT.md) for model commands and review limitations.
Raw game data, extracted models, build intermediates and executable outputs are
excluded from version control.
