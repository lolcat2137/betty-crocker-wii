# Betty Crocker Cookbook — Wii native build

This repository is the first **native Wii build stage** based on the uploaded 2009-style browser prototype.

## Build it on GitHub (no local installs)

1. Create a new GitHub repository.
2. Upload the contents of this folder to the repository root (including the hidden `.github` folder).
3. Open **Actions** and allow workflows if GitHub asks.
4. Run **Build Betty Crocker Wii** using **Run workflow**, or push a commit.
5. Open the completed run and download the `BettyCrocker-Wii` artifact.
6. Extract `apps/BettyCrocker` to the SD card's `apps` folder.

The workflow uses the official `devkitpro/devkitppc` container, which includes the Wii development toolchain. No compiler needs to be installed on your Windows PC.

## What is included in this first native stage

- A real Wii `.dol` target using libogc and Wii Remote controls.
- Home menu with Cookbook, Find a Recipe, Kitchen Tools, and My Favorites.
- Wii Remote UP/DOWN/A/B navigation; HOME exits.
- Original prototype assets and local reference JSON data are preserved under `assets/` and `data/`.

## Important porting boundary

The uploaded prototype is a web app, not a self-contained HTML file: its recipe search and recipe-detail extraction call a Python server (`server.py`) which scrapes BettyCrocker.com. The Wii cannot run that Python server or its browser JavaScript. This initial `.dol` is therefore a native bootable shell and menu, **not yet the complete recipe app**. The next stages are to port the visual interface and local kitchen tools, then add a Wii-compatible online search service and favorites storage. The included `server.py` is intentionally not copied into the Wii app.
