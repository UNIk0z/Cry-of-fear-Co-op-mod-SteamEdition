> [!IMPORTANT]
> **Is Windows Defender calling the mod a trojan? It looks like a false alarm.**
> Defender flags one file of v1.1.0, `storycoop_rc4.dll`, as `Trojan:Win32/Wacatac.C!ml`. The "!ml" means its machine learning guessed; it didn't match a known virus.
>
> - All the code is public: the file is built from [native/rc4](native/rc4). A rebuild from that code gave the same file apart from its build time, and Defender didn't flag the rebuild.
> - [VirusTotal](https://www.virustotal.com/gui/file/d09c55c280578b2a0684b4b425b3573355383288c0261313587dc59849913868): 2 of 70 antivirus engines flag it, and one of the two is Microsoft's (31 December 2026).
>
> Microsoft hasn't reviewed the file yet. Please leave Defender on, and only download the mod from [this page's releases](https://github.com/UNIk0z/Cry-of-fear-Co-op-mod-SteamEdition/releases).

<div align="center">

# Cry of Fear Co-op (Steam Edition)

**Play Simon's single-player story in Cry of Fear with your friends.**

**Not to be confused with COF Enhanced Coop Mod for Xash3D, this mod is for the latest Steam Version.**

![Status: v1.1.0](https://img.shields.io/badge/status-v1.1.0-brightgreen?style=for-the-badge)
![Players: 4](https://img.shields.io/badge/players-4-555?style=for-the-badge)
![Linux](https://img.shields.io/badge/Linux-supported%20(Proton)-FCC624?style=for-the-badge&logo=linux&logoColor=black)

[![Discord](https://img.shields.io/badge/Discord-report%20bugs-5865F2?style=for-the-badge&logo=discord&logoColor=white)](https://discord.gg/hgEGSf9MFZ)

</div>

## ⬇️ Download

### **[Click here to download Cry of Fear Co-op v1.1.0](https://github.com/UNIk0z/Cry-of-fear-Co-op-mod-SteamEdition/releases/download/v1.1.0/Cry.of.Fear.Co-op.v1.1.0.zip)**

### **[Click here to download Cry of Fear Co-op v1.1.0 for Linux](https://github.com/UNIk0z/Cry-of-fear-Co-op-mod-SteamEdition/releases/download/v1.1.0/Cry.of.Fear.Co-op.v1.1.0.Linux.tar.gz)**

**New in v1.1.0:** Sophie, David and Dr. Purnell in the Player Model box, and fixes around the game's resolution. See the [release notes](https://github.com/UNIk0z/Cry-of-fear-Co-op-mod-SteamEdition/releases/tag/v1.1.0).

> [!NOTE]
> **Linux is supported now.** Cry of Fear runs through Steam Proton, and Linux and Windows players can play together. See the Linux steps below the Windows ones.

> [!IMPORTANT]
> **Don't use the green "Code" button or "Download ZIP".** That gives you the
> source of this page, not the mod.

1. Click the download link above. Your browser saves the mod's ZIP
   (**`Cry.of.Fear.Co-op`** and the version).
   (If it doesn't start, open the [latest release page](https://github.com/UNIk0z/Cry-of-fear-Co-op-mod-SteamEdition/releases/latest), scroll down
   to **Assets** and click the **`Cry.of.Fear.Co-op`** ZIP.)
2. Right-click the ZIP and choose **Extract All**.
3. With Cry of Fear closed, open **`Cry of Fear Co-op.exe`** and click **Install** (every player). The program isn't signed, so Windows may warn about it: click **More info**, then **Run anyway**.
4. To play, click **Run Co-op Mod**. See [Play](#2-play) below.

**Linux (Steam Proton):** download the **[Linux package](https://github.com/UNIk0z/Cry-of-fear-Co-op-mod-SteamEdition/releases/download/v1.1.0/Cry.of.Fear.Co-op.v1.1.0.Linux.tar.gz)** and extract it (`tar xzf` or your file manager). With the game closed, open a terminal in that folder, run `bash coop.sh` and pick **Install**. To play, run `bash coop.sh` again and pick **Run Co-op Mod** (if the game's own launcher window opens, click **LAUNCH**). It needs Python 3. The Linux version is new, so please report anything that breaks.

> [!WARNING]
> You may still run into bugs. Please report them on the Discord (see [Reporting bugs](#reporting-bugs)).

Cry of Fear's own co-op mode is a separate campaign. This mod lets up to four players
play **Simon's single-player story** together instead.

## How it works

| | |
|---|---|
| 🚪 **Story maps for everyone** | All players spawn together, and doors and level changes take everyone along. Cutscenes play for everyone, and story weapons and items are given to every player. |
| 🔢 **Shared progress** | Codes, notes and objectives are shared, so any player can enter a keypad code. |
| 🎬 **Start at any chapter** | Pick the Prologue, any chapter from 1 to 7 or a save. A chapter starts where its title appears, with the weapons Simon has found by then. |
| 🎒 **Same story rules** | Item puzzles (rope, lighter, saw, fuse, scissors...) work for every player. After the train crash every player loses the bag and has 3 slots, as in the story. The Doctor's shot lowers max health for every player. |
| 📦 **Items for every player** | Each player sees one of each ammo box, weapon and phone battery on the map and takes their own; it disappears only for them. Everyone gets a key item when one player picks it up, if they have room, and loses it when one player uses it. Notes stay shared. You can carry up to 10 syringes. |
| 🧩 **Two-half items** | Both halves go to every player with room, like other key items. If halves still end up with different players, they go to one player so they can be combined. |
| 🗺️ **Maps keep their state** | A map you go back to stays as you left it: taken items, dead enemies, opened doors and solved puzzles. |
| 🪜 **Ladders for everyone** | Every player can climb the same ladder at the same time. |
| 🧍 **Player models** | Pick Simon, one of his 11 outfits or your own model in the *Player Model* box, which shows a preview. The others see your outfit too. Your own model shows for them when the host has the same file. |
| 🔓 **Unlock extras** | A host option that opens the Chapter 1 secret room with every unlockable. |
| 🆘 **Unstuck (K)** | Stuck in a wall or a prop? **K** puts you free. Lost in another room? **K** brings you to your partner. Works alone too. |
| ❤️ **Down and revive** | The others see "*name* is down". Revive time and the auto respawn time are host options. A revived player groans in his own voice as he gets up. After 30 s you can press jump to respawn next to your partner and keep your items. Host option *Respawn takes your items*: 60 s instead, and the respawn takes everything. |
| 👥 **Player list** | The game's own co-op list (health, ping, syringe icon) shows on every story map, hides in cutscenes and shows who is busy: (phone), (reading), (bag), (puzzle). |
| 🗒️ **Objective reminder** | A player who joins late, respawns or uses unstuck sees the current objective. |
| 🌍 **Your own subtitles** | Each player reads subtitles and objectives in the language set in his own game. |
| 🎨 **Sprays and settings** | *Spray* in the launcher turns any picture into your spray (**T** in the game), with a shared spray sound. Each player keeps their newest spray; a new one replaces their previous logo. *Settings* sets field of view, head bob, the keys, your colour, black and white mode and the faint light around you with no torch. **]** hides the HUD for screenshots (picture mode). |
| 🔁 **Rejoin** | If your game crashes while you are in someone's game, the launcher offers to rejoin. |
| 📍 **Ping** | **H** marks where you look for everyone, with your name and the distance. |
| 🌧️ **DownPour** | A host option for a darker, harder run, starting with the next map: a storm with rain, thunder and lightning, black fog, a slightly grey picture and no birdsong; a haunting (footsteps behind you, distant monster calls, a phone ringing); tougher, slightly darker monsters that drop ammo or a syringe now and then, and enemies and bosses with their own look (colours drained, darker blood, slightly warped faces). The five daytime endings turn dark and stormy. It eases off for a moment when someone gets hurt, then builds again, and carries on to the next map. |
| 📖 **Hunted** | A host option (experimental): Book Simon with the sledgehammer follows the team a few minutes into each story map. |
| ⏱️ **Host options** | All off until the host turns them on: a run timer with chapter times, outlines on far teammates in their colour, more monster health for more players, hardcore (no saves, no respawn while down: only a revive brings you back, unless nobody alive is left to revive you), and the limp when low on health. |
| 🫂 **Steam friends join through Steam** | The host's Steam friends join through Steam's relay network from the co-op Join page, the server browser or Steam's Join Game, with no VPN and no port forwarding. Only the host's Steam friends get in. |
| 🤝 **Late join and vote kick** | A player who joins a game in progress gets the host's weapons and starts next to them. `votekick <name>` in the console starts a vote (F1 yes, F2 no). |
| 📼 **Saving** | Only the host can save. The host uses a tape recorder and picks one of the 5 slots in the game's save window. Saves are kept on the host's PC. |
| ✅ **Your game stays original** | The mod only runs when you start it with **Run Co-op Mod** in the launcher. Starting Cry of Fear normally gives you the original game. |

## What you need

- **Cry of Fear** from Steam, on every PC (on Linux, through Steam Proton).
- A way to reach each other's PC: Steam friends join through Steam (on by default). Anyone else needs
  **Radmin VPN** or a forwarded port **27015** and joins by IP address; that works with the Steam friends
  option on or off.

## Quick start

The download has these files:

| File | When to use it |
|---|---|
| `Cry of Fear Co-op.exe` | The launcher: **Install** once per new version with the game closed, **Run Co-op Mod** every time you play, **Check for Updates** (it also installs a newer version), **Uninstall**, **Settings** (field of view, head bob, keys), **Spray** (your spray picture) and **Game Folder** (choose where Cry of Fear is, if the launcher doesn't find it) |
| `READ ME.txt` | The same instructions as this page |
| `playermodels` folder | To add your own player models (see [Play](#2-play)) |

### 1. Install (every player)

1. Download the ZIP from the link at the top and unzip it anywhere.
2. Close Cry of Fear, open **`Cry of Fear Co-op.exe`** and click **Install**. It finds the game
   through Steam, moves any older version of the mod aside and installs this one.
3. If the game isn't found, click **Game Folder** and choose `cof.exe` in the folder where Cry of Fear is
   (in Steam: right-click **Cry of Fear** > **Manage** > **Browse local files**), then click **Install** again.
   On Linux, run `bash coop.sh` and pick **4**.

> [!NOTE]
> **Windows Defender may block a file during the install.** The co-op files are not signed, and
> Defender sometimes flags one as a virus by mistake (a false alarm), most often `storycoop_rc4.dll`,
> either in the download or the copy Install puts in the game's `cryoffear\cl_dlls` folder. If Install,
> Run Co-op Mod or Join stops with a message about a virus, open **Windows Security** > **Protection history**,
> click **Allow on device** (or **Restore**) for that file, add **two** folder exclusions (the extracted
> **Cry of Fear Co-op** folder and the game's **`cryoffear\cl_dlls`** folder), extract the ZIP again and
> click **Install** again. v0.10.7 is meant to name the blocked file and show these steps, also when
> Defender removes the installed copy later; that has not been tried against a real block yet.

### 2. Play

Every player clicks **Run Co-op Mod** in the launcher.

- **Host:** click *Host Simon's Story*. The game's **Create Server** window
  opens: pick where to start (*Chapter-0-Prologue* up to
  *Chapter-7-Only-Safe-at-Home*) or a save (*Load-Save-Slot-1* to *5*), set the
  number of players (2 to 4), the difficulty, player collision, *Unlock
  extras*, the revive time and the auto respawn time, and the v0.10 options
  (run timer, outlines, harder with more players, Hunted, hardcore, respawn takes your items, no teleports, DownPour, limp; all off), and click **Start**.
  More host settings are in `cryoffear/storycoop_server.cfg` in the game folder. A chapter starts where its title card shows, with the weapons
  Simon has found by then. Steam friends can join right away. Anyone else
  joins by IP address: give them your address (for example your Radmin VPN IP).
- **Steam friend:** click *Join Simon's Story*. The **Steam Friends** page lists your friends who are hosting
  (it updates by itself). **Join** joins the marked game, **Next** marks the next one, and after the last one
  **Next** opens the box for joining by IP address.
- **Friend by IP address:** click *Join Simon's Story*. A box opens: type the host's IP
  address, then the port (leave it empty for 27015), and click **Join**. Typing the
  address with its port, like `192.168.1.1:27015`, works too. You can
  also press **`~`** to open the console and type `connect`, then the host's
  IP address and `:27015`. For example:

  ```
  connect 192.168.1.1:27015
  ```
- **Player model (optional):** click *Player Model*. The box shows a preview of
  each model: Simon, his 11 outfits from the game, then your own. **Next** shows
  the next model and **Done** closes the box with the one you see. Your choice is
  kept for the next start. To add your own model, put its `.mdl` file (made for
  the Cry of Fear player skeleton) in the `playermodels` folder next to
  `Cry of Fear Co-op.exe` and start the mod again; it shows "No preview" in the box.
  The others see your own model when the host has it too, so the host needs the
  same file in their `playermodels` folder. Players who join download it.

> [!TIP]
> **Skip a cutscene:** press **R** (the screen shows "Press R to skip"). When every player has pressed it, the scene
> jumps to its end. Only scenes with a yes/no choice still to come, and the stats screen at the end, cannot be skipped.
>
> **Stuck somewhere?** Press **K**. Inside a wall or a prop you are put on the
> nearest free spot; anywhere else you are moved next to another player.
> Typing `stuck` in the chat (**Y**) still works too.
>
> **Keys:** **K** unstuck, **]** HUD on/off (picture mode), **T** spray, **H** ping, **Q** drop ammo. Change them with
> *Settings* in the launcher. In a fresh Half-Life config **K** is voice chat;
> in co-op it is unstuck, and the game keeps that key.
>
> **Linux:** `bash coop.sh spray picture.png` makes your spray. Keys, field of
> view, head bob, your colour (`sc_color 0-8`) and black and white (`sc_noir 1`) are in `cryoffear/storycoop_comfort.cfg`.

### 3. Uninstall

Close the game and click **Uninstall** in the launcher. The mod's files are moved to
*Cry of Fear - removed co-op files*, next to the game folder. Nothing is
deleted, and your co-op saves are kept.

## Reporting bugs

**Join the Discord:** https://discord.gg/hgEGSf9MFZ

Every bug report needs the **log file**. That's how we can see what happened.

1. In Steam, right-click **Cry of Fear** > **Manage** > **Browse local files**.
2. Open the folder **`cryoffear\storycoop_logs`**.
3. Sort by **Date modified** and take the **newest** `rc4-<date>-<time>.log`
   from the session where the bug happened.
   - **The host's log is the most important one.**
   - If you can, also send the friend's log from the same session.
4. Post it in the Discord bug-report channel, with:
   - the place or map (open the console with `~` and type `status`; the map
     name is shown there);
   - what you did;
   - what went wrong, and a screenshot if you have one.

## Current Known limits

- Only the host can save, at a tape recorder.
- A crawler enemy is missing in the subway (s4_subtunnel2), and crouching on a save
  station jitters.
- Pressing R while typing in the chat during a cutscene counts as a skip vote.

## Credits

Co-op mod developed by **Anas Sammak (koolkat)**.
Special thanks: **Mesilll**, **Michal Eminov**, **caixa**, **Joah230**.

Cry of Fear is made by Team Psykskallar. This is an unofficial fan mod and
requires the original game from Steam.

## For developers

This ZIP is the mod's source code. [BUILDING.md](BUILDING.md) explains the tools,
the build and the tests; the release notes are in [docs](docs).
