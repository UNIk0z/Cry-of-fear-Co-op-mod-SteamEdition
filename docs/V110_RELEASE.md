# Cry of Fear co-op v1.1.0 (2026-12-30): Sophie, David and Dr. Purnell; resolution

v1.0.0 plus the items below. Maps are byte-identical to v1.0.0. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| Player Model | Sophie, David and Dr. Purnell come after Simon and his outfits, each with a picture. A player's wish |
| Their models | Install builds them from the player's own game files (the cutscene models), on Simon's player skeleton. They have his poses, the dual wield poses and the ladder climbs. No game model is in the package |
| Older versions | While somebody in the game does not have the three models, everyone sees Simon instead, and the player who picked one is told why |
| Hands | "Same as the model": David has the Leatherhoff sleeve, the other two have Simon's |
| Changing the resolution | Applying a resolution in the settings restarts the engine inside the running game. The mod left the old game DLL loaded then, with settings that pointed into freed memory, and that could close the game. It is unloaded with the mod now, as without the mod. Windows and Linux |
| Linux: 640x480 | When no resolution was picked yet, Run starts the game at the screen's resolution once. A resolution you picked is left alone |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v1.1.0 |

## Limits

David's model is an older, simpler one than the others: the game has no better one. The three speak with Simon's voice.

## Not proven

Whether the settings fault was the only reason a Linux player's game closed when he changed the resolution (LINUX_RESOLUTION.md).

## Tests

22 native suites (new: restart) and the Node tests pass. The models were checked against the engine's limits and in offline pictures. Nothing was run in the game. Test steps 234-242 in V010_TEST.md.

Also in this version: menu credit v1.1.0, launcher 1.1.0.
