# Changelog

## Security review (27 December 2026)

- Direct binary downloads suspended after reported Microsoft Defender Wacatac.B!ml detections in 2.2 and 2.5. Investigation remains open.
- Source, icons and hashes retained; a conventional review-only MinGW-w64 build path has been added. No new executable is being distributed.

## 2.5 skill-level compatibility fix

- Hard cap all editable skill levels at 64; Max ALL skills sets every catalog and existing skill to exactly 64 / Grandmaster.
- Repair skills >64 (all characters) lowers only excessive levels in old saves after confirmation.
- Both saving options refuse to write any over-limit skill until repaired; reading older saves remains supported.
- Existing character-level limits, spells, items, and other features are unchanged. Added cap and repair round-trip regression tests.

## 2.4 original desktop crest

- Original gold shield, sapphire, crossed sword and staff icon inspired by retro fantasy RPGs.
- Embedded multi-resolution Windows icon (16, 24, 32, 48, 64, 128 and 256 px); used for the main window and taskbar.
- Standalone ICO, transparent PNG, icon regeneration tool, and PE resource regression test.

## 2.3 optional in-place save overwrite

- Overwrite current save replaces the selected file only after an explicit confirmation naming the file; No is the default.
- Exact original backup, original-byte change detection, verified temporary output, and same-directory replacement.
- Save edited copy remains available; both options rebase the editor to the successfully saved file.
- Transaction failure-path tests cover stale sources, backup/staging/validation failures and replacement failure.

## 2.2 bulk skills and spells

- Max ALL skills learns missing catalog skills and raises all existing skills to level 1000 / Grandmaster; preserves levels already above 1000.
- Learn ALL spells adds every catalog spell from every page, preserving existing spells.
- Bounded dynamic collections prevent overflow when many spells or custom skills are added.
- Regression tests cover bulk changes, repeated use, capacity limits and untouched party members.

## 2.1 visual inventory preview

- Real installed item icons in catalog dropdown, item preview and inventory grid.
- Artwork scales to the actual inventory footprint, with selected-item, quest and special-item borders.
- Local PNG, BMP and supported DDS decoding, including transparent pixels; missing images fall back to IDs.
- Indexed archive icon locations and bounded on-demand image cache.
- Added synthetic image-decoder and alpha-compositing regression tests.

No game artwork is bundled. Windows runtime verification remains pending.

## 2.0 public preview

- Native standalone Win64 save editor for OpenYAMM 3.30.
- Portable game-folder detection and folder chooser; remembers selection locally.
- Interactive 14 × 9 inventory, search, placement checks, auto-fit, relocation and removal.
- Item and skill editing; individual spell checkboxes.
- Local item/spell table and supported mod readers; archive-based icon size detection.
- MAW legendary-affix and rarity support; separate edited copies and original backups.
- Strict save-version validation and re-parsing before writing.
- Source, synthetic regression tests, checksum and downloadable executable.

Windows runtime testing is pending. Public builds read item and spell names/definitions from users' installed content instead of distributing imported tables.
