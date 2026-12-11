# Toy Commander for Windows

An unofficial native Windows PC port of No Cliché’s 1999 Dreamcast game, built with **PortPipeline** and its Dreamcast kit (contract `2.19.0`). The executable is **32-bit x86** and uses **Direct3D 11** and **SDL3**.

**Bring your own retail European Dreamcast disc.** The source tree includes no retail disc image, game executable, extracted assets, music, movies, demo levels or saves. The port reads the original data from your local disc image at runtime.

## Playing

1. Put your European CUE and all its tracks together in the `Toy Commander` folder under this checkout. The default filename is `Toy Commander (Europe) (En,Fr,De,Es).cue`. To use a different location, set `TC_DISC` to the full path of your CUE or GDI.
2. With a build installed, run **Start Game.bat**. It starts the local executable offline. It looks in `..\play\ToyCommander` first, then `port\build\x86`. A source checkout needs a build first.
3. Settings, logs and saves live in `data` beside the selected executable. Set `TC_DATA_DIR` to use a separate folder. Back up `data\saves` before changing cards.

**Enter** starts or pauses. Use the arrow keys to navigate, **Z** to confirm, **X** to go back and **Tab** for Y. In play, use **W/S** for the triggers, **A/D** to steer and the mouse buttons to fire. The Input menu supports remapping and controller configuration.

## Native features

- **Co-op Campaign** supports 2–4 local players. Press Y at a mission briefing to open the join screen.
- **Battle** supports 16 participants in total, including up to 15 AI bots. Enable **Boss Streak** to take control of a boss during a streak. The default shortcut is both stick clicks together.
- **Hor+ widescreen** extends the horizontal view. Frame interpolation supports 144+ FPS output on capable hardware. Actual performance depends on the scene and player count.
- **Game → Game speed** offers 1%–400% for live play. The command-line option `--game-speed 37` selects an exact percentage. Fixed-clock tests and replays use normal speed.
- **Three Dream On missions** are available with your own demo disc. Dream On Volume 16 contains Christmas Mission, Summer Grand Prix and Sea, Trash and Sun. Volume 4 supplies the Christmas mission alone.

After setting `DECOMP_PIPELINE` to the kit checkout, import the optional missions from your disc images. The importer uses the retail menu data to map shared materials and textures. By default it writes to `Toy Commander\Bonus` beside the retail disc. Use `--to` to put that folder elsewhere beside your image.

```powershell
python scripts/import_bonus.py --retail "D:\Discs\Toy Commander.cue" "D:\Discs\Dream On 16.gdi"
```

With the default retail CUE in place, omit `--retail` and its value. Press **Y** on the Kitchen mission selection screen to switch between retail and imported missions. These three missions come from the demo files independently of campaign progress.

## Source and build

**100% readable-C coverage of the matched set** means all 2,731 matched functions have corresponding C source in [decomp/readable/src](decomp/readable/src). The native build selects 2,720 readable implementations and 11 translated C implementations, alongside the kit’s runtime and game-specific enhancements. This count describes the available source files. Runtime checks cover specific routes.

The build requires Python 3.12, Visual Studio 2022 with x86 C++ tools and the Windows SDK, CMake, Ninja, vcpkg and the compatible PortPipeline checkout (named DecompPipeline on disk). Configure the kit’s Visual Studio and vcpkg paths and set `DECOMP_PIPELINE` to its root. Follow the kit’s Dreamcast workspace instructions to regenerate the local disc-derived inputs, including the readable ledger, harness metadata, FSCA table and translated C. These generated inputs and the kit are separate from this repository.

From the repository root with the workspace prepared, run the following commands.

```powershell
python "$env:DECOMP_PIPELINE\tools\jobreg.py" run --why "Build Toy Commander" -- python port/tools/build.py --engine
& ".\Start Game.bat"
```

The kit builds with MSVC `/W4 /WX` and linker `/WX`. [port/game.json](port/game.json) defines the disc, engine bindings and native modules. The root CMake project builds the separate [GHQ decoder](GHQ.md) and [model exporter](MODEL_EXPORT.md).

## Testing VMU files

[tools/pack_vmu.py](tools/pack_vmu.py) creates a new 128 KiB card from paired VMI/VMS files. Give it the output path followed by a system VMI and a progress VMI, each beside its matching VMS. Use a separate directory for each test card. The tool refuses to overwrite an existing image or combine duplicate VMU filenames. It restores a missing VMS checksum in the copy and leaves the donor files unchanged.

```powershell
New-Item -ItemType Directory -Force .work\test\saves
python tools/pack_vmu.py .work\test\saves\vmu_save_A1.bin D:\Saves\system.vmi D:\Saves\progress.vmi
$env:TC_DATA_DIR = (Resolve-Path .work\test).Path
& ".\Start Game.bat" --headless --audio off --fixed-clock 1 --record off --stop-at 2500 --input START@900,START@1200,A@1500,A@1800
```

## Credits

Toy Commander and its original assets belong to their respective owners. This project is unaffiliated with No Cliché and SEGA. See [LICENSE](LICENSE) for the project code.
