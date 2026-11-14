# Co-op campaign: the per-mission table

The table the co-op hooks (`src/coop.c`) work from, made by `tools/coop_table.py`; the data is
`port/coop_missions.json`. Design: `docs/IDEA_VAULT.md`, "Co-op campaign".

**How it was made (2026-11-04).** The scene archives' headers (read from the disc on laptop2, nothing kept) name each
mission and race, but every unit of kinds 10..12 is marked as a player's there, because the start scripts decide which
ones the player gets. So the vehicles and bosses come from the co-op probe instead: the probe build (`--coop-probe 1`,
game 62e2ba6 on kit 6eff5524) ran each mission headless on the fixed clock, by `tests/mission1.script`'s new-game path
with `--start-scene G,N`, to vertical blank 10200, and logged the player's viewport list and every other unit of kinds
10..12 once `Level_Begin` had run. All 50 missions reached the level.

**Modes:**
- **pick** (17 missions): two or more vehicles are driveable at the start. Players pick different ones; a player beyond
  them gets a copy of player 1's, sharing its pool.
- **copies** (27): one vehicle at the start. Every player gets a copy of it; all copies share one pool of health, fuel
  and ammo, and player 1's copy is the one the script follows.
- **race-copies** (6): races. Copies as above; the script times player 1's copy.
- **locked** vehicles are in the player's list but the script unlocks them later (`Entity_SetValue150`); once
  unlocked they are switchable (X) like any other, by one player at a time. Missions with some: 1,1, 3,6, 4,1, 6,1,
  6,3, 7,1, 7,3, 8,1 (all of 8,1's start locked).

**Bosses** (number 7 in each area, and 8,1): the other unit with the most health at the start, whose health is
scaled by `1 + 0.5 * (players - 1)`. 6,7 has two units at the same health (both are scaled). 2,7's boss is not a unit
of kinds 10..12, so it is still to find.

**Bonus levels** (the demo discs' levels, `src/bonus_levels.c`): keyed by file in `src/coop.c` (`k_bonusCoop`), not in
the generated table, since each plays in a retail mission's slot with units of its own. Probe (`--coop-probe 1`, live
f29a6991, 2026-11-14, Y on the Kitchen's level select then the entry): NOEL2 (1,1) pick, 418: car*, 337: helicopter,
417: plane; GPSUMMER (2,2) race-copies, 219: car* (329, 344, 345 are the rivals); BEACHBOY (7,2) pick, 222: car*,
201: plane (202, a plane of team 8, is not the player's).

**Columns "Player ops" and "Ends"** are the static scan's: ops with a constant player number (all 0, so the script
follows player 1), and end-scene ops with a constant text where it found one.

| Mission | Scene | Mode | Vehicles (entity: kind; * the start one, locked: the script unlocks it) | Boss (health) | Player ops | Ends (success: text) |
|---|---|---|---|---|---|---|
| 1,1 | training | copies | 224: plane*, 215: helicopter locked, 133: car locked |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 1,2 | aire1bouillir | pick | 212: plane*, 138: car |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 1,3 | wild_race | race-copies | 119: plane* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 1,4 | Uboat | copies | 196: plane* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 1,5 | DestroyBridge | pick | 235: plane*, 236: car |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 1,6 | alertealerte | pick | 206: plane*, 374: car |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 1,7 | aire1Boss | copies | 161: car* | 135 (10000, the only other unit) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 2,1 | area02gentilsVSmechants | copies | 148: car* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 2,2 | gp | race-copies | 221: car* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 2,3 | aire2savepriso | copies | 266: car* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 2,4 | EteindreBougies | copies | 188: helicopter* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 2,5 | Godzilla | pick | 407: car*, 406: helicopter |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 2,6 | MaisonPoupee2 | copies | 71: car* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 2,7 | aire2Boss | copies | 80: helicopter* | not a unit of kinds 10..12: still to find | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 3,1 | pipi | copies | 278: car* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 3,2 | aire3_odeur | copies | 222: car* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 3,3 | Patrouille_france | copies | 221: plane* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 3,4 | FireFire2 | pick | 205: car*, 206: helicopter |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 3,5 | grocs | copies | 220: plane* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 3,6 | gokiburi | copies | 261: car*, 262: helicopter locked |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 3,7 | aire3Boss | copies | 211: car* | 205 (10000, the only other unit) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 4,1 | planeracing | race-copies | 37: plane*, 187: plane locked, 188: plane locked, 196: plane locked |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 4,2 | Runaway_train | copies | 204: plane* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 4,3 | backdraft | copies | 90: plane* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 4,4 | 12salopards | copies | 81: car* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 4,5 | portlabeur | pick | 143: plane*, 251: plane, 252: plane, 253: plane |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 4,6 | Convoi | pick | 174: car*, 175: plane |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 4,7 | aire4Boss | copies | 73: plane* | 67 (10000, the only other unit) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 5,1 | gravity_racing | race-copies | 55: car* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 5,2 | Xfiles | copies | 66: car* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 5,3 | pirate | pick | 77: car*, 212: helicopter |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 5,4 | eagle_dar | pick | 168: car*, 128: car, 180: plane |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 5,5 | liberator | pick | 157: car*, 201: helicopter |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 5,6 | Xfiles_second_season | pick | 103: car*, 116: helicopter |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 5,7 | aire5Boss | copies | 126: plane* | 112 (10000, the only other unit) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 6,1 | helico_race | race-copies | 218: plane locked, 219: helicopter*, 220: plane locked, 221: plane locked |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 6,2 | HurryUp | copies | 251: car* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 6,3 | madguth | copies | 192: car*, 199: plane locked |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 6,4 | holdup | pick | 220: car*, 343: car |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 6,5 | Lapd | copies | 213: car* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 6,6 | oungawa | pick | 50: plane*, 178: plane |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 6,7 | aire6Boss | copies | 53: helicopter* | 189, 193 (10000, the most health) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 7,1 | racing_aero | race-copies | 85: plane*, 245: plane locked, 247: plane locked, 253: plane locked |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 7,2 | combat_aero | copies | 221: plane* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 7,3 | space | pick | 221: helicopter locked, 271: plane*, 228: helicopter |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 7,4 | bombardement | pick | 385: plane*, 216: plane, 375: plane, 384: plane |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 7,5 | milo | pick | 202: car*, 203: car, 305: car |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 7,6 | space_revenge | pick | 308: plane*, 226: helicopter |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 7,7 | aire7Boss | copies | 204: plane* | 193 (20000, the only other unit) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 8,1 | aire08Boss | copies | 117: car* locked, 118: car locked, 120: car locked, 121: plane locked, 122: car locked, 123: helicopter locked, 124: plane locked | 112 (100000, the most health) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |