# Lost OpenYAMM folder or saves?

**Recover your saves before reinstalling the game.** If files were deleted, additional writes to the affected drive may overwrite data that could still be recovered. Recovery is not guaranteed, especially on SSDs.

YAMche does not distribute OpenYAMM itself, mods, or personal save files. GitHub cannot restore your personal game progress. The editor's source and original icon remain in this repository, but executable distribution is suspended during the [security review](SECURITY.md).

## 1. Locate existing copies

Close the game and editor. Avoid installing, downloading, creating folders, or extracting archives onto the affected drive. Do not empty the Recycle Bin.

Check the game root, the Recycle Bin, and any external backups or Windows File History. For an installation at `D:\MM\OpenYAMM`, these were the editor's expected locations:

- Game saves: `D:\MM\OpenYAMM\saves\*.oysav`
- Editor backups: `D:\MM\OpenYAMM\YAMMEditor\Backups\*-original-*.oysav`
- Edited copies: `D:\MM\OpenYAMM\saves\*-edited-*.oysav`

The editor writes a backup only when that operation actually succeeds. Backups stored inside the game folder may be lost along with the folder.

These PowerShell commands inspect the example location without intentionally writing files to it:

```powershell
Get-PSDrive -PSProvider FileSystem | Select-Object Name,Root,Used,Free
Test-Path -LiteralPath 'D:\MM\OpenYAMM'
if (Test-Path -LiteralPath 'D:\MM') {
    Get-ChildItem -LiteralPath 'D:\MM' -Force | Select-Object Name,FullName
    Get-ChildItem -LiteralPath 'D:\MM' -Filter '*.oysav' -File -Recurse -Force -ErrorAction SilentlyContinue |
        Select-Object FullName,Length,LastWriteTime
}
Get-MpThreatDetection | Where-Object { $_.Resources -match 'D:\\MM|OpenYAMM|\.oysav' } |
    Format-List ThreatID,Resources,ActionSuccess
```

A Defender detection of a ZIP or executable does not, by itself, establish that an entire game folder was removed. Keep Defender enabled. Do not restore quarantined programs.

## 2. If saves are not in the Recycle Bin or a backup

Consult Microsoft's [Windows File Recovery instructions](https://support.microsoft.com/en-us/windows/experience/backup-recovery/windows-file-recovery). The source drive and recovery destination must be different; preferably use a separate physical storage device with enough free space. Install any recovery software somewhere other than the affected drive. For best results, limit use of the source drive until recovery is attempted.

Prioritize `*.oysav` files, including the original backups above. Recover them to another drive, and retain an untouched copy before testing them. If the data is especially important, consider professional recovery before attempting DIY repairs. Do not run disk-repair or cleanup utilities merely to recover missing files.

## 3. Reinstall only after the recovery decision

When any recoverable saves have been copied elsewhere, or you have decided to abandon recovery, obtain the game from the [official OpenYAMM project](https://github.com/pjasicek/openyamm). Reinstall the appropriate game version and previously used content mods. Restore verified copies of your saves only after the game has been installed; retain separate backups.

YAMche is not part of the official OpenYAMM distribution. Do not reinstall previous YAMche binaries until the security investigation is resolved. The current repository source and original icon are available for inspection through GitHub's source archive.
