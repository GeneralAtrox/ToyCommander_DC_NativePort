# fsca_c0: brute-force search for the FSCA ROM's C0 words

This tool is a fixed, deterministic benchmark. A rewrite (for example in assembly) must reproduce its output file
byte for byte.

The SH4 `FSCA` instruction evaluates sine from a 17-word node ROM. The datapath model is the one from the Hitachi
patent US6327605 and the MIT gist by skmp:
- a truncated Booth radix-4 multiplier;
- K = 2^19 and KC = 0x648340;
- L, E and Q words that follow from formulas.

The 15 interior C0 words (nodes 1..15) follow no known rule. For each node, this tool tries every C0 within ±span of
RN(sin(mπ/32)·2^26) and reports what each of 22 error criteria would choose.

## Files

| Path | What |
|---|---|
| `tools/fsca_c0/fsca_c0.c` | The search: one self-contained C file (Win32 threads, CNG SHA-256). |
| `tools/fsca_c0/make_input.py` | Writes the input file from the hardware C0 words. |
| `fsca_c0_data/` (repo root, git-ignored) | The hardware C0 file, the input file, the output and the build. |

Hardware-derived numbers (the C0 words and the reference table) live only in the git-ignored `fsca_c0_data/`. Keep it
that way: no table data or constant lists go into tracked files.

## Input file (`fsca_c0_input.txt`)

The file holds whitespace-separated tokens in this fixed order:

| Token | What |
|---|---|
| `fsca_c0_input 1` | Format tag. |
| `K`, `KC`, `span` | One integer each. |
| `E`, `L`, `Q` | The ROM fields: 17 integers each, nodes 0..16. |
| `C0` | 17 integers: the hardware C0 words, which the search is judged against. |
| `base` | 17 integers: RN(sin(mπ/32)·2^26), the centre of each node's search. |
| `xsin` | 65536 integers: round(\|sin(2πa/65536)\|·2^34), the true sine in units of 2^-34. |
| `table` | 65536 hex words: the reference sin table as float32 bits. |
| `end` | End marker. |

The reference table is the datapath's round-to-nearest output with the hardware C0 words. That equals the hardware
sin table on every entry; hardware gives +0 at sin[0x8000]. `cos(a)` is `sin(a + 0x4000)`, so it is not stored.

To regenerate the input file (about 1 minute):

```bash
python tools/fsca_c0/make_input.py fsca_c0_data/c0_hw.txt fsca_c0_data/fsca_c0_input.txt
```

`c0_hw.txt` holds the 17 hardware C0 words as decimal integers. Baseline input SHA-256:
`185124ba21e240b8783988145c04a74ce1ab94a59cd5e006c5cd3ca064b7c884`.

## Build

Build with 64-bit MSVC 2022 (cl 19.38.33145). The build gives 0 warnings at /W4 /WX. Open an "x64 Native Tools
Command Prompt for VS 2022", or run `vcvars64.bat` from `VC\Auxiliary\Build`. Then, from the ToyCommander root:

```bat
mkdir fsca_c0_data\build
cl /nologo /O2 /W4 /WX tools\fsca_c0\fsca_c0.c /Fefsca_c0_data\build\fsca_c0.exe /Fofsca_c0_data\build\
```

## Run

```bash
fsca_c0_data/build/fsca_c0.exe fsca_c0_data/fsca_c0_input.txt fsca_c0_data/fsca_c0_out.txt
```

| Option | What |
|---|---|
| `--threads N` | Splits the search over N threads (1..64). Default 1, on the calling thread. |
| `--bench` | Timing mode: runs single-threaded `--reps` times, then with `--threads N` `--reps` times. Prints each wall time and the best. Stops with an error if any run's output differs. |
| `--reps K` | Runs per thread count in `--bench`. Default 3. |

The tool prints the input hash, the wall time of each run and the output file's SHA-256.

A run's wall time ("search") covers everything after the input is loaded:
1. the datapath R for all 65536 angles;
2. the scoring of every candidate ("scoring");
3. the picks and the 22 table checks;
4. formatting the report.

