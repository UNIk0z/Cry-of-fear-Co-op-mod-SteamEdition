# 1.0.0: logic review of the whole code for 1 to 4 players (Claude, 2026-12-28, branch claude/v1.0.0)

Fixture only, NOT run in game. On top of v0.14.4.
Katz 2026-12-28: "a pass on the whole project code, in search for any logical bugs, accounting for 1-4 players"; "make sure that the doors that should be opened for backtracking areas like fuses stay open aswell"; then the ending flags, a separate boss pass (the Doctor first) and the 4 GB change.
Read: every native source; in the launcher, the PowerShell scripts and the Linux script what changed since the v0.13.4 review, plus the Linux setup and start code.

## Fixed

| # | What went wrong | Who | Where |
|---|---|---|---|
| 1 | A refused save had already written its map-state file. The next save pushed the last good file out of the .bak, and the old save then loaded with every map as on a first visit: doors shut again | everyone | state-runtime.hpp state_commit, state_save_slot_inner |
| 2 | s4_stad, metro door "shitdoor": taking the fuse back out in Chapter 5 locked it for good (its box takes no second fuse). It stays open once the fuse was placed, also in older saves | everyone | state-runtime.hpp stad_door_frame |
| 3 | The Chapter 5 fuse was taken away on s4_subway1st1_e0 when that map's state was missing. Not once the players have been in the metro | everyone | coop-runtime.hpp carry_frame |
| 4 | The recorders of s4_start refused every save with 3 or 4 players, and players 3 and 4 could not be restored there, which also blocked saving | 3-4 | checkpoint-runtime.hpp |
| 5 | A player who is not in the loaded save counted as loading until the next map: his pickups were lost there, no arrival autosave, no shared keys, no weapons from the host. He starts after 5 s (60 s while a saved player is still missing) | 2-4 | checkpoint_newcomer, catch_up_frame |
| 6 | A player who took the slot of one who had left a loaded save counted as restored and got nothing | 2-4 | player_slot_fresh |
| 7 | A small room had no free spot for players 3 and 4: they stayed behind, in a scene's dark room for example. With collision off they share the spot | 3-4 | world-runtime.hpp land_player |
| 8 | The choice of the Doctor's weapon by one player was undone by the next player's old value | 2-4 | story-runtime.hpp story_adopt |
| 9 | The Doctor and the wheelchair Simon kept aiming at a player who had left when one player, or nobody standing, remained | 2-4 | coop-runtime.hpp boss_aim_present |
| 10 | A player still loading when a boss bar appeared never saw it | 2-4 | boss_bar_lookup |
| 11 | DownPour gave 50 health (75 alone) at every map change; a save made in DownPour kept Hard for a host who had chosen another difficulty | everyone | downpour-runtime.hpp |
| 12 | A rejoin on a chapter's start map gave the chapter's weapons again and moved the player back to the start | 2-4 | session-runtime.hpp chapter_frame |
| 13 | Most refused saves were told in the console only; they are shown on the host's screen | host | checkpoint_save |
| 14 | An interrupted Install could leave a cut-off cof_coop.exe that no later Install repaired | everyone | find-cof.ps1 Install-CofCopy |

Point 1 is a proven way to lose the doors after a load. Whether it was the one in Katz's report of 2026-12-25 is NOT known: that save and log are on another PC.

## Added the same day (Katz: "add 3 and 4")

- Steam closed: Start-CofGame opens Steam (-silent), waits up to 90 s for the sign-in (Steam's connection_log.txt, or ActiveUser going from 0 to an account), then starts the 4 GB copy directly. Not signed in by then: nothing starts, the launcher says what to do. Before, the game went through -applaunch: 2 GB, no word about it. Tried with stand-ins only, Steam was not closed for it.
- Same version, newer build: release.json has coopFixes.built. With equal version numbers the launcher reads that one file out of the ZIP on GitHub (HTTP Range, about 100 KB) and offers the update only when it was made later. files\build-check.txt remembers a package that was not newer. Launchers before v1.0.0 cannot do this.

## Checked

- Backtracking doors: all 21 lock switches (cof_interdooronoff) of the served maps. Only the one of point 2 can lock a way back again; the others run once. The asylum keypad is fine.
- Ending choices (roof boss, P345 given, package, the Doctor's weapon): shared by all, kept over saves, loads, map changes, game overs and rejoins. Only point 8 was wrong.
- 4 GB: 18 of the 20 native suites pass with their memory above 2 GB (all but probe and relay, not set up for it). The whole game above 2 GB was not tried.
- Bosses: see the end of BOSS_REVIEW.md.

## Left as it is

- A key used while its owner was away can come back with his rejoin. It takes a slot, nothing more.
- Rain that a script switched is not drawn again after a revisit or a load. Cosmetic.
- host-story-coop.ps1 without -MenuOnly asks for 2 players. Developers only; the launcher always uses -MenuOnly.
- The host whose game stops at the first picture of a map (NEXT_SESSION.md, v0.14.3 point 10): cause still open.

## Tests

All 20 native suites pass (also on the packed adapter b1f80068...). Node: 250 pass, 0 fail, 25 skipped. New cases in test-checkpoint-runtime, -mapstate, -qol2, -story, -world and memory-4gb. In the game: steps 210-220 of V010_TEST.md.
