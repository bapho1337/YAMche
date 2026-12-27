# YAMche

<img src="assets/YAMche-icon.png" alt="YAMche crest: gold shield with a sapphire, sword and staff" width="120">

A standalone, unofficial Windows save editor for [OpenYAMM](https://github.com/pjasicek/openyamm) 3.30 (save format 243), inspired by classic Might and Magic character editors.

## Security notice — binary downloads paused

> [!CAUTION]
> Microsoft Defender reported `Trojan:Script/Wacatac.B!ml` for versions 2.2 and 2.5 on 27 December 2026. This is a broad heuristic detection that can include false positives, but we have not established that these files are safe. **Do not download, restore from quarantine, or run previous YAMche binaries while the investigation is open.** Keep antivirus protection enabled.

Precompiled EXE downloads and ZIP archives containing executables have been suspended on the default branch. Source code, the original project icon, and historical checksums remain available for inspection. See [security review status](SECURITY.md). Previous commits may still contain historical binaries; do not use them.

**[Download the current source-only ZIP](https://github.com/bapho1337/YAMche/archive/refs/heads/main.zip)** (for inspection; no executable, game assets, mods, or saves).

[Source](src/) · [Original icon](assets/YAMche.ico) · [Historical SHA-256 checksums](downloads/SHA256SUMS.txt) · [Changelog](CHANGELOG.md) · [Lost game folder or saves?](RECOVERY.md)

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
- Binary distribution is paused. A matching checksum establishes file identity, not safety. Do not bypass any Defender detection.
- If the editor cannot find a table, item names may be unavailable; use known game IDs, or report the installed asset layout so the reader can be improved.

## Source review and tests

The original editor used a hand-assembled PE build and was unsigned. A conventional MinGW-w64 build script has been added for security review, with standard Windows CRT startup, linker mitigations, and a standard resource compiler. See `src/build_standard.py`. Review builds are not public releases and should not be run on personal computers while the detection is unresolved.

Source-only regression tests can be run without executing a Windows binary:

```sh
python3 tests/run_tests.py
```

The test suite covers save serialization, inventory placement, bulk changes, the 64 skill cap, backup transactions, and asset parsing. Set `YAMCHE_TEST_EXE` to an isolated review-build path to check the executable’s icon resources without executing it. The legacy PE builder remains in source history for reproduction, not distribution.

## License and credits

YAMche's newly authored editor and build/test code are provided under [GPL-3.0-or-later](LICENSE). See [NOTICE](NOTICE.md) for attribution and scope. The save-format and table compatibility work is based on the publicly available OpenYAMM 3.30 source. YAMche is an independent utility, not an official OpenYAMM or Might and Magic release.
