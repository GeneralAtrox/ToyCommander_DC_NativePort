"""Toy Commander's port is built by the Dreamcast port kit in DecompPipeline (port/tools/build.py) from game.json.
This launcher finds the kit and runs its build for this folder, with the same arguments:

    python tools/build.py [--engine | --no-gen] [--jobs N] [--checked] [--run [--seconds N]]

The kit is found the way the port has always found the pipeline: $DECOMP_PIPELINE, else a DecompPipeline checkout
next to this repository or one level above.
"""
import os
import pathlib
import runpy
import sys

PORT = pathlib.Path(__file__).resolve().parents[1]


def marker_kit():
    """Phangrade layout: the first folder above this file holding both Base and Integrations has Tools/DecompPipeline."""
    for d in PORT.parents:
        if (d / "Base").is_dir() and (d / "Integrations").is_dir():
            return d / "Tools" / "DecompPipeline"
    return None


def kit_build():
    near = [PORT.parent.parent / "DecompPipeline", PORT.parent.parent.parent / "DecompPipeline"]
    marker = marker_kit()
    if marker:
        near.insert(0, marker)
    if os.environ.get("DECOMP_PIPELINE"):
        near.insert(0, pathlib.Path(os.environ["DECOMP_PIPELINE"]))
    for d in near:
        if (d / "port" / "tools" / "build.py").is_file():
            return d / "port" / "tools" / "build.py"
    raise SystemExit("no DecompPipeline with port/ found: set DECOMP_PIPELINE")


if __name__ == "__main__":
    build = kit_build()
    sys.argv = [str(build), "--game", str(PORT)] + sys.argv[1:]
    runpy.run_path(str(build), run_name="__main__")
