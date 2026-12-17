# Cry of Fear co-op v0.12.5 (2026-12-17): joining Steam friends, stuck on arrival, flares, phone, Glock light, ladders

v0.12.4 plus the items below. Maps are byte-identical to v0.12.4. The Steam friend join was tried in the game by Katz and a friend (2026-12-16) and worked; none of the other changes has been tried in the game yet.

| Area | Change |
|---|---|
| Joining a Steam friend | v0.12.4 still ended with "The host stopped answering". Valve's relay network got stuck fetching its setup: Steam delivers that setup, and the link signals, through a message queue that the game itself has to read, and nothing in Cry of Fear reads it. A test program outside the game, with the game's own Steam files, showed the relay coming up in 8 seconds while that queue was read, and stuck exactly like in the game when it was not. The co-op mod now reads it while the relay is in use |
| Steam's Join Game | Steam's "Join Game" on a friend now connects (it goes through Steam for a friend hosting co-op) |
| Logs | The co-op log says when the relay network changes state; "relay network 100" means it is ready |
| Stuck when joining | A friend who joined through Steam arrived inside something and could not move until he pressed K. For the first 20 seconds on a map, a player found inside the world, a prop or a teammate (with collision on) on two checks a second apart is moved out the way K does it. Not while down, in a cutscene, on a ladder, frozen or in the load wait |
| Flares | A flare burning in a player's hand lit only his own screen: the game draws a teammate's light only for the phone, the Maglite and the Glock light. A player holding a burning flare is now sent to the others with the game's own flare light (the red, flickering light the sledgehammer Book Simon carries), so everyone sees it. A thrown flare already lit for everyone |
| Phone battery | Putting the battery on the phone in the inventory only marks the phone as waiting: the game swaps the battery only while the phone alone is in the hand, so with the phone in the left hand of a dual wield, or another weapon out, nothing happened. And after the swap the game never switches the phone light back on. Now the phone comes out by itself while a battery waits (never over a burning flare, which the game would throw away), and a phone that was in light mode gets its light back when the battery is in |
| Phone after the battery | The phone dies on s4_subway1st1 and its only battery lies by the Doctor's gate on s4_subway2st1. On every map after that (subway2st2, subway2st3, the sick subway maps, the bus city, the train and the rest of the story), and on any map before the subway, a phone that is still dead (from a save, a level change, or a battery that never went in) now gets its battery put in the game's own way, so it works again |
| Glock flashlight | The Glock with the flashlight attached lost the flashlight on every load, level change and respawn: saves kept the weapon but not the upgrade. Saves now keep it (save format 9; older saves still load, without it) |
| Ladders | On the tall subway ladders the climber sometimes saw no climb while his partner saw him go up or down. The climber's game shows the climb only through the climb's camera model, and that model was sent to him only while it was in his view of the map: he stays at the foot while the camera rises up the shaft. The climber's own climb camera is now always sent to him |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.12.5 |

A host who is not on your Steam friends list, or an IP you type in the console, still needs the host's port reachable: a forwarded port 27015, a VPN such as Radmin, or the same local network.

## Tests

test-qol2.cpp: a battery combined while the Glock is held takes the phone out after half a second, once every 3 s at most, not while a lit flare is held (it is after the flare burns out); when the swap is done a phone in light mode gets light bit 1, a phone in text mode none, logged once; a dead phone is marked as waiting for its battery on s4_start and s4_subway2st2, not on s4_subtunnel1 (between the phone's death and the battery). A teammate with FlashFlags bit 16 is sent with renderfx 68 to the others (over the far outline), not in his own packet, not while down, and a game effect already on his model stays. test-checkpoint.cpp: schema 9 round trip, a schema 8 file loads without the taclight. test-checkpoint-runtime.cpp: the taclight is read with the weapons and put back on the restored Glock. tests/v013.test.mjs: the arrival check, the packet hooks, the battery and the ladder camera wiring.

Also in this version: menu credit v0.12.5, launcher 0.12.5.
