# Cry of Fear co-op v0.12.0 (2026-12-06): Steam friends join through Steam, a stronger DownPour, tougher enemies

v0.11.2 plus the items below. Maps are byte-identical to v0.11.2.

| Item | Change |
|---|---|
| Joining Steam friends | The host's Steam friends join through Valve's relay network: no port forwarding, no VPN, and only the host's Steam friends get in. Who can join is a Create Server option, "Steam friends join via Steam (off: by IP, e.g. Radmin VPN)" (`sc_friends`), on by default; the window keeps the last choice. On, the server runs as a LAN server for the relay, and the engine turns away players joining by IP from outside the local network; off, players join by IP address as before (Radmin VPN, a forwarded port). Friends type `sc_friends_list` in the console, then `sc_friends_join <row>`; `sc_friends_stop` ends it. The relay core is adapted from CoFLink by Mhdshehri (MIT license) |
| Saves | Players are known by their Steam account: the engine's ID on a direct join, the relay's for a friend who joined through it, the game's own Steam client on a LAN. Saves from earlier versions still find every player. Two games on one Steam account are told apart by an install ID (cryoffear/storycoop_id.txt) |
| DownPour storm | It used to stay calm while any player was under 35 health and started over on each map. Now a player newly hurt or down eases it for 45 s, once; each peak raises how strong it stays between peaks; it carries on to the next map (a game over, a new game or a load starts it calm). The rain sound follows the storm |
| DownPour enemies and bosses | Each has its own DownPour textures: colours drained, blood a deeper red, faces slightly warped. The installer builds them from the player's own model files (models/..._dp.mdl). Used only while DownPour is on. Monsters are only slightly darker than in v0.11 |
| Enemies | Regular enemies have 10% more health. Bosses are unchanged |
| Limp | The limp under 25 health is a server option, off by default ("Limp when low on health (under 25)", `sc_limp`) |

Everyone in a DownPour game needs v0.12.0 installed: a player without the DownPour textures may not be able to join a host who has them. An unchanged storycoop_server.cfg from v0.10.9 to v0.11.2 is replaced once to add the `sc_limp` line; an edited one is kept.

## Tests

test-qol2.cpp: the storm builds while a player stays hurt, each peak lifts the rest, the storm carries across maps (not after a game over, a new game or a load), the rain bed volume, enemy health x1.1 (not bosses), the DownPour models (precached with the game's model, every monster and boss gets its copy, a non-monster does not, DownPour off: the game's own). test-world.cpp: the limp off by default and on with `sc_limp 1`. test-relay.cpp and test-checkpoint-runtime.cpp: the relay and the Steam account keys. tests/downpour.test.mjs: the model list, the colours, the face warp and the same steps in both installers.

Also in this version: menu credit v0.12.0, launcher 0.12.0.
