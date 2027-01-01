# Dinomod Enhanced

Dinomod Enhanced provides an extensive set of fan-made patches with the goal of making the December 2000 prototype of Dinosaur Planet playable from start to finish while fixing up the game along the way.

**All patches included were created for fun, for free, with a strict no-AI policy.**

## History
Since Dinosaur Planet is an unfinished game it is unfortunately very buggy and not very playable out of the box. Without patches, you can only play up to act one of Cape Claw at the start of the game before you start encountering unavoidable crashes and progression blockers. Despite the game breaking so early in the story, the ROM actually contains the majority of the game!

Ever since the prototype ROM was released back in 2021, various members of the community have made efforts to resolve these issues and bring the game back to life. These patches have gone by a few different names over the years but Dinomod Enhanced is the current continuation of this work.

## Custom Assets
This mod includes custom fan-made assets to fill in some areas of the game that are missing. While these additions do take some creative liberties, it is a priority to try and replicate what Rare could have ended up with to the best of our knowledge.

------

**Contributors:** Banjeoin, jeebs2kx, LaminGaming, MusicalProgrammer, rustyspottedcat, Shinx121, nuggs

For more information about Dinomod Enhanced, visit:
- [www.dinosaurpla.net (the Dinosaur Planet Fansite)](http://www.dinosaurpla.net/)
- [The Dinosaur Planet Community Discord](https://discord.gg/yPDYXzYFb4)

## Building

### Assets
1. Place an unmodified Dinosaur Planet ROM into the root of this repository as `baserom.z64` (MD5: `49f7bb346ade39d1915c22e090ffd748`).
2. Install `xdelta3`.
    - For Windows users, place `xdelta3.exe` into the root of this repository.
    - For Linux users, `xdelta3` must be on your `PATH`.
3. Install Python dependencies.
    - (optional) Create a virtual environment: `python -m venv .venv`
    - Install: `pip install -r requirements.txt`
4. Extract vanilla assets from ROM.
    - `python tools/extract.py`
5. Build patched assets.
    - `python tools/build_assets.py`
6. The directory `dinomod_enhanced/assets` will now contain all patched asset files.

### Mod
Patched assets [must be built first](#assets)!

See [BUILDING.md](BUILDING.md) for instructions on compiling the recomp mod.

## Extracting Dinomod (WIP)
The dinomod ROM can be extracted and diff'd by running the following:

```
mkdir dinomod
python tools/extract.py --extract dinomod/extract --bin dinomod/bin --rom Dinosaur_Planet_2025-01-01\ Cosmetic\ Text\ \(Nightly\).z64
python tools/diff.py
```

The directory `dinomod` will contain the extracted FST binaries as well as the individual extracted files just like the vanilla assets under `extract`.
After running `diff.py`, the directory `diff` will contain individual asset files that changed from vanilla to dinomod.
