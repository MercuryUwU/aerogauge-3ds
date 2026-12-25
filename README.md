# AeroGauge for 3DS

> **Version 1.0.** Played on a real New 2DS, with music and sound working.

The N64 game, recompiled to run directly on the New 3DS. It is not an emulator. There was no decompilation or PC port to start from, so the game was recompiled from scratch.

![cover](images/cover.png)

![4:3 and Stretch, with the bottom screen](images/screens.png)

## Support

Donations are very much appreciated, but never required: ☕ [ko-fi.com/mercuryuwu](https://ko-fi.com/mercuryuwu)

## Download

- [Download 1.0 (.zip)](downloads/AeroGauge-3DS-v1.0.zip): `.cia` for FBI and `.3dsx` for the Homebrew Launcher.

**No ROM is included.** You need your own copy: AeroGauge (USA), 8 MB, game code NAGE, md5 `72c7ffcea6c1430616867616f5e9d51a`. No other region works.

| File | Size | SHA-256 |
|---|---|---|
| `AeroGauge-3DS-v1.0.zip` | 3,498,569 bytes | `5e6bf643aa6298f53c3c9b458bed7fc7c000b943f040c46828989b9f373bdd8c` |
| `AeroGauge3DS.cia` (in the zip) | 2,142,144 bytes | `928aa85bce155b691d878b479f40b9a1a02518da4f6823f799d7ce33c4bed004` |
| `3ds/AeroGauge/AeroGauge3DS.3dsx` (in the zip) | 3,578,188 bytes | `8bfc6e71881f4b2e3b113818e2317dba1309d2fdbc745166be6ba145e26393fc` |

## Install

Your New 3DS, New 3DS XL or New 2DS XL needs custom firmware (Luma3DS).
1. Unzip the download.
2. Put your ROM (any file name) in `/3ds/AeroGauge/` (or `/roms/n64/`) on the SD card.
3. Install `AeroGauge3DS.cia` with FBI, or start `AeroGauge3DS.3dsx` from the Homebrew Launcher.

## New in 1.0

- First full release: the same game as 0.3, with a new version number. Quick saves from older versions do not load; your records stay.
- Since 0.2: the music plays, and the bottom screen has a Screen size button.
- Since 0.1: simpler bottom screen, and a new icon and banner.

## Controls

| 3DS | Game |
|---|---|
| Circle Pad / D-Pad | Analog stick (steer, menus) |
| A | A (accelerate) |
| B | B (brake) |
| L / R | Z / R |
| START | Start / pause |
| X / Y / ZL / ZR | C buttons |
| SELECT | Settings menu |

Bottom screen: Save, Load, Slot 1-3, and Screen size: 4:3 (the N64 shape) or Stretch (the whole top screen). HOME quits (asks first).

## Good to know

- It runs at the N64 game's own 30 frames a second.
- VS mode is greyed out: it needs a second controller.
- Records are saved on the SD card. The Controller Pak extras (ghost data) are not supported.
- Quick saves only load in the version that made them.
- Not tested: the later Grand Prix rounds and the hidden tracks.

## Report a bug

Open a [bug report](../../issues/new?template=bug_report.yml) with your 3DS model, the app version, `/3ds/AeroGauge/log.txt` and a photo of the screen.

## Build it yourself

See [source/BUILD.txt](source/BUILD.txt). It needs your own ROM. Code made from the ROM is not in this repository.

## More 3DS ports

- [Beetle Adventure Racing! (N64)](https://github.com/MercuryUwU/beetle-adventure-racing-3ds)
- [Ogre Battle 64: Person of Lordly Caliber (N64)](https://github.com/MercuryUwU/ogre-battle-64-3ds)
- [Quest 64 (N64)](https://github.com/MercuryUwU/quest-64-3ds)
- [Blast Corps (N64)](https://github.com/MercuryUwU/blast-corps-3ds)
- [Hybrid Heaven (N64)](https://github.com/MercuryUwU/hybrid-heaven-3ds)
- [Chase H.Q. II (Genesis)](https://github.com/MercuryUwU/chase-hq-2-3ds)
- [007 The World Is Not Enough (N64)](https://github.com/MercuryUwU/007-the-world-is-not-enough-3ds)
- [1080 Snowboarding (N64)](https://github.com/MercuryUwU/1080-snowboarding-3ds)
- [Super Robot Taisen 64 (N64)](https://github.com/MercuryUwU/super-robot-taisen-64-3ds)
- **AeroGauge (N64)** ⬅ this repo
- [Final Fantasy (NES)](https://github.com/MercuryUwU/final-fantasy-3ds)
- [Sonic The Hedgehog (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-3ds)
- [Sonic The Hedgehog 2 (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-2-3ds)
- [Digimon Rumble Arena (PS1)](https://github.com/MercuryUwU/digimon-rumble-arena-3ds)

## Credits and licenses

- 3DS port and testing: [MercuryUwU](https://github.com/MercuryUwU)
- Sound code from [mupen64plus-rsp-hle](https://github.com/mupen64plus/mupen64plus-rsp-hle) (GPL-2.0 or later); its source is in `source/lib-patches/rt64-3ds-from-7cfc856.patch`
- [N64Recomp](https://github.com/N64Recomp/N64Recomp) (MIT) and [N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) (GPL-3.0) by Wiseguy and contributors
- [rt64-3ds](https://github.com/oneup03/rt64-3ds) by oneup03 (MIT), based on [RT64](https://github.com/rt64/rt64)
- OpenDSP, [devkitPro](https://github.com/devkitPro), libctru and citro3d
- Icon: the game's box cover. Banner: made from the game's title logo and machine.

License: GPL-3.0 (see LICENSE), following N64ModernRuntime. Other licenses are in [licenses](licenses).

AeroGauge is a trademark of its owners. This is a free fan project, not made, approved or supported by the game's publishers. Please don't ask for ROMs or share them.