Loading the input file, hashing and writing the output are not timed.

## What is computed (the contract a rewrite must match)

**Datapath.** Each angle a belongs to a node m:
- node = ((a+512)>>10) & 63; r = node & 15; quad = node >> 4.
- m = r, or 16−r when quad is odd.

The output magnitude is |V| = C0[m] + R(a). R is the datapath with C0 = 0, before the quadrant negation (`rest_of`
in the source).

**Candidates.** Segment s = m − 1 (m = 1..15) holds 4096 angles, in ascending angle order. The candidates are
C0 = base[m] − span … base[m] + span, which is 8193 per node at span 4096.

**Outputs.** Three outputs are scored, all in units of 2^-26:

| Output | Value |
|---|---|
| `V` | v = C0 + R itself. |
| `RN` | v rounded to 24 significant bits, nearest-even. |
| `RZ` | v truncated to 24 significant bits. |

**Error.** e = 256·out − xsin, in units of 2^-34. px = floor(log2(xsin)); the float32 ulp of the true value is
2^(px−23).

**Metrics.** Each is lower-is-better; the three counts are negated:

| Metric | Score |
|---|---|
| `maxabs` | max \|e\| |
| `maxulp` | max(\|e\| << (34−px)), which is \|e\|/ulp scaled by 2^11 |
| `sse` | Σe² |
| `sumabs` | Σ\|e\| |
| `bias` | \|Σe\| |
| `ncrRN` | −#(256·out == RN24(xsin)) |
| `ncrRZ` | −#(256·out == RZ24(xsin)) |
| `nfaith` | −#(\|e\| < 2^(px−23)) |

`V` skips `ncrRN` and `ncrRZ`, which leaves 22 criteria. Every score fits in int64.

**Pick.** For each criterion and node, the pick is the lowest score; on a tie, the lowest C0. "plateau" is the number
of candidates that tie at the best score.

**Output file.**
- Line 1: `fsca_c0 1 input <input sha256> span <span>`.
- Line 2: a `#` legend.
- An `input` line: the input's own C0 words, scored.
- Then one line per criterion, in the order V, RN, RZ × the metrics above. Each line holds the criterion, `match`,
  `table`, `c0` with the 15 picks, and `plateau` with 15 counts.

`match` counts the picks equal to the input's C0 (of 15). `table` counts the sin entries equal to the reference
(of 65536), with the picks in place; nodes 0 and 16 keep the input's words. Lines end in LF.

All arithmetic is integer, and the threads write disjoint score slots. The output therefore doesn't depend on the
thread count.

## Baseline (2026-10-21)

Machine: Intel Core Ultra 9 275HX (24 logical cores), Windows 11, the MSVC build above, span 4096.

**Output SHA-256** (identical at 1, 8 and 24 threads): `fb37c79612af12c71e347cb0cd7ca9503fd618fc5886abbdcc30d66ecd78eea6`

| Threads | Wall time, full search (best of 3) | Scoring part |
|---|---|---|
| 1 | 6661 ms (runs: 6661, 7266, 7199) | 6614 ms |
| 8 | 1304 ms (runs: 1304, 1333, 1452) | 1247 ms |
| 24 | 686 ms (single run) | 638 ms |

Timing command:

```bash
fsca_c0_data/build/fsca_c0.exe fsca_c0_data/fsca_c0_input.txt fsca_c0_data/fsca_c0_out.txt --bench --threads 8 --reps 3
```

**Result.** The input line scores 15/15 and 65536/65536, so the C datapath reproduces the reference table. The best
criteria (`V`/`RN` × `maxabs`/`maxulp`) find 6 of the 15 hardware C0 words. Every plateau has size 1, except the
small ties under `V.nfaith`.

**Cross-check.** The picks match an independent numpy implementation with float scoring on all 22 × 15 values.

## Result

No error criterion reproduces the hardware C0 words. Measured against the circuit's mean-error optimum, the hardware
words sit between −1.86 and +3.27 units away, and the offset differs from node to node.
