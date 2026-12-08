# CH55xDuino Windows SDCC wrapper workaround

This directory preserves the source workaround used during BODY development so a new Windows PC can reproduce the tool setup.

- Upstream project: [DeqingSun/ch55xduino](https://github.com/DeqingSun/ch55xduino)
- Upstream file: [ch55xduino/tools/wrapper/sdcc.sh](https://github.com/DeqingSun/ch55xduino/blob/ch55xduino/ch55xduino/tools/wrapper/sdcc.sh)
- Upstream blob inspected on 2026-12-09: `defb30596cfc8374821071ff4f121d35ab55012d`
- Recorded environment: CH55xDuino 0.0.26, MCS51Tools 2026.07.10, Windows.
- The local modification was recorded on 2026-11-29 and used for BODY Rev.A4 / firmware Rev.7 validation on 2026-12-09. The Windows and Arduino IDE minor versions were not recorded.
- License: **GNU LGPL version 2.1**, retained from the upstream project; see [LICENSE](LICENSE). This third-party wrapper is separate from the MIT-licensed original BODY firmware.

## Changes

The `re12` preprocessing branch uses positional parameters instead of Bash arrays, which Windows BusyBox ash cannot parse. It removes `-c` and `-MMD` without consuming another argument, and removes `-MF` together with its following filename. The remainder of the wrapper is preserved. This is not a full POSIX-shell rewrite.

The package index still listed 0.0.26 as the newest core when checked on 2026-12-09; the upstream wrapper still contained the array code. This is a local workaround, not an upstream release or an upstream issue report.

## Install and restore

Follow the [Japanese Windows guide](../../BODY_FW_Update_Windows.md). Back up the installed wrapper, then replace only the matching version's `wrapper/sdcc.sh` with [sdcc.sh](sdcc.sh). Package updates or reinstalls may overwrite it. Restore the backup to undo the change.

The source file includes a dated modification notice. The upstream license and original comments are preserved. No compiler binaries or BODY Rev.6/Rev.7 firmware are bundled here. No warranty is provided.

Validation retained from development is the Windows hardware result above. Publication-time checks cover Bash syntax and preprocessing argument handling with a stub compiler on Linux; they do not constitute a fresh Windows build/upload test.
