# Cry of Fear co-op v0.12.1 (2026-12-06): joining by IP works again with Steam friends on

v0.12.0 plus the items below. Maps are byte-identical to v0.12.0.

| Item | Change |
|---|---|
| Joining by IP | With the Steam friends option on (the default), the host's game ran as a LAN server for the Steam relay, and the engine turned away every player from outside the local network: joining from the server browser, from Steam's Join Game, over Radmin VPN or through a forwarded port ended with "LAN servers are restricted to local clients". The host now lets those players in too, so the option no longer decides who can join by IP. On a new install its label reads "Steam friends join from the Join page (IP joins work too)" |
| Steam lobby | A host who restarts the server with a different player count gets a new Steam lobby, so the Join page counts the free places right |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.12.1 |

The server browser and Steam's Join Game connect by IP address, so they need the host's port reachable: a forwarded port 27015, a VPN such as Radmin, or the same local network. Without that, a friend clicks Join on the co-op main menu: the Steam Friends page goes through Steam and needs no open port.

## Tests

test-gamebytes.cpp: the engine's address check in the game's own hw.dll, patched (with sv_lan 1 every address may join) and put back; sv_lan 0 keeps the game's checks. test-relay.cpp: the same server keeps its lobby, a restart with another player count opens a new one.

Also in this version: menu credit v0.12.1, launcher 0.12.1.
