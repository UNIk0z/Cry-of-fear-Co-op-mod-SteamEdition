# Cry of Fear co-op v0.14.1 (2026-12-23): the way back through the tram, the metro's fuses, DownPour

v0.14.0 plus the items below. Maps are byte-identical to v0.14.0. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| Going back for the second fuse (s4_buscity) | When you come back from the city, the tram's window is broken and the unseen wall behind it is gone. Before, both could be shut again and only opened from the other side, so there was no way back. It also works in a save you already have: load it, and the way opens within a second |
| Apartments, third floor (s4_apartment3) | The door a Faster breaks through could be shut again in the same way for players who come up from the lower floor. It is open for them now |
| Chapter 5, the metro door with the two fuses (s4_subway2st1) | Both fuses are always in their sockets when Chapter 5 begins, also when you got past that door another way (a typed changelevel, Chapter 5 from the chapter list, a save where the sockets are empty). If you took them out and nobody has them any more, you get them back on that map. In Chapter 4 the door still needs both fuses |
| Flashlight on F | The game does less unneeded work for each flashlight, which should reduce the FPS drop when it goes on. Every flashlight still costs some FPS |
| DownPour: "Server shutting down" | When the Pursuer appeared, the host's server could shut down and everyone was thrown out. His DownPour look is now loaded together with the map |
| DownPour: enemy health | Enemies have the health of Hard instead of Nightmare (a zombie 70 instead of 110), bosses too. Their hits stay as strong as on Nightmare. Enemies you already met in a save keep the health they had |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.14.1 |

The way back and the fuses are handled by the host's PC. The flashlight change works in each player's own game.

## Tests

test-mapstate.cpp: the tram and the apartment door, shut on the first way through, open for players from behind, in a state saved while they were shut, untouched when the event has played. test-world.cpp: the two sockets in Chapter 4 and Chapter 5, empty, half filled, on a map that started again, fuses lost, held, on the floor or at the gate. scripts/audit-v0141.mjs walks the 80 story maps from every arrival and lists what stays shut on the way back. test-qol2.cpp: the Pursuer made in play with an engine that refuses a late model, and the DownPour health and hits. test-gamebytes.cpp runs the game's own light function before and after: the same lights, 0 instead of 100 unused traces. 19 native suites and the Node tests pass. Nothing was run in the game.

Also in this version: menu credit v0.14.1, launcher 0.14.1.
