<div align="center">
  
# GoldenEye 007 XBLA PC Recomp

<img src="docs/screenshots/main-menu.jpg" alt="GoldenEye 007 main menu" width="100%">

Play the unreleased Xbox 360 remaster of **GoldenEye 007** on Windows and Linux.

Widescreen and ultrawide, up to 4K, keyboard and mouse, LAN multiplayer and **online co-op**.

### [Download&nbsp;for&nbsp;Windows](https://github.com/CaiusCodes/GoldenEye-007-XBLA-PC-Recomp/releases/latest/download/GoldenEye-007-Windows-x64.zip) &nbsp;·&nbsp; [Download&nbsp;for&nbsp;Linux](https://github.com/CaiusCodes/GoldenEye-007-XBLA-PC-Recomp/releases/latest/download/GoldenEye-007-Linux-x64.tar.gz)

<sub>Always the latest version · [Release notes](https://github.com/CaiusCodes/GoldenEye-007-XBLA-PC-Recomp/releases/latest)</sub>

<em>Requires your own copy of GoldenEye 007 XBLA.<br>No original game files or assets are included.</em>

Free and open-source.

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/caiuscodes)

</div>

> [!NOTE]
> This is a fork of **[GoldenEye 007 XBLA PC Recomp by CaiusCodes](https://github.com/CaiusCodes/GoldenEye-007-XBLA-PC-Recomp)**, the source repository, where the project is developed. This fork adds a **Mods (Single player)** menu.
>
> The downloads, release notes, Ko-fi link and in-game updates are the source project's and don't include these mods. To play with them, [build this fork](docs/BUILDING.md).

## Mods in This Fork

All of them are in **Mods (Single player)** on the main menu, and start at the original game's behaviour.

- **Ammo Pickups:** 0.5x, 1x, 2x or 3x the ammo from weapons, magazines and ammo boxes
- **Guard Multiplier:** 1x, 2x or 3x the soldiers standing in a level from its start
- **Real Aim:** aim with the gun's own sights in the middle of the screen, with zoom for every gun and slow walking while aiming; with a gun in each hand, each mouse button fires its own gun
- **Keep Dead Bodies:** they stay on the ground instead of fading away
- **Spawn Multiplier:** 1x, 2x or 3x the soldiers a mission sends in as you play
- **True Line of Sight:** guards see and shoot you whenever nothing is in the way, as in Perfect Dark, also across open stairs, from balconies and through glass that breaks (bulletproof glass stops them)

## New in 0.9.9

- **Co-op missions (Experimental):** play the solo missions with up to four players, each on their own screen
- **Sound options:** Surround, Stereo or Mono, bass in stereo, and mute when you switch to another window
- **LAN play on Linux:** Linux and Steam Deck players can join matches with each other and with Windows PCs
- **Easier LAN matches:** the game finds the right network by itself, even with a virtual LAN such as Radmin VPN running
- **Smoother picture:** steadier timing at 60 FPS, and objects no longer shake at higher frame rates
- **Level fixes:** Cradle's helicopter, Jungle's plants, Aztec's shuttle, Train's purple walls, Egyptian's palm trees, and clouds that match the N64

[Everything that changed](https://github.com/CaiusCodes/GoldenEye-007-XBLA-PC-Recomp/releases/latest)

## Features

**Graphics**
- Switch between the original N64 look and the remaster at any time
- Widescreen and ultrawide (16:9, 21:9 and 32:9) as well as 4:3, up to 4K
- **Ambient shadows:** soft shading in corners, under objects and around characters, with the remastered graphics
- **Sun shadows:** guards, props, trees and railings cast real shadows, from the sun outdoors and from above indoors
- **Bloom:** a soft glow around lamps, fire, explosions and bright skies
- Sharper picture options: higher render resolution, anti-aliasing, texture filtering and colour adjustments
- 60 FPS, with optional higher frame rates up to 240 or Unlimited (Experimental)

**Controls**
- Keyboard and mouse with your own key bindings and sensitivity
- Xbox controllers and the Steam Deck, with an optional modern feel for the right stick
- Turn off vibration, camera bob or weapon sway, or add a crosshair

**Multiplayer**
- Co-op missions for two to four players (Experimental)
- LAN matches at home, or over the internet with Radmin VPN, ZeroTier or Hamachi

**And more**
- Fixes for missions, levels, characters, weapons and sound that were unfinished in the original
- Optional 100% completion: every mission, difficulty and cheat unlocked
- Everything stays in one folder, and updates install from the game's menu

## Screenshots

<table>
  <tr>
    <td width="50%"><img src="docs/screenshots/gameplay-ultrawide.jpg" alt="Dam in 21:9 ultrawide"></td>
    <td width="50%"><img src="docs/screenshots/lan-match.jpg" alt="A LAN match in the Temple"></td>
  </tr>
  <tr>
    <td width="50%"><img src="docs/screenshots/help-options.jpg" alt="Help &amp; Options with the PC settings"></td>
    <td width="50%"><img src="docs/screenshots/lan-lobby.jpg" alt="A LAN match lobby"></td>
  </tr>
</table>

## How to Install

1. Download the game for [Windows](https://github.com/CaiusCodes/GoldenEye-007-XBLA-PC-Recomp/releases/latest/download/GoldenEye-007-Windows-x64.zip) or [Linux](https://github.com/CaiusCodes/GoldenEye-007-XBLA-PC-Recomp/releases/latest/download/GoldenEye-007-Linux-x64.tar.gz) and extract the **GoldenEye 007** folder anywhere except Program Files.
2. Open `GoldenEye 007.exe` on Windows or `GoldenEye 007.sh` on Linux.
3. Choose your Xbox 360 GoldenEye 007 package (the file named `30BA9271...`), or the folder you extracted it to.
4. Pick your options and click **Play**.

You only do this once. After that, the game starts straight away.

Windows may warn you the first time because the program isn't signed. Choose **More info**, then **Run anyway**.

**To change your setup later:** choose **Help & Options → Other Settings → Run Setup Again** in the game.

**Steam Deck:** see [Steam Deck setup](docs/steam-deck.md).

**RecompLauncher:** you can also install and update the game with [RecompLauncher](https://github.com/elripalda/RecompLauncher), using the same package file.

### What You Need

- Your own Xbox 360 **GoldenEye 007** XBLA package (Title ID `584108A9`). Setup checks that it's the supported version
- **Windows:** Windows 10 or 11 (64-bit) and a graphics card with DirectX 12 or Vulkan. Integrated graphics such as Intel HD 620 work
- **Linux:** a 64-bit system with a Vulkan driver and glibc 2.38 or newer

## Controls

Xbox controllers use the original console controls. You can change keys and other PC settings in **Help & Options** on the main menu. **Erase Progress** there starts the game over; it keeps a copy of your old save. **Mods** on the main menu has single-player extras, such as how much ammo you pick up, how many soldiers you face, and aiming with the gun's own sights.

<details>
<summary><b>Default keyboard and mouse controls</b></summary>

<br>

| Key | Action |
|---|---|
| W, A, S, D | Move |
| Mouse | Look / Aim |
| Left Click | Fire |
| Right Click | Aim / Precise Aim |
| E | Interact |
| R | Reload |
| Q | Cycle gadgets |
| Mouse Wheel Up | Next weapon / Sniper zoom in |
| Mouse Wheel Down | Previous weapon / Sniper zoom out |
| F | Toggle classic / enhanced graphics |
| Ctrl | Crouch |
| Tab | Objectives / Scores |
| Esc / Enter | Pause |
| Arrow Keys | D-pad |

</details>

## Playing Together

Play on your home network, or over the internet with a free virtual LAN such as Radmin VPN, ZeroTier or Hamachi. There's no IP address to type in and no port forwarding. Everyone needs the same version of the game.

1. One player chooses **Multiplayer → LAN or Virtual LAN → Create Match**.
2. The others choose **Join Match**.
3. **For co-op,** the host selects **Co-op (Experimental)** on the match settings page and picks a mission.

Co-op is new, so expect some rough edges, and please tell us what goes wrong. If you can't see each other's match, [Multiplayer setup](docs/multiplayer.md) has the steps and firewall help.

## Updating

Choose **Help & Options → Check for Updates** in the game. On Linux this needs Python 3. You can also extract the new download over your GoldenEye 007 folder. Your saves and settings are kept either way.

If you installed with RecompLauncher, update there instead.

## Good to Know

- Co-op and frame rates above 60 are experimental. Neither works in split-screen.
- Linux is experimental too, and is mostly tested on the Steam Deck.
- The original game was never finished, so some of its own bugs may remain.

## Need Help?

Try [Troubleshooting](docs/troubleshooting.md) first. If that doesn't fix it, [report the problem](https://github.com/CaiusCodes/GoldenEye-007-XBLA-PC-Recomp/issues): say what happened and attach the newest log file from `resources\runtime\logs` in your GoldenEye 007 folder. On Linux, please mention your distribution and graphics card.

## Credits

- [GoldenEye 007 XBLA PC Recomp](https://github.com/CaiusCodes/GoldenEye-007-XBLA-PC-Recomp) by CaiusCodes: the source project this fork is based on
- [GoldenEye Recomp](https://github.com/SunJaycy/GoldenEye-Recomp) by SunJaycy: the original recompilation
- [GoldenEye Recomp Watch Music Fix](https://github.com/mrfox-1/GoldenEye-Recomp-Watch-Music-Fix) by mrfox-1 and contributors: community fixes
- BeanTools Community Edition: original XBLA fixes
- [ReXGlue](https://github.com/rexglue/rexglue-sdk) by Tom Clay and contributors: the recompilation tools, including code derived from [Xenia](https://xenia.jp)
- [Plume](https://github.com/zolaware/plume) and [XenosRecomp](https://github.com/hedge-dev/XenosRecomp): graphics

<details>
<summary><b>For developers: building and licences</b></summary>

<br>

Instructions for Windows, Linux and macOS are in [docs/BUILDING.md](docs/BUILDING.md). There is no official macOS download.

The project's own game-port code is released under [The Unlicense](LICENSE), and the community fixes under the [MIT licence](LICENSE-community-fixes-MIT.txt). The launcher includes GPL-3.0 components derived from [Velocity](https://github.com/hetelek/Velocity), and third-party dependencies keep their own licences; see [packaging/licenses](packaging/licenses) and [packaging/licenses-native](packaging/licenses-native).

</details>

---

*GoldenEye 007, James Bond and Xbox are trademarks or property of their respective owners. This is an independent fan project and is not affiliated with or endorsed by the rights holders.*
