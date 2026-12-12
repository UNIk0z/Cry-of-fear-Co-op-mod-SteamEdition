# Cry of Fear co-op v0.12.4 (2026-12-12): joining Steam friends through Steam

v0.12.3 plus the items below. Maps are byte-identical to v0.12.3.

| Area | Change |
|---|---|
| Joining a Steam friend | A friend joining from the Steam Friends page, the server browser or Steam's Join Game waited at "joining" for ever. Valve's relay network never started inside the game: Steam moves it forward only when a game calls one of its periodic functions, and the Cry of Fear engine never makes that call. The co-op mod now makes it while the relay is in use, so the link to the host can come up |
| Logs for a link that waits | The relay status lines in the co-op log now also say whether Steam's network setup and its relays are ready (numbers only) |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.12.4 |

A host who is not on your Steam friends list, or an IP you type in the console, still needs the host's port reachable: a forwarded port 27015, a VPN such as Radmin, or the same local network.

## Tests

tests/relay.test.mjs: the call sits on the game's main thread (the 50 ms timer that already reads R), never on the relay thread, only while the relay is up; its interface slot matches the Steamworks SDK 1.57 headers; the status lines carry numbers only.

Also in this version: menu credit v0.12.4, launcher 0.12.4.
