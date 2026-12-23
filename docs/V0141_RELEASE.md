# Cry of Fear co-op v0.14.1 (2026-12-23): the Doctor, the last boss, respawn, the tram and the metro's fuses, DownPour

v0.14.0 plus the items below. Maps are byte-identical to v0.14.0. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| Screen after a respawn | The map's fog, rain, grey and blur, DownPour's faded colours and your own black and white come back after a respawn or a rejoin |
| s4_forest6, the pits | Whoever falls into a pit under the hatches is back beside a teammate after about 2 seconds. Before, he could not respawn there |
| s4_forest6, the hatches and the door | The first player at the foot of the shaft, below the last hatch and behind the exit door brings everyone who is still behind. The host option that turns teleports off turns this off too |
| Flashlight on F and collisions after a rejoin | What an old connection could leave behind is cleared when a player joins. The cause of the report is not proven: if F still does nothing, the host's log now says why |
| The Doctor (s4_attic) | He aims from his gun at each player he can see, in turn, and only the player his shot meets is hurt. He no longer hurts the host through the wall. Reached with a typed changelevel, he has the P345; before, he never started to fight and could not be hurt |
| After a death in a boss fight | Everyone starts the next try with at least 50 health |
| The number plate (s4_asylum1) | Both halves also come after dying, loading a save, or leaving the map and coming back |
| Ending 4, the last boss | You see your teammate in the wheelchair with head, arm and pistol, and you hear his shots |
| Melee weapons | 50% more damage on co-op maps, at every difficulty, fists too. The nightstick needs 5 hits instead of 7 for a zombie on Hard. The original single-player game is unchanged |
| Lantern, flare and Maglite | You see them in your teammate's hands: the lantern and the flare alone or together with a one-handed weapon, the Maglite together with one |
| Pistol missing beside the phone | The cause is not known. If the weapon beside the light goes off in your own hands, the game turns it on again after half a second. The log now says what each player's game shows |
| DownPour: the figure in the fog | A frightened player who sees a teammate who is not there now sees Simon or that teammate's outfit, not the police officer |
| Going back for the second fuse (s4_buscity) | When you come back from the city, the tram's window is broken and the unseen wall behind it is gone. Before, both could be shut again and only opened from the other side, so there was no way back. It also works in a save you already have: load it, and the way opens within a second |
| Apartments, third floor (s4_apartment3) | The door a Faster breaks through could be shut again in the same way for players who come up from the lower floor. It is open for them now |
| Chapter 5, the metro door with the two fuses (s4_subway2st1) | Both fuses are always in their sockets when Chapter 5 begins, also when you got past that door another way (a typed changelevel, Chapter 5 from the chapter list, a save where the sockets are empty). If you took them out and nobody has them any more, you get them back on that map. In Chapter 4 the door still needs both fuses |
| Flashlight on F | The game does less unneeded work for each flashlight, which should reduce the FPS drop when it goes on. Every flashlight still costs some FPS |
| DownPour: "Server shutting down" | When the Pursuer appeared, the host's server could shut down and everyone was thrown out. His DownPour look is now loaded together with the map |
| DownPour: enemy health | Enemies have the health of Hard instead of Nightmare (a zombie 70 instead of 110), bosses too. Their hits stay as strong as on Nightmare. Enemies you already met in a save keep the health they had |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.14.1 |

The way back and the fuses are handled by the host's PC. The flashlight change works in each player's own game.

## Tests

test-mapstate.cpp: the tram and the apartment door, shut on the first way through, open for players from behind, in a state saved while they were shut, untouched when the event has played. test-world.cpp: the two sockets in Chapter 4 and Chapter 5, empty, half filled, on a map that started again, fuses lost, held, on the floor or at the gate. scripts/audit-v0141.mjs walks the 80 story maps from every arrival and lists what stays shut on the way back. test-qol2.cpp: the Pursuer made in play with an engine that refuses a late model, and the DownPour health and hits. test-gamebytes.cpp runs the game's own light function before and after: the same lights, 0 instead of 100 unused traces.

test-pp.cpp, test-qol2.cpp: the screen effects, the wheelchair, melee damage, the figure in the fog. test-world.cpp: the pits, the hatches, the number plate. test-session.cpp, test-story.cpp: a new player in an old slot, the Doctor's weapon, the lights in a teammate's hands. test-checkpoint-runtime.cpp: health on a boss retry. 19 native suites and the Node tests pass. Nothing was run in the game. Test steps 169-184 in V010_TEST.md.

Also in this version: menu credit v0.14.1, launcher 0.14.1.
