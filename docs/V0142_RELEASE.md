# Cry of Fear co-op v0.14.2 (2026-12-25): the way back for the fuses, unseen walls, the same speed for both, melee, the lantern

v0.14.1 plus the items below. Maps are byte-identical to v0.14.1. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| Going back for the fuses (s4_park3) | The two park cabins that lead back to the map with the giants stay open once you have been through, also after a save and a load. It also works in a save where they are already shut: load it and walk up to them. On a first playthrough they still open the usual way |
| Unseen walls at monster entrances | 17 unseen walls on 12 maps, which waited for a player to set off a monster's entrance, are gone from the start, so nobody is held behind them. The one behind the sledgehammer in the metro (s4_subway2st3) is one of them. The monsters still come in |
| Walking speed | Everyone walks and runs with the host's speed. Before, each PC used its own setting, and a little was lost depending on the frame rate. A player's own settings file is not changed |
| Stamina | The bar drains and fills at the same rate for everyone, whatever the frame rate. That is a little faster than before |
| Melee | A swing with a one-handed weapon or the fist counts against the monster where the player sees it, as shots already did. Damage and reach are unchanged |
| Two players dual wielding | Each swing counts from the player who made it. Before, the game kept one record for all players |
| Lantern | A teammate's lantern looks like a lantern, not a phone, and lights the place around him. The flare and the Maglite beside a weapon also show as what they are |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.14.2 |

The way back and the walls are handled by the host's PC. Speed and the lantern need the new version on both PCs.

## Tests

test-world.cpp: the park cabins, shut on a first visit, open after a load, in a save made while they were shut, and with a fuse in a bag; the walls gone from the start. scripts/audit-appear-walls.mjs lists the walls from the served maps. test-gamebytes.cpp, test-qol2.cpp, test-story.cpp: speed, stamina, swings, the dual wield record, the lantern's model and light. 19 native suites and the Node tests pass. Nothing was run in the game. Test steps 185-196 in V010_TEST.md.

Also in this version: menu credit v0.14.2, launcher 0.14.2.
