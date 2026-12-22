# Cry of Fear co-op v0.13.1 (2026-12-22): going back and loading keep your progress; the flashlight flicker

v0.13 (all six builds) plus the items below. Maps are byte-identical to v0.13. None of these changes has been tried in the game yet.

| Area | Change |
|---|---|
| Story steps that could be undone | 13 story steps were stored with a switch that flips each time: when the scene or button behind one played a second time (a replay, a restart), the step was undone, and what waited for it on another map stayed shut. They now only ever switch on: the planks and the snow of the bus map, the power after the college, the fuse door of the stadium and the park, the rain, the boiler, a subway door, the video, Simon's room, Sophie's scene on the roof and three ending steps. A save that already has one of them undone gets it back on the next map load |
| Things left on a map | Leaving a map, or loading a save, lost everything that had appeared while playing except monsters: a key a monster dropped (the class key of the harbour, the entrance key of the park, a fuse), a key dropped because the bag was full, and weapons on the floor. They are now there when you come back |
| Events cut off by leaving | A trigger with a delay was used up at once, so leaving or saving in those seconds lost what it was about to do. It now carries on when you come back or load |
| A map that could not be stored | If the state of a map could not be stored when you left it, the map started from the beginning on the next visit. It now goes back to how you left it the time before |
| A teammate's flashlight | The beam flickered whenever your teammate looked up or down. It was drawn with three different angles in turn. It now follows the smooth angle his body is drawn with |
| Closing the game | The game crashed when it closed after playing with Steam friends. While closing, the server browser shut Steam down first, and the co-op mod was still using it. The mod now stops before any part of the game shuts Steam down |
| Story keys an older version lost | If nobody has a story key any more, it lies nowhere, and every lock for it is still shut, it comes back a few seconds after the map starts: at the place where it was found, or in your bags if it came from another map (the ladder, the back door key, the screwdriver, the blue key of the city). A key that was already used does not come back. In a save from an older version, a key that a dead monster had left lies there again; if you had used it already, that one is a spare |
| Continue from a slot | Starting slot 4 or 5 directly from the host script was refused; only 1 to 3 worked. All five work now. The menu was not affected |
| Old saves in the last sewer | In a save from before v0.10.6, the key you cut free after Mace was out of reach. It is at its place again |
| Saves | Saves from older versions work. Enemies and doors that an older version had already reset in a save stay reset |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.13.1 |

## Tests

scripts/audit-v0131.mjs: all 194 maps read for story flags that are only toggled (13, all covered) keys monsters leave, and the four keys that are used on another map. test-mapstate.cpp: a dropped key, a weapon on the floor and a delayed event come back on a return, and what must not come back does not (a weapon in a bag, a pickup's copy, a burning flare, an event that leaves the map); the player behind a delayed event; a visit that cannot be stored. test-ladder.cpp and test-checkpoint-runtime.cpp: the story flags. test-world.cpp: a lost key comes back once, and not when a player has it, it lies on a map, or a lock for it was opened. test-session.cpp: every module that shuts Steam down is found. test-gamebytes.cpp: the flashlight change against the game's own client.dll. 19 native suites and the Node tests pass. Nothing was run in the game.

Also in this version: menu credit v0.13.1, launcher 0.13.1.
