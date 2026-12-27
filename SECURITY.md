# Security review status

**Open — binary distribution suspended.**

On 27 December 2026, Microsoft Defender reported `Trojan:Script/Wacatac.B!ml` for downloads of YAMche 2.2 and 2.5. The reported remediation succeeded. This heuristic label can be a false positive, but a false positive has not been established in this case. No released version has been cleared by Microsoft.

- Do not run, download, or restore earlier executables from quarantine. Do not disable antivirus or add exclusions.
- If you previously ran a YAMche binary, keep antivirus enabled, update its security intelligence and perform a full scan. Follow the security product's remediation guidance.
- The default branch contains source and historical checksums for review; historical commits are not recommended downloads.
- Microsoft provides a [file submission portal](https://www.microsoft.com/en-us/wdsi/filesubmission) for suspected false positives and other malware analysis. Submit only through official channels, describing the exact detection and file hash. Do not restore the quarantined file to submit it.

## Initial checks (not a safety determination)

The exact SHA-256 of the 2.5 executable built again from the then-current source matched the published executable:

`a849546674213e9c7caa12de49f7509381724df1bb32389d4c0733f1c3ca4c02`

The published 2.5 ZIP SHA-256 was:

`2763f35729da7387dc296e9248d512372132972c4ffbc3dba1457b74ac505ff8`

The locally retained archive passed its integrity check, and inspection of the executable imports found expected local file, memory and desktop UI APIs rather than obvious network or injection APIs. This does not prove the file is safe. The reported Windows detection was not reproduced here, and no independent Windows runtime scan or Microsoft analysis verdict has been obtained.

The former custom PE builder remains in the project history for reproducibility. A standard MinGW-w64 build path is provided for isolated security review. A build succeeding, or a detection disappearing on a rebuilt file, is not by itself evidence that the earlier files were incorrectly detected.

## Conventional build review

The standard MinGW-w64 review workflow [completed successfully](https://github.com/bapho1337/YAMche/actions/runs/52037095542) on 27 December 2026. The standard compiler/linker build and all source/PE-resource tests passed. The review binary was not uploaded as an artifact or distributed. Its SHA-256 was `13caaf896eb639efebb823c1117e86e6ba2bd70de0b1e78669144846e62d21a1`. This is not an antivirus scan or a clearance; Microsoft analysis remains pending.

## Release gate

Do not publish a replacement executable until the conventional build is successfully tested, its source and dependencies have been reviewed, and the reported detection is investigated with a reputable security analysis process. The review workflow intentionally does not publish executable artifacts. No user save files or personal data should be included in a malware submission.
