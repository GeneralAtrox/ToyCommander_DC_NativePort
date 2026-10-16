# Goal (set 2026-10-16 by the user)

Close out Toy Commander's decomp and publish it, then start the native port (phase C). The user: "This is me
wanting to start the port myself. This goal will be it." It replaces the 2026-10-11 goal's "stop before the port
phase".

## Part 1: finish and publish

1. Let the running TC re-stamp finish. If it stops on a chunk timeout or the 3 h cap, restart it (it resumes).
   Done when `reprepare_stale --stamps` reports 0 left and 0 raw C failing.
2. Final audit: `tools/bounded.py 14400 python tools/final_audit.py --project <TC>/decomp --recount`.
   Accept PASS, or INCOMPLETE where the only non-PASS check is "extras" listing 8c077c30 (documented blocker).
   Anything else: stop, fix through the pipeline (stage, gate, deploy), and re-run the audit.
3. Ready check:
   - DecompPipeline tests pass, and the no-machine-paths test passes;
   - `git status` reviewed in both repos: no disc data, Sega SDK material, Ghidra projects, packets, harnesses,
     vectors or backups;
   - TC's allow-list `.gitignore` admits the new files that belong.
4. Update PROGRESS.md with the re-stamp, the audit and the follow-ups; archive older entries if it passes 400 lines.
5. Commit all uncommitted work in DecompPipeline and ToyCommander as logical commits. Push both to origin master
   (private).

## Part 2: native port, phase C (PORT_PLAN.md: boot to the main loop)

Start: phase B's skeleton builds, loads 1GUTH.BIN from the disc, and stops at the first must-work stub
(Lib_DisplayDriverEnum).

6. Build with the engine's readable C compiled in (`tools/build.py --engine`): zero warnings at `/W4 /WX`.
7. Work through the must-work stubs in start-up order. Each becomes either:
   - real code: engine readable C, or a platform-layer implementation of the SDK API (sy* timers/RTC/heap/config,
     gdFs* reading the GDI tracks at run time, pd* input stubbed, display driver/mode enumeration); or
   - a logging stub shown to be harmless.

   Add each stub to `must_work.txt` as it is reached.
8. Done when `port.exe --seconds 60` runs the main loop's frames, scenes load from the disc, no must-work stub is
   hit, nothing crashes, and the build has zero warnings. No picture yet (that is phase D).

## Rules

- 32-bit only. D3D11 and SDL3 are decided, but not needed before phases D and E.
- Sega SDK: read the docs, headers and source as reference; never copy. Lodoss: MIT code is reusable with its
  notice. Flycast (GPL): reference only. DCMoHo: read only.
- Never hand-edit verified readable or matched C. A change the port needs in game or engine code goes through
  names, design or the pipeline, then re-verify. Platform-layer code is new source.
- Max 400 lines per file; zero warnings; bound every command (bounded.py, taskkill /T); always run the port with
  `--seconds`.
- Port work: the coordinating session; at most 1 Opus subagent at a time. Haiku: cap 48; probe usage first; stop
  at 99% weekly or 80% of the 5-hour window.
- Commit locally at each milestone, with a PROGRESS entry; push at the end.
- Stop and report on any of these:
  - a decision PORT_PLAN section 5 doesn't cover;
  - a repeating failure class;
  - usage limits;
  - anything that needs the user (disc, accounts, a reboot).
