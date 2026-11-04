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

**Columns "Player ops" and "Ends"** are the static scan's: ops with a constant player number (all 0, so the script
follows player 1), and end-scene ops with a constant text where it found one.

| Mission | Scene | Mode | Vehicles (entity: kind; * the start one, locked: the script unlocks it) | Boss (health) | Player ops | Ends (success: text) |
|---|---|---|---|---|---|---|
| 1,1 | training | copies | 224: kind11*, 215: kind12 locked, 133: ground locked |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 1,2 | aire1bouillir | pick | 212: kind11*, 138: ground |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 1,3 | wild_race | race-copies | 119: kind11* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 1,4 | Uboat | copies | 196: kind11* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 1,5 | DestroyBridge | pick | 235: kind11*, 236: ground |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 1,6 | alertealerte | pick | 206: kind11*, 374: ground |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 1,7 | aire1Boss | copies | 161: ground* | 135 (10000, the only other unit) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 2,1 | area02gentilsVSmechants | copies | 148: ground* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 2,2 | gp | race-copies | 221: ground* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 2,3 | aire2savepriso | copies | 266: ground* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 2,4 | EteindreBougies | copies | 188: kind12* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 2,5 | Godzilla | pick | 407: ground*, 406: kind12 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 2,6 | MaisonPoupee2 | copies | 71: ground* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 2,7 | aire2Boss | copies | 80: kind12* | not a unit of kinds 10..12: still to find | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 3,1 | pipi | copies | 278: ground* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 3,2 | aire3_odeur | copies | 222: ground* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 3,3 | Patrouille_france | copies | 221: kind11* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 3,4 | FireFire2 | pick | 205: ground*, 206: kind12 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 3,5 | grocs | copies | 220: kind11* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 3,6 | gokiburi | copies | 261: ground*, 262: kind12 locked |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 3,7 | aire3Boss | copies | 211: ground* | 205 (10000, the only other unit) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 4,1 | planeracing | race-copies | 37: kind11*, 187: kind11 locked, 188: kind11 locked, 196: kind11 locked |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 4,2 | Runaway_train | copies | 204: kind11* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 4,3 | backdraft | copies | 90: kind11* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 4,4 | 12salopards | copies | 81: ground* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 4,5 | portlabeur | pick | 143: kind11*, 251: kind11, 252: kind11, 253: kind11 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 4,6 | Convoi | pick | 174: ground*, 175: kind11 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 4,7 | aire4Boss | copies | 73: kind11* | 67 (10000, the only other unit) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 5,1 | gravity_racing | race-copies | 55: ground* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 5,2 | Xfiles | copies | 66: ground* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 5,3 | pirate | pick | 77: ground*, 212: kind12 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 5,4 | eagle_dar | pick | 168: ground*, 128: ground, 180: kind11 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 5,5 | liberator | pick | 157: ground*, 201: kind12 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 5,6 | Xfiles_second_season | pick | 103: ground*, 116: kind12 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 5,7 | aire5Boss | copies | 126: kind11* | 112 (10000, the only other unit) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 6,1 | helico_race | race-copies | 218: kind11 locked, 219: kind12*, 220: kind11 locked, 221: kind11 locked |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 6,2 | HurryUp | copies | 251: ground* |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 6,3 | madguth | copies | 192: ground*, 199: kind11 locked |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 6,4 | holdup | pick | 220: ground*, 343: ground |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 6,5 | Lapd | copies | 213: ground* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 6,6 | oungawa | pick | 50: kind11*, 178: kind11 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 6,7 | aire6Boss | copies | 53: kind12* | 189, 193 (10000, the most health) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 7,1 | racing_aero | race-copies | 85: kind11*, 245: kind11 locked, 247: kind11 locked, 253: kind11 locked |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 7,2 | combat_aero | copies | 221: kind11* |  | followed(0), has_input(0), stamp118(0), stamp11c(0) |  |
| 7,3 | space | pick | 221: kind12 locked, 271: kind11*, 228: kind12 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) | 1: Press START button |
| 7,4 | bombardement | pick | 385: kind11*, 216: kind11, 375: kind11, 384: kind11 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 7,5 | milo | pick | 202: ground*, 203: ground, 305: ground |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 7,6 | space_revenge | pick | 308: kind11*, 226: kind12 |  | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 7,7 | aire7Boss | copies | 204: kind11* | 193 (20000, the only other unit) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
| 8,1 | aire08Boss | copies | 117: ground* locked, 118: ground locked, 120: ground locked, 121: kind11 locked, 122: ground locked, 123: kind12 locked, 124: kind11 locked | 112 (100000, the most health) | followed(0), has_input(0), has_input(1), stamp118(0), stamp11c(0) |  |
