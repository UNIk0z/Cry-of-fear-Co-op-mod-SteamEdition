# Cry of Fear co-op v0.14.3 (2026-12-27): three and four players, alt-tab, a better host log

The second build of 2026-12-27; the first, a test build, had no "Water memory" row and a shorter host log. v0.14.2 plus the items below. Maps are byte-identical to v0.14.2. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| End of the prologue with 3 or 4 players | The train scene ends in a room whose exit waited for every player, but only two were moved there, so the game stood still in the dark. Now everyone is moved and the next map loads. If someone leaves during the scene, the others go on |
| Opening scenes with 3 or 4 players | The scenes at the start of s4_nightmare and s4_start wait until everyone who is joining is in, 60 seconds at most. Before, they started at the second player, while the others were still loading |
| Alt-tab and the menu | A player who alt-tabs with his menu open, whose game closes, or who is still loading no longer keeps the game paused for the others. A menu open in front of a player still pauses the game, as before. Every player needs v0.14.3 for this |
| Skipping scenes | The vote to skip no longer waits for a player who is in another window |
| Water memory | The game reserved memory for its water that it never used, about 32 MB at 2560x1440 and 64 MB at 4K. It no longer does. This is a possible fix for the host's game that stops, not a proven one |
| Host log | New lines say when the first picture of a map is drawn (`FRAME`), that the game stands still and where (`STALL`), which graphics or sound driver had a fault or which memory reservation failed (`FAULT`), how much memory is free (`MEMORY`), and each step of the game's screen setup (`HUDINIT`) |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.14.3 |
| Installing over the first v0.14.3 | Install replaces it and says "Found co-op v0.14.3 (an earlier build)". Both builds are called v0.14.3 in the menu; only the second one writes `MEMORY at the map's start` to the host log at every map |

## Not proven fixed: the host's game stops when a map starts

One host's game stopped right after the map loaded, four times, on cof_campaign_story4 and s4_start, before anyone else was in. The cause is not known. It stops while the game sets up its screen, and the water memory above is one suspect. The log now names the step.

If it happens again: wait 70 seconds before closing the game, then send the newest `rc4-*.log` and any `crash-*.dmp` from `Cry of Fear\cryoffear\storycoop_logs`, and `Cry of Fear\qconsole.log` before starting the game again. Then try once with 2 players in Create Server and say whether that works.

A door that changes the map still waits for a player who is alt-tabbed.

## Tests

test-party.cpp: the end of the prologue with one to four players, also with one who leaves. test-session.cpp: the pause with three and four players (alt-tabbed, dropped, loading), the new log lines. scripts/audit-party.mjs went through all 194 maps for exits and moves made for two players: 3 affected, all covered (PARTY_AUDIT.md). 20 native suites and the Node tests pass. Nothing was run in the game. Test steps 197-204 in V010_TEST.md.

Also in this version: menu credit v0.14.3, launcher 0.14.3.
