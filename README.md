# YAMche

<img src="assets/YAMche-icon.png" alt="YAMche crest: gold shield with a sapphire, sword and staff" width="120">

A standalone, unofficial Windows save editor for [OpenYAMM](https://github.com/pjasicek/openyamm) 3.30 (save format 243), inspired by classic Might and Magic character editors.

## Download

**[Download YAMche 2.5 for Windows (ZIP)](https://github.com/bapho1337/YAMche/raw/refs/heads/main/downloads/YAMche-2.5-win64.zip)**

[Portable EXE](https://github.com/bapho1337/YAMche/raw/refs/heads/main/downloads/YAMche.exe) · [Standalone Windows icon](assets/YAMche.ico) · [SHA-256 checksums](downloads/SHA256SUMS.txt) · [Source](src/) · [Changelog](CHANGELOG.md)

64-bit Windows. No installation, administrator permissions, Python, browser, or extra runtime required for the compiled editor.

### Quick start

1. Make a manual save in OpenYAMM 3.30 and close the game.
2. Extract the ZIP and run `YAMche.exe`.
3. If the game is not found automatically, choose the OpenYAMM folder containing `saves`. YAMche remembers this choice locally.
4. Choose a save and party member. Edit the attributes, skills, spells, conditions, equipment or inventory.
5. Click **Save edited copy** to create a new `-edited-N.oysav` save, or **Overwrite current save...** to replace the selected file after an explicit confirmation. Launch the game and load the saved file.

Both save options create an exact original backup in `YAMMEditor/Backups`. Overwrite warns that the selected file is permanently replaced and defaults to No. It refuses to overwrite a save whose on-disk bytes no longer match the loaded save, verifies the backup and staged file, then performs a same-directory replacement. Always close the game first. To restore a backup manually, copy its contents back to the original save filename after closing the game and editor.

## Features

- Party gold, food, bank gold, and character attributes, experience, HP, spell points and resistances.
- Skill level and mastery dropdowns; **Max ALL skills** learns all 57 catalog skills and sets them (and existing saved custom skills) to exactly level 64 / Grandmaster.
- Spell-learning checkboxes; **Learn ALL spells** adds every catalog spell across every page, including spells read from installed tables, while preserving existing spells.
- Interactive 14 × 9 inventory grid with real item artwork, highlighted selection, item search with thumbnail rows, a larger item preview, individual placement, automatic fitting, movement and removal.
- Item definitions, artwork and icon dimensions read from installed game assets and supported content mod tables. Search by name or ID; a manual ID option is included for missing definitions.
- Existing item quantities, charges, enchantments, identification and repair.
- Artifact, relic, special and quest items; MAW gear rarity and legendary affix editing for eligible ruleset saves.
- Original retro-fantasy desktop icon embedded in the executable and included as a standalone ICO.
- Local, offline operation. No accounts, uploads, telemetry or game asset downloads.

The editor reads data from your own installed game. It does not include the original Might and Magic game, artwork, audio, proprietary imported item tables, or mods. Installed item/spell catalog coverage depends on which local asset archives and tables can be read.

## Compatibility and precautions

This is a **preview build**, targeted specifically at OpenYAMM 3.30, `.oysav` format version 243. Other versions are rejected to avoid corruption. Tests use synthetic saves and local data; the Windows executable has been structurally validated but has not yet been exercised on a real Windows installation by the developer. Keep your original saves.

- The inventory grid uses local item artwork fitted to each item’s actual occupied rectangle. The catalog shows thumbnails and a larger preview. Art is decoded on demand from installed PNG, BMP and supported DDS files (loose files or ZIP archives), with a bounded cache. Unsupported or missing images fall back to numeric IDs in the grid; the catalog retains item names. If a footprint cannot be verified, the editor asks you to confirm the width and height.
- Skill levels are strictly capped at 64 to avoid the reported game issues with the old 1,000 preset. Older saves with higher levels can still be opened. **Repair skills >64 (all characters)** reduces only excessive levels after confirmation, preserving mastery and lower levels; both save options require repairing over-limit skills first. The Max ALL skills and Learn ALL spells buttons otherwise affect only the selected character. Class, spell and world restrictions remain in the game. Added quest items do not change quest flags or trigger quest events.
- MAW rarity and legendary affixes require saved MAW ruleset data. Mod/world items require the relevant content to be installed and enabled. Unknown manual IDs may be removed by the game.
- The native executable is unsigned. Review the source, verify the SHA-256 checksum, and only run binaries you trust. Windows may display a warning for unsigned downloads.
- If the editor cannot find a table, item names may be unavailable; use known game IDs, or report the installed asset layout so the reader can be improved.

## Build from source

From a Linux x86-64 system with Python 3, GCC and GNU binutils installed:

```sh
python3 src/build_pe.py
python3 tests/run_tests.py
```

The build produces `downloads/YAMche.exe`. The standalone Win32 program is compiled from freestanding C and assembled into a Windows PE32+ executable by the included build script. The synthetic tests exercise byte-preserving edits, inventory collision and placement, MAW legendary item fields, table parsing, ZIP DEFLATE decoding, synthetic PNG/BMP/DDS decoding, alpha compositing, bulk skill/spell round trips, repeated use and capacity limits, and the overwrite transaction’s success and failure paths. Windows file-sharing and replacement behavior still requires a native runtime test. The icon test verifies the exact seven icon sizes in the executable’s PE resource directory. To regenerate the ICO from the included PNG, optionally install Pillow and run `python3 tools/make_icon.py` before building.

## License and credits

YAMche's newly authored editor and build/test code are provided under [GPL-3.0-or-later](LICENSE). See [NOTICE](NOTICE.md) for attribution and scope. The save-format and table compatibility work is based on the publicly available OpenYAMM 3.30 source. YAMche is an independent utility, not an official OpenYAMM or Might and Magic release.
