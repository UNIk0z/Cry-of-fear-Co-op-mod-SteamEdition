# Faster level changes for Steam friends (v1.1.2)

The wait between two maps with friends who join through Steam. The new times come from a test program that runs the game's network code, not from a game session.

## Where the time went

One host's logs of 30 and 31 December 2026 (v1.1.0, one friend through Steam, ping about 120 to 140 ms):

| What | Time |
|---|---|
| Everyone waits for the friend (`LOADWAIT released`, 193 level changes) | 5.1 s in the middle, 4.1 to 8.7 |
| The host's map is loaded (`RELAY the host's map loaded`) | 0.42 s in the middle |
| The host sees the first picture (`FRAME`) | 1.0 s in the middle |

The friend's packet headers (`RELAY NET`) show the rest. The engine sends a joining game the map's data in pieces of 1024 bytes and waits for the answer to each piece before the next. At that ping it is about 0.2 s a piece, and there are more than a dozen.

## The change

- `native/rc4/loading-runtime.hpp` (host only): the next piece of a message goes out without waiting for the answer to the one before.
- `relay.hpp` `ordered()`: while a friend's game loads, everything from the host's game to him goes through Steam reliably (complete and in order). That is what makes the waiting unnecessary. Plain UDP can lose a piece, so players who join by address keep the engine's way.
- Kept: the wait for the first piece after "new", the wait for the last piece of every message, and everything once he is in the game. The reasons are in the header of loading-runtime.hpp.
- Fallback: a friend whose game asks for the same map twice gets the engine's own way for the rest of the session. `sc_fastload 0` in the host's console turns it off for everyone.
- The pinned hw.dll only. No detour and no change of the engine's code: it writes two fields of the engine's record of the joining player (`reliable_length`, `send_message`).

## Measured on the engine's own network code (test-loading.cpp, pinned hw.dll, made-up message sizes that give the measured time)

| Ping | Engine alone | Now |
|---|---|---|
| 10 ms | 1.28 s | 0.98 s |
| 60 ms | 2.59 s | 1.37 s |
| 140 ms | 4.04 s | 1.61 s |
| 300 ms | 7.36 s | 2.72 s |

That is the friend's data only. The wait everyone sees is about 1 s longer (his HUD settles), so about 5 s should become about 2.6 s at 140 ms. This is a calculation, not a playtest.

Checked there too: another message queued in the middle, the map changing again in the middle, a host at 30 FPS, messages of 1 to 30 pieces, and both games disagreeing about the reliable bit. Nothing was lost or mixed up, and leaving out either rule breaks it. With 3% lost packets and no complete link it fails in 6 of 20 (the engine alone in 2 of 20).

## Left as it is, on purpose

- The 1 s before a player's HUD counts as ready (`hudDue`): notes, items and the release of the wait depend on it.
- Doors waiting for everyone, the opening scenes' wait for joiners, the 15 s and 60 s limits: they only run as long as somebody is missing, so they end earlier by themselves.
- The friend's game runs at 30 FPS while it connects (engine): about 0.1 s in all now.

## To test

1. Host and friend through Steam, several level changes. The host's log has `LOADNET player=2 has the map's data N s after his game asked for it (M pieces sent ahead)` for each, beside `LOADWAIT released ... N s`.
2. A friend joining from the menu in the middle of a map.
3. Three or four players, one level change.
4. If a friend ever gets "retrying connection" while loading: the host's log, then `sc_fastload 0` and the same place again.
