# Cry of Fear co-op v0.13.2 (2026-12-22): the statue park's gate stays open

v0.13.1 plus the item below. Maps are byte-identical to v0.13.1. This change has not been tried in the game yet.

| Area | Change |
|---|---|
| Locked in the statue park | On the way back for the two fuses, players who walked from the gardens into the park with the statue puzzle could land behind its locked gate, with no way back. The gate's key belongs to Chapter 3, and in single player the gate stays open after that. It was shut again when the park's progress had been lost (by an older version, or in a game started at Chapter 4). The gate is now open once you have been on the other side of it, also in saves you already have: load the save, or walk back to the gate |
| Two more doors of this kind | The city door that the blue key opens, and the park door to the roofs, now also stay open once you have been behind them |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.13.2 |

## Tests

scripts/audit-v0131.mjs: all 194 maps read for doors that need a key and lead to another map; the three doors above are where the code expects them, and each is only reached from behind after it was opened. test-world.cpp: the gate opens for players who came from the other side and in a save made inside, and stays shut on the first visit in Chapter 3. 19 native suites and the Node tests pass. Nothing was run in the game.

Also in this version: menu credit v0.13.2, launcher 0.13.2.
