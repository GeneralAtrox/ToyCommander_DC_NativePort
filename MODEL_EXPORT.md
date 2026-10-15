# Original model export

The C++ `toy_model` tool reads GHQ directly, decompresses it using `toy_ghq_core`,
parses original model records and exports OBJ/MTL plus decoded PNG textures.
Texture decoding reuses Lodoss' existing C++ PowerVR decoder. Python is used only
to render review pictures from the exported OBJ files; it is not the extractor.

## Reviewed model: toy airliner

The first complete review asset is the airliner at object index 10 in MENU.GHQ,
section 4. "Airliner" is a descriptive label assigned during this investigation,
not a recovered asset filename. Its original livery includes the marking A400.

- 513 source positions and 273 source normals.
- 303 source primitives, expanded to 872 triangles.
- Nine texture groups, referencing shared textures 64 through 72 (zero-based).
- All groups use original material ID `0x40000007` (shared material index 6).
- Every source position, normal and UV reference is in bounds; the object record
  is consumed exactly. All nine PVR textures decoded successfully.
- Original object coordinates and normals are retained. Source clockwise face
  order is reversed for conventional OBJ winding. OBJ V coordinates are flipped
  for compatibility with the saved texture images.

Files are under `artifacts/icon-model/Airliner`: `object-010.obj`,
`object-010.mtl`, nine PNG textures, `source.json`, `models.tsv` and `review.png`.
Keep the OBJ, MTL and PNG files together when importing into a 3D application.

## Repeatable commands

```powershell
Set-Location <this repository>
.\scripts\build.ps1 -Models
.\dist\toy_model.exe .\artifacts\icon-source\MENU.GHQ .\artifacts\icon-source\MENU.GHQ C:\GameAssets\ToyCommanderAirliner 10
$env:TOY_RENDERER = '<path to render_app_icon.py>'
python .\tools\render_model.py C:\GameAssets\ToyCommanderAirliner\object-010.obj C:\GameAssets\ToyCommanderAirliner\review.png
```

The exporter requires a new output directory. The two input paths are the scene
bank and shared menu/system bank; this object belongs to the shared bank itself.
Model builds require the existing Lodoss libraries at `C:/Projects/Lodoss`.
The build copies `toy_model.exe` and its required `z.dll` into `dist`.

## Green jeep with mounted machine gun

The requested open-top green jeep is **MENU.GHQ object 17**, not the armed pickup
at object 13. Its export and front/rear/neutral review are under
`artifacts/icon-model/Jeep`.

- 364 source positions, 243 normals and 310 source primitives.
- 646 triangles, three material groups, one original texture (shared index 100).
- Eleven original model nodes assemble the body, wheels, windshield and gun.
- The textured groups use shared material 6; the brown seats use shared material
  31 with original diffuse colour `(0.4, 0.2, 0)`.

Export with the same command above using object index `17` and a new destination.
Import `object-017.obj` with its MTL and both `system-100.png` and
`system-100-mirror-uv.png` in the same directory.

### Jeep texture-addressing correction

The earlier preview incorrectly used ordinary repeat for every group. Negative
wheel U coordinates such as `-0.95656687` consequently sampled the grille at
U `0.04343313`, instead of the tyre at mirrored U `0.95656687`. The same problem
affected the bonnet and body. The corrected jeep preview uses mirrored repeat
for group `0x181` and clamp for group `0x61`.

The current GHQ flag interpretation is clamp U/V `0x40`/`0x20` and mirror U/V
`0x100`/`0x80`, with clamp taking precedence. This interpretation is inferred
from the asset UVs and reviewed mapping; the complete GHQ-to-hardware flag
conversion has not yet been traced. The original header builder at
`0x8c08cdec` was inspected: its context mirror field at +80 supplies TSP bits
17–18 and its clamp field at +76 supplies bits 15–16. That establishes the
hardware fields, but does not independently prove the GHQ bit assignments.
Single-axis modes have not received the jeep's visual validation.

