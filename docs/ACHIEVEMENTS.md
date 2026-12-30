# Achievements (v1.0.0)

They belong to the mod: Steam's achievements for the game are not touched. Code: native/rc4/achievements-runtime.hpp. Fixture only, NOT run in game.

| Id | Title | Text | Who gets it |
|---|---|---|---|
| sawer | Eye for an Eye | Kill the Sawer | everyone in the game |
| mace | Shock Therapy | Kill Mace | everyone in the game |
| carcass | Cut the Strings | Kill Carcass instead of escaping through the window | everyone in the game |
| chapter4 | Short Fuse | Finish Chapter 4 | everyone in the game |
| chapter5 | Lost Luggage | Survive the train crash | everyone in the game |
| doctor | Second Opinion | Kill the Doctor | everyone in the game |
| ending123 | My Life Ends Here | Get one of the bad endings | everyone in the game |
| ending4 | Trust the Doctor | Get the good ending | everyone in the game |
| ending5 | Return to Sender | Mail the package and finish the game | everyone in the game |
| revive | On Your Feet | Revive a teammate | the player who revives |
| medic | Night Shift | Revive teammates 25 times | the player who revives |
| ammo | Take Mine | Drop ammo for your teammates 10 times | the player who drops it |
| four | Four Simons | Beat a boss with 4 players | everyone in the game |
| clean | Everyone Made It | Finish a whole chapter in co-op without anyone going down | everyone in the game |
| resist | Snap Out of It | Resist a Drowned when she takes control of your gun | the player who breaks free |
| hunted | Put the Hammer Down | Kill Book Simon in Hunted mode | everyone in the game |
| nightmare | Side B | Finish the game on Nightmare | everyone in the game |
| hardcore | No Second Chances | Finish a whole chapter with both Hardcore options on | everyone in the game |
| dpchapter | Bring a Coat | Finish a chapter in DownPour | everyone in the game |
| dptwin | Who Is That? | See a teammate who isn't really there in DownPour | the player who sees him |
| pursuer | He Was Behind You | Kill the Pursuer in DownPour | everyone in the game |
| pursuer5 | He Keeps Coming | Kill the Pursuer 5 times | everyone in the game |
| dpending | Still Raining | Finish the game in DownPour | everyone in the game |
| all | The Whole Story | Get all the other achievements | each player |

Texts: short, as a player says it. No words from the code or the notes.
Other games as the guide: Left 4 Dead 2, Terraria, Outlast, Silent Hill 2 and Total Chaos on Steam all use a title that is a joke or a
reference and a text of a few words that starts with a verb ("Finish the game", "Survive the Hard Rain campaign").

How it works:
- The host's game sees the event and sends each player's game `sc_ach <id> <n>`. Each player's own game counts and saves it in
  `cryoffear/storycoop_achievements.txt`, so progress stays with the player whoever hosts. Every player needs this build; an older game ignores it.
- The popup is drawn over the finished picture, bottom right, 6 seconds, one after another. The others read `<name> earned "<title>"`.
- It hangs on the engine's one flip pointer (hw.dll 0250D990, pinned file only). If another program holds that pointer there are no popups; the page still counts.
- Main menu: Host, Join, Player Model, Achievements, Options, Quit. The page is the game's computer panel: four rows a page, locked ones grey, Next and Close.
- A chapter counts when the next chapter's title card shows. A chapter the host starts at from the menu does not count as the one before it finished.
- "Everyone Made It" and "No Second Chances" need the whole chapter in one go: loading a save starts them over.

Look: the Total Chaos achievements are the reference. Every picture has a worn border: rust red for the
campaign, bone for co-op, cold blue for DownPour, on the grime of the game's save screen. The frame and ground are drawn by our script, nothing is taken from Total Chaos.

Pictures: `python -I scripts/menu/make-achievements.py <game>/cryoffear <folder>` reads the titles and texts from the header (write them there only) and
makes sc_mba0..5, sc_mbag, sc_ach and sc_ach_mo. For packing, put sc_mba*.tga into COF_MODELBOX_DIR; the button is in scripts/menu. The packager adds
them when the adapter's build report names achievements-runtime.hpp. They ship as XOR deltas of the player's own computer_logon.tga.

Host log: `ACHIEVEMENT <id> for N player(s)`. Player log: `ACHIEVEMENT unlocked: <title>`, `ACHIEVEMENT popups off`, `ACHIEVEMENT page open`.
Tests: native suite "achievements" (the popup is drawn in a hidden window and read back), tests/achievements.test.mjs. Test steps 221-225 in V010_TEST.md.
