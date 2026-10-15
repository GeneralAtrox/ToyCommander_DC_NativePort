# Toy Commander native port (phase B skeleton)

The plan is in PORT_PLAN.md. This folder holds a 32-bit x86 Windows program. It compiles the game's verified,
readable C (`../decomp/readable/src`, 2229 files, read in place) with a small platform layer, and then runs the
game's own start-up.

## Build and run

```bash
python tools/build.py --run --seconds 20
```

`build.py` does the following, with every step time-bounded:
- runs `tools/gen_port.py`, which writes `build/gen`;
- configures CMake + Ninja under the 32-bit MSVC environment into `build/x86`;
- builds at `/W4 /WX`;
- with `--run`, runs `port.exe` against the European disc image (`../Toy Commander/*.cue`; `--disc` takes any
  `.cue` or `.gdi`).

The run stops at the first call of a stub listed in `must_work.txt`, with exit code 3. Those are the functions
start-up cannot get past while they are stubs, currently the display mode enumeration. `--must-work ''` turns the
stop off. Remove a line from the list once the platform layer implements that function.

Only game-range readable files are compiled (`game_end` in project.json). The engine's readable files
(`extra_functions`) stay stubs until `tools/gen_port.py --engine` includes them. The list is written to
`build/gen/readable_files.cmake`.

The log goes to `build/run/port.log`. `build/run/port_sym.log` is the same log with host addresses named from the
linker map.

## How it works

- **Guest RAM.** `src/guest_mem.c` maps one 16 MB section at 0x8c000000 and again at its 0x0c000000 mirror.
  - A guest pointer is a host pointer.
  - Named globals are lvalues on their guest addresses (generated `game.h`).
  - The data comes from the boot file.
- **Boot file.** `src/gdi.c` reads `IP.BIN`'s boot file name and the ISO 9660 volume from the disc image. It loads
  1GUTH.BIN at 0x8c010000.
- **Calls into guest code.** `src/dispatch.c` handles calls through function pointers stored in guest memory (guest
  addresses). These fault because guest RAM is not executable. A vectored handler then resumes the call in the host
  function from the generated table: all 4173 catalog functions.
- **Stubs.** `tools/gen_port.py` writes a logging stub for every SDK and engine function:
  - a typed stub when the registry has a prototype;
  - `u32 fn_ADDR(void)` otherwise.
- **Hardware functions.** `src/hw.c` replaces the 11 named ones (HARDWARE_FUNCTIONS.md): the memory helpers work,
  the rest are stubs.
- **SH-4 helpers.** `src/sh4_rt.c` holds them. It computes the `fsca` table itself; `--check-fsca` compares it
  with the decomp's copy. It sets the game's FPSCR mode (DN=1, round toward zero) on MXCSR and the x87.
- **Float math.** `src/port_libm.c` provides the float math functions that the 32-bit CRT only has inline.

The SDK in `C:/Projects/DreamCast/SegaSDK` is a read-only reference; nothing from it is copied here.
