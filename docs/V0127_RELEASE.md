# Cry of Fear co-op v0.12.7 (2026-12-20): stuck on ladders, K on a ladder, the Join list

v0.12.6 (its second build) plus the items below. Maps are byte-identical to v0.12.6. None of these changes has been tried in the game yet.

| Area | Change |
|---|---|
| Locked on a ladder | The co-op mod looks up which climb camera holds a player by its place in memory. The game reuses that memory: the camera of one climb often stands where the camera of the last one stood. The mod could then find the old, removed camera first, take the new climb for finished and clear the ladder's climber. The ladder no longer had anybody to move or let go, so the player stayed frozen with his view on the ladder. Only cameras that still exist count now |
| K on a ladder | K refused on a ladder, or moved only the player's body while his view and the freeze stayed on the ladder. K now takes him off the ladder first (freeze, view, zoom, and the ladder itself, so it can be used again) and then moves him beside his partner. Without a partner to go to, he stands where he got on. It works for the host and for joiners, and also during the 10 seconds between two uses. Typing "stuck" in the chat does the same |
| Let go by itself | A player is now taken off a ladder when he goes down on it, when something moves him away from it, when the ladder has stopped moving his climb for half a second, or when W or S is held for 6 seconds and nothing moves. Waiting on a ladder without a key held is left alone |
| A cutscene during a climb | A cutscene that started while a player was on a ladder remembered the ladder's freeze as his own and gave it back at its end. It no longer does |
| Join list | A host whose Steam lobby did not open, or was lost when Steam reconnected, stayed off every friend's Join list. The lobby is now opened again. A Steam link that failed to start is tried again, and all Steam friends are looked at, not only the first 500. Whether this was the cause of the reported case is not known |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.12.7 |

A host who is not on your Steam friends list, or an IP you type in the console, still needs the host's port reachable: a forwarded port 27015, a VPN such as Radmin, or the same local network.

## Tests

test-ladder.cpp: a removed camera's memory used again by the next climb, whichever record comes first; every byte the ladder's Use leaves on a player undone, for the ladder and for its copy; each case of the check, and the cases it must leave alone; a scene and a keypad keep their view; a climber who leaves. test-qol.cpp: K and "stuck" on a ladder for the host and a joiner, for a running climb and for one the ladder lost. test-relay.cpp: the lobby cases. The main ladder fixture and the K fixture were seen failing without their fix.

Also in this version: menu credit v0.12.7, launcher 0.12.7.
