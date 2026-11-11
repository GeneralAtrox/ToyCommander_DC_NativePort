# Helicopter rotor check of the per-part in-between frames (2026-11-11, MAGNUS)

Verdict: **rotors wrong: a helicopter is not smoothed.** Nothing folds, shrinks or tears, but the player's whole
helicopter (body and rotor) is drawn where the latest tick drew it in 93% of ticks, while the scenery around it is
blended. It steps at the tick rate, as with holding.

## What was tested
- Kit `d3dbbbbe` (branch `tc-own-thread`: `74d05b7e` plus one commit made on 10 Nov 00:09, "a part still drawn but clipped
  past any map counts as kept"). MAGNUS's `pparts` build is this commit; there is no `74d05b7e` build there. At
  `74d05b7e` the helicopter battle held 118 of 124 scenes whole (the earlier session's note in that commit).
- Game `daf8237` (branch `tc-parts`). Live build for comparison: `plive` = game `aba892a` on kit `136b8c10`.
- Route (`battleheli` in `own_proof_magnus.py`): battle, 2 players, both step the vehicle choice back from 0 to 26
  (choices 24-26 are helicopters, kind 12; `battle-ai/FINDINGS.md`), 4 bots. Recording: `battleheli.ptrec` (8,700 blanks).
- Diagnostic kit branch `tc-diag-rotor` (not to land): `--interp-parts-log rotor` logs each vehicle part's pairing and
  its moving vertices against the real frame between.

## Numbers
- Tick frames, live against the fix, helicopter battle to blank 8,701: 6,206 frames, 0 differ, sound the same.
- Plant (`--aspect 16:9` on the new build, to 5,400): caught, exit 4.
- Picture error, in-between against the real frame between, frames 5,140-5,395 (127 frames, 2 held):
  median 0.78 against 2.08 holding; p95 16.01 against 15.22 holding; worst 27.69 against 24.95; in-between worse than
  holding in 20 frames (1 in the plane battle).
- Player 1's helicopter (one part, 259-518 vertices, another count nearly every tick), 1,019 ticks one tick apart:
  drawn as the tick drew it 93%, blended by a fitted map 6%, vertex by vertex under 1%.
  When blended, its moving vertices keep their size: 0.988-0.998 of the two ticks' mean (no shrinking or folding).
- A plane in the same battle (102-179 vertices): blended vertex by vertex 95%; its moving vertices' error median 0.29,
  p95 0.73 px against 16.59 and 39.69 holding; size 0.998-1.000 of the real frame's.

## Cause
`game.json` `part_draw` has `"part": "object"`, and nested draws fold into the outer one, so a vehicle with its rotor is
one part. A helicopter's vertex count changes from tick to tick (planes keep theirs), so it can't pair vertex by vertex
and goes to the fitted map (`pvr_parts_map_part`, `port/pvr/pvr_parts_fit.c`). `rigid()` accepts a map only when 9 in 10
of the matched vertices are within 2 px of it. The rotor's vertices (74-113 of about 435) move against the body, so the
map is refused and the part is drawn as the tick drew it.

## Not done
- No fix. A candidate: for the map path only, fit, drop the vertices over 2 px, refit on the rest when they are a
  clear majority, and carry every vertex by that map (the rotor rides with the body in the tick's blade position).
  It needs the truth check again on all four recordings.
- The 20 frames worse than holding were not all traced; frame 5,240 is a view change with a brightness change.
- ASan and the kit tests were reported for `74d05b7e`, not `d3dbbbbe`.
