# Cry of Fear co-op v1.1.1 (2026-12-31): Steam joins, respawns, the telescope

v1.1.0 plus the items below. Maps are byte-identical to v1.1.0. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| Steam join, "kicked by Unknown" | A friend who left while the map was still loading left his address on his slot. Every later join through Steam was taken for that old link, and the host's game kicked it until the host restarted. An address now belongs to one connection |
| Respawn during a ladder climb | A player who respawned while his partner climbed was held as if a cutscene ran: black picture, no controls, and his items did not come back, until a level change. A climb no longer holds him |
| Respawn during a cutscene | The picture may stay black until the scene is over. Then controls, HUD and items come back |
| Telescope in the asylum | The game has one on/off switch for all players, so a second player locked the first one in. Several players can look through it now, and each one leaves on his own |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v1.1.1 |

## Open

Linux players reported that only a virtual network works for joining, and that the game runs slower. The Steam join fix may help with the first one; there was no log from a Linux player.

## Tests

22 native suites and the Node tests pass. Nothing was run in the game. Test steps 243-247 in V010_TEST.md.

Also in this version: menu credit v1.1.1, launcher 1.1.1.
