# Cry of Fear co-op v1.1.2 (2027-01-01): faster level changes, joiners' items, the valve fight

v1.1.1 plus the items below. Maps are byte-identical to v1.1.1. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| Level changes with Steam friends | The game sends a loading friend the new map's data in small pieces and waits for an answer to each. The host now sends the next piece without that wait. At a ping of 140 ms the data took 1.6 s instead of 4.0 s in a test program that runs the game's network code. `sc_fastload 0` in the host's console turns it off. Joins by IP address work as before. See [LOADING_SPEED.md](LOADING_SPEED.md) |
| Joiners' items after a door | A friend's game could be taken for an unknown player for a moment on every new map, and got the items he had one door earlier: a dropped weapon was back, a fuse gone, a used syringe unused. The host now waits for the answer that says who he is (10 s at most) |
| Valve fight in endings 1 to 3 | Skipping the scene before the fight also ran out the fight's timer, so no enemies came from the gates, and the autosave kept it that way. The skip leaves that timer alone. A valve that is placed is taken from the other players too, so two can't be used in one wave. In a save that is already stuck, the players are given a valve after about 12 s |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v1.1.2 |

## Tests

23 native suites and the Node tests pass. Nothing was run in the game. Test steps 248-257 in V010_TEST.md.

Also in this version: menu credit v1.1.2, launcher 1.1.2.
