# Engine functions not matched (match round 2026-10-15)

313 engine functions (project.json `extra_functions`): 309 matched by Haiku, 4 blocked.

| Address | Tier / insns | Status | Blocker |
|---|---|---|---|
| 8c077c30 | hard / 146 | skipped | Oracle: fewer than 16 valid vectors per set. Reads code bytes (fault: read X x52) and loops past 4096 calls. Needs hand-written inputs (TcInputs) or a bounded-loop hint. |
| 8c079c1e | hard / 268 | skipped | Oracle: fewer than 16 valid vectors per set. Every random input writes outside RAM (x744). Needs pointer inputs into a real object (TcInputs). |
| 8c0923e0 | medium / 75 | skipped | Oracle: fewer than 16 valid vectors per set. Reads code (x753) and hardware registers. Probably hardware-adjacent; check whether it belongs on the excluded (intent-only) list. |
| 8c07f4b8 | medium / 132 | failed | 3 Haiku attempts: dev 48/48, hidden 47/48. One hidden vector differs and the dev set gives no signal, so Haiku cannot see the failing case. Needs a dev vector that covers the same path (re-prepare with a new seed or TcInputs), then requeue. |
