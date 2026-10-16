# Toy Commander: the 13 hardware functions (intent only)

These game-range functions touch hardware registers or privileged CPU state, so the behavioural checker cannot
run them (catalog tier "excluded": `hw_refs` / `sys_ops`). By decision of 2026-10-12 they are not decompiled
byte-exactly. This note records what each one is for, so that the native port can replace it. Intent was read from
the disassembly; "likely" marks a guess about which device is involved.

| Function | Size | What it does | Port replacement |
|---|---|---|---|
| 8c010000 | 32 B | Program entry: read-modify-writes a CPU control register (cache setup), then jumps to the startup code. | Not needed; the port's `main` starts the game. |
| 8c049e1c | 170 B | Waits for a device "ready" bit, then streams a buffer into a hardware data register 32 bits at a time, packing bytes, halfwords or words according to the low 2 bits of the source pointer (likely a sound or peripheral FIFO). | The matching platform call (upload to sound/peripheral layer). |
| 8c04a0f2 | 24 B | Tests a driver/hardware flag and returns 1 if it is set (busy/ready query). | Platform status query. |
| 8c04e8ce | 156 B | System start-up: masks interrupts (SR.IMASK = 15), installs handlers, initialises the hardware subsystems through a list of init calls, unmasks interrupts, sets a "running" flag. | Platform init. |
| 8c04e9e0 | 68 B | System shutdown: calls the subsystem shutdown routines, masks interrupts, then calls an exit callback if one is registered. | Platform shutdown / exit. |
| 8c04edec | 160 B | Memset with a fill byte. A zero byte tail-calls 8c04eed8. Otherwise: a byte loop down to a 32-byte boundary, then the byte replicated into a 32-byte pattern in the SH-4 store queues (0xE0000000) and flushed line by line with `pref` (plus `ocbi` on the destination), then 8c04eed8's jump-table tail for the last bytes. Nothing in the executable calls it (dead code found by checker batch 10). | `memset(p, c, n)` |
| 8c04eed8 | 170 B | Fast memset-to-zero: byte loop to a 32-byte boundary, then whole cache lines cleared with 64-bit FPU stores, prefetch (`pref`) and cache invalidate (`ocbi`), then a jump-table tail for the last bytes. | `memset(p, 0, n)` |
| 8c04efa8 | 226 B | Fast memcpy: chooses 1-, 4- or 8-byte copies by alignment; the 8-byte path uses 64-bit FPU moves (`fschg`). | `memcpy(dst, src, n)` |
| 8c04f090 | 50 B | Copies 32-byte blocks with prefetch and cache invalidate on the source (`pref`, `ocbi`), using 64-bit FPU moves. | `memcpy(dst, src, n * 32)` |
| 8c04f0c8 | 4 B | Returns the CPU debug base register (DBR). | Return 0 / remove. |
| 8c056bb8 | 276 B | Display setup: reads the configured screen width and height (filling defaults if zero), converts them to float and stores them into the renderer/video state (likely viewport and clip). | Platform renderer viewport setup. |
| 8c056e60 | 1,154 B | Larger display/renderer setup in the same style as 8c056bb8: per-frame screen dimensions converted to float, clip/viewport values written, calls into the renderer. | Platform renderer setup. |
| 8c0611f0 | 24 B | Writes back the data cache for a memory range (`ocbwb` per 32-byte line), so a DMA engine sees the data. | No-op (no CPU cache visible to a PC DMA). |

Eight of the 13 are memory or cache helpers (two memsets, two memcpy variants, a cache flush) or trivial (the program
entry, a status query, a debug-register read), and map directly to standard C or to nothing. The other five are
system start-up and shutdown, a device upload, and two display-setup functions; they belong to the platform layer
the port replaces anyway.

## Engine functions (project.json `extra_functions`)

| Function | Size | What it does | Port replacement |
|---|---|---|---|
| 8c0923e0 | 150 B | `Lib_ScreenReadPixel(f32 x, f32 y)`. Gets the frame-buffer surface (Km_GetFrameBufferSurface) and picks the front or back buffer address from two globals. It computes the pixel index from the coordinates (y converted to unsigned, times the surface's stride, plus x, through the compiler's float helpers), reads the 16-bit RGB565 pixel from video RAM at `0xa5000000 \| (buffer + index * 2)`, and returns it as ARGB8888 with alpha 0xff. | Read the pixel from the port's own frame-buffer copy, or return opaque black where the platform has none. |
| 8c075850 | 66 B | `Lib_VtxRepeatPrevTex()`. Repeats a strip vertex in the 64-byte vertex stream at r14: copies the 64 bytes at r14 - 0x80, read back through `(addr) ^ 0x6c000000` (the store-queue address turned into its cached RAM address), to r14 with 64-bit FPU moves, and advances r14 by 0x40. `ocbi` invalidates the source lines first and `pref` flushes each store queue. Tier "excluded" (`sys_ops` 2). | Copy the 64 bytes and advance r14 (TC `port/src/hw.c`); the cache and store-queue operations have no host counterpart. |

8c0923e0 is tier "excluded" since batch 29 (live catalog re-run 2026-10-15 22:20): the catalog's hardware check now follows a hardware base OR-ed with an
offset (`or` kept like `add`). It reads video RAM, which the checker's guest memory does not have, so no vector can
run it (753 of 768 tries read outside RAM and 15 read hardware registers).
