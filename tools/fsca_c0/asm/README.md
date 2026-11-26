# fsca_c0 fast kernels: hand-written assembly vs C

`fsca_c0_fast.c` is `../fsca_c0.c` with its scoring kernel (`score_cand`) swapped for a vectorised one. Everything
else stays the same: input, datapath, picks, report and timing. The output file must therefore hash the same as the
baseline (`fb37c796…`).

| Build | Kernel |
|---|---|
| `fsca_c0_asm.exe` | `fsca_kernel.asm`: hand-written x64 AVX2 (MASM). |
| `fsca_c0_simd.exe` | `score_simd` in `fsca_c0_fast.c`: the same algorithm in C with AVX2 intrinsics, op for op. |

## The algorithm

It handles 8 angles per step, in 32-bit lanes:
- `e = 256*o - (x mod 2^32)` is exact while `|e| < 2^22`.
- `ilog2` for the 24-bit rounding comes from the float exponent of `o & ~0xff`.
- MAXULP is a float max, which is exact because `|e| < 2^24`.
- The two NCR checks become `e == RN24(x) - x` and `e == RZ24(x) - x`.
- Faithfulness is `|e| < 2^(px-23)`.

Each candidate takes three passes, one per output, so the 8 accumulators and the temporaries fit in 16 ymm
registers. `precompute_seg` checks every bound the 32-bit lanes rely on, and stops with an error if the input breaks
one.

## Checks

`--verify` reruns every (node, candidate) through `score_cand`. All 2,949,480 scores must be equal, not just the
report. Both kernels pass, and both give output SHA-256 `fb37c79612af12c71e347cb0cd7ca9503fd618fc5886abbdcc30d66ecd78eea6`.

## Build

From the ToyCommander root, in an x64 Native Tools prompt (MSVC 2022):

```bat
ml64 /nologo /c /Fofsca_c0_data\build\fsca_kernel.obj tools\fsca_c0\asm\fsca_kernel.asm
cl /nologo /O2 /W4 /WX /arch:AVX2 /DKERNEL_ASM tools\fsca_c0\asm\fsca_c0_fast.c fsca_c0_data\build\fsca_kernel.obj /Fefsca_c0_data\build\fsca_c0_asm.exe /Fofsca_c0_data\build\fast_asm.obj
cl /nologo /O2 /W4 /WX /arch:AVX2 tools\fsca_c0\asm\fsca_c0_fast.c /Fefsca_c0_data\build\fsca_c0_simd.exe /Fofsca_c0_data\build\fast_simd.obj
```

Run either one the same way as the baseline, adding `--verify` for the score-by-score check.

## Race, 2026-10-21

The race ran on a Core Ultra 9 275HX while Spawn's batch was running. It used 3 interleaved rounds of `--bench --reps 3`
and kept the best time. The times cover the full search: precompute, scoring, picks and report.

| Build | 1 thread | 8 threads |
|---|---|---|
| Baseline C (`/O2`) | 5014 ms | 861 ms |
| Baseline C (`/O2 /arch:AVX2`) | 4437 ms | 790 ms |
| C intrinsics (`score_simd`) | 433 ms | 107 ms |
| Hand-written assembly | 423 ms | 105 ms |

At 8 threads, about 35 ms of each fast run is the scalar precompute and report, which neither kernel touches.
