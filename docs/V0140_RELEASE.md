# Cry of Fear co-op v0.14.0 (2026-12-22): back after a crash with your items and your place, a flashlight on F

v0.13.4 plus the items below. Maps are byte-identical to v0.13.4. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| Your game crashes and you join again | You get back the items you had and stand where you last stood safely on that map, also when you were dead or being killed at the crash. You come back alive, with the health of a fresh player |
| Joining again right away | The host's game kept your old player for up to a minute. Until it was gone you got nothing back, and in a game for two the host was full. The old player is now removed as soon as your old connection is gone, or when you are back and it has been silent for 5 seconds |
| After loading a save | On the map a save was loaded on, you get what you had at the crash, not what the save had |
| Crash right after a respawn | What you carried before the respawn counts, not the empty bag |
| Flashlight on F | New host option, off by default: "Flashlight on F" in the Create Server window, or `sc_flashlight 1` in storycoop_server.cfg. Every player gets the game's own co-op flashlight on the F key, beside the phone and the weapon lights. Teammates see its beam |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.14.0 |

All of this runs on the host's PC, so the host must have v0.14.0.

If everyone was dead when you crashed, the map restarts as always: you come back with what the team restarted with.

An unchanged storycoop_server.cfg is replaced once to add the `sc_flashlight` line; an edited one is kept. The Create Server window's own file is replaced once too, so its last choices go back to the defaults.

## Not in this version

What stopped the game in the first place is not found. On 2026-12-22 at 15:07 it froze right after a death, and Windows kept no report of the freeze. If it happens again, keep the newest files of cryoffear\storycoop_logs from both PCs.

## Tests

test-checkpoint-runtime.cpp: a player killed and gone, back in the same place in the list and in another one, on a map a save was loaded on, back while his old player still stands there, a crash between a respawn and the return of his items, a link that is gone after a level change, other players left alone. test-session.cpp and test-story.cpp: the F flashlight, on, off, refused by the game, down, beside the phone's light, as teammates see it. 19 native suites and the Node tests pass. Nothing was run in the game.

Also in this version: menu credit v0.14.0, launcher 0.14.0.