The C++ exporter retains the original 128x64 PNG and writes a 256x128 reflected
atlas for the mirrored group. Each original texel is copied without repainting
or resampling. Halving both UV axes lets ordinary OBJ repeat reproduce mirrored
addressing across triangle interiors and seams. Folding UVs at individual
vertices would not preserve interpolation across mirror boundaries.

Both-axis clamp is represented with standard MTL `-clamp on`. The review
renderer also reads the per-axis `toy_clamp` comment; generic OBJ importers do
not support that comment and may require manual setup for mixed-axis modes.
The jeep uses only both-axis modes. Its 646 faces, 1,938 exported positions and
1,938 exported normals are unchanged, and the original PNG is byte-identical.
The other-vehicles overview and airliner preview predate this addressing fix.

Other identified shared objects include tank 16, military truck 18, green biplane
19, red triplane 32, race car 34, police car 35, camper van 36, taxi 37, fighter jet
41, helicopter 55 and bus 63. `artifacts/icon-model/other-vehicles.png` previews
eight of these with original textures and neutral tint for identification.
These are descriptive labels, not recovered source names. The shared bank has
79 records; 65 exported in the initial scan. Fourteen referenced unresolved
dynamic textures, so the scan is not a claim that every model is fully supported.

### Rest-pose node assembly

The first raw export left articulated parts at their local origins. The C++
reader now assembles original parent-relative translations from the 36-byte
node records at object offsets 24/28. Each record supplies parent index at +4,
translation at +8, vertex count at +20 and normal count at +24. Node ranges
partition the geometry arrays in order; their totals must cover both arrays
exactly. Parents must precede children, and unresolved node flags are rejected.
Translations accumulate along the original hierarchy. No part positions were
hand-tuned. Normals are unchanged by these translations. Animated steering,
wheel rotation and gun aiming are outside this static rest-pose export.

## Recovered structure

The original group iterator at `0x8c080dd8` uses the object primitive count and
polygon offset at object offsets 48 and 52. Its next-group routine at `0x8c080e02`
advances over triangle, quad and strip arrays using the UV flag and counts.
The object has indexed positions and normals at offsets 32/36 and 40/44.

A polygon group has a 20-byte header: material ID, texture ID, flags, triangle
count, quad count, strip count and one additional 32-bit value. Primitive corner
records are pairs of 16-bit position/normal indices. When flag bit 0 is set,
float UV pairs follow the complete corner-index array. Quads use strip order.
Variable strips start with a 16-bit corner count and a second word (zero in the
reviewed model). The exporter rejects unresolved nonzero strip header words.

Material and texture reference functions at `0x8c040f16` and `0x8c040e98` resolve
one-based indices and the `0x40000000` bank bit. Materials are 52-byte records
in section 3; section 1 is an indexed bank of PVR images. The export preserves
original material words, texture IDs and polygon flags in MTL comments.

## What this preview establishes, and what remains unverified

The training bank's 197 model records parsed with valid indices and complete
record consumption. The selected shared airliner also parsed completely, and
its original livery maps coherently across the fuselage, wings, engines and tail.
The neutral view uses the same geometry with diagnostic lighting and a plain
material. Lighting in both review views is for inspection, not a game replay.

The selected material has flags zero and unused zero diffuse colour. Its OBJ
adaptation uses white diffuse tint so the original texture is visible. This is
a conventional interchange material, not a recreation of the game's full shader.
Alpha blending, environment mapping, animation and runtime scene transforms
have not been validated. Sampler handling has the qualification described in
the jeep correction above. Other material modes are preserved as raw
words and approximate MTL fields; they should not be treated as engine parity.
Dynamic texture IDs carrying `0x20000000` are not resolved by this exporter.

871 of the airliner's 872 exported faces agree with the averaged source normal
direction. One disagrees; neither its geometry nor its original normals were
silently changed to force agreement. That local discrepancy remains unqualified.

Temporary builds, broad object contact sheets, Ghidra databases and intermediate
decoded sections are removed after review. Only the selected model, its preview,
source metadata and deliverable tools are retained.
