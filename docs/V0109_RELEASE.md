# Cry of Fear co-op v0.10.9 (2026-11-23, rebuilt 2026-11-29): respawn option, black boxes, third player

v0.10.8 plus Katz's requests of 2026-11-23. Maps are byte-identical to v0.10.8. **Nothing here has run in the game.** No new log came with the requests; the black-box review below is a reading of every place the adapter or the maps put a player, checked against the 194 served maps with a new audit (scripts/audit-v0109.mjs).

| Request | Change |
|---|---|
| "make revival (on by default) but also a toggleable option (off by default) in which the player loses his weapons after 60 second respawn delay" | Revive and respawn stay on. New host option **sc_loseitems** (Create Server window "Respawn takes your items (60 s wait)", storycoop_server.cfg), off by default. Off: as v0.10.8, jump respawns 30 s after going down and the items stay. On: the game's own rule, 60 s and the respawn takes everything. The notice says which, and goes once the player is up. |
| "third player crashes after joining" (2026-11-29) | Section 3: a late joiner got the running scene camera before his game was in; 15 maps without a co-op spawn for players 3/4 put them on info_player_start. |
| "make sure that the players never end up in black boxes aka review code in its entirety" | Every path that places a player was read (list below). Found and fixed: (1) a respawn put the player at the map's co-op spawns, which on 17 maps is a dark room left only by a trigger that is gone by then; (2) a player who appears in such a room later (late join, rejoin, a load) had no way out; (3) moves "beside the partner" could pick a partner who stood in a scene's staging room or in such a room; (4) a tape save kept the position of a partner who was watching a scene, so a load put him back in its staging room. |

## 1. Respawn: items kept or lost (sc_loseitems)

qol2-runtime.hpp `respawn_unlock_frame`. `sc_loseitems` is registered like the other host options and read every half second (`hostOptions.loseitems`, `lose_items_on()`). When a player goes down, `m_flCoopRespawnDelayTime` (+0x3D4) is brought down to 30 s (option off) or 60 s (option on, the game's own value from MultiplayerKilled). The countdown text is the same; the last line says "Press jump to respawn (you keep your items)" or "(you lose your items)". The native "(lose weapons)" notice stays held off in both cases, so the text always clears once the player is up (v0.10.8 behaviour). After the respawn the FallBack record (coop-runtime.hpp) puts the inventory back only with the option off and only when the respawn emptied it; with the option on nothing is put back (log `RESPAWN player=N back: items lost (sc_loseitems 1)`). Hardcore (`sc_norespawn 1`) and the 2 s fall respawn are unchanged. A game over still gives everyone what they had when they entered the map (the game's own restart rule); that is not a respawn.

## 2. Black boxes: what was reviewed

A black box is a closed dark room with no way out: the rooms the maps use to stage a scene or to start the players, and the space outside the map. Every code path that sets a player's position was read:

| Path | Where | Black-box risk | State |
|---|---|---|---|
| Respawn after going down | game, then FallBack (coop-runtime.hpp) | Co-op spawn = spawn room on 17 maps; far behind the team on many others | **Fixed**: moved beside the nearest free partner (below) |
| Fall respawn | `fall_frame` / `fall_back_frame` | Partner could be in a scene or a box | **Fixed**: same partner choice |
| Late join, rejoin, a load into a used spawn room | spawns, `checkpoint` landings | No way out once the room's one-shot trigger was used | **Fixed**: spawn-room rescue (below) |
| K (sc_unstuck), "stuck" in chat | qol-runtime.hpp, coop-runtime.hpp | Could move a player beside a partner in a scene's staging room or a box | **Fixed**: same partner choice |
| Late joiner moved beside the host | `catch_up_frame` | Host could be in a scene's staging room | **Fixed**: only while the host is free |
| Late arrival after a story teleport | `story_late_frame` | The moved player could be in his scene's staging room | **Fixed**: only while he is free |
| Tape save / arrival autosave | `checkpoint_save` | A partner watching a scene was saved at his staging-room spot | **Fixed**: he is saved at the saver's spot |
| Scene teleports into and out of staging rooms | `scene_teleport_frame` (v0.2, v0.4) | Partner moved in but not out | Covered since v0.4 (followers, 30 s grace, back home when the leader leaves) |
| Skipped scenes | `skip_now` | Exit teleport not fired | Covered: the skip fast-forwards every manager and delayed use of the scene, exits included |
| Story teleports of one activator | `story_teleport_frame` (v0.8) | Partners left behind | Covered: partners brought beside him; a climber once off the ladder |
| Transit rooms (trigger_multiple) | `transit_touch` (v0.10.6/7) | One player carried, the others left | Covered |
| s4_subway2st1 corridor | `hub_arrival` (v0.8) | The same as the new rule; kept |
| Sawer's shaft | `BossExits` (v0.8) | Covered |
| Spawns inside a wall | maps (v0.5 B2) | Re-checked: 0 of 194 maps (audit-v0109.mjs) |
| Load wait | `load_wait_frame` | Held players frozen | Lets go after 60 s at most; frozen bit cleared |
| Arrival spots, door relocations, collision push-apart, boat | v0.6-v0.10.8 | Land beside a player or a landmark with `find_landing` | No change needed |

### Spawn rooms (audit-v0109.mjs)

126 of the 194 served maps start the players in a spawn room: a touch trigger at the co-op spawns whose chain fires a `cof_teleport` into the map. None of those triggers has a name or a master. On 109 maps it is a `trigger_multiple`, which fires again for anyone who stands in it. On 17 maps the trigger is a `trigger_once` holding every co-op spawn or the info_player_start, so it is gone once used:

s4_broscene_e0/e1 (*109), s4_ending1b/2b/3b_e0/e1 (*2), s4_ending5_e0/e1 (*14), s4_roofs2_e0/e1 (*41), s4_start_e0/e2 (*34), s4_subway2st1_e2 (*40), s4_trainscene_e0/e1 (*67).

(s4_apartment5_e1 *70 holds one co-op spawn of four and lands 150 units away: a scene trigger in a normal room, not a box.)

`spawn_box_frame` (coop-runtime.hpp, every PreThink once the player is ready and his inventory is back): a living player whose box touches one of these 17 trigger volumes while its trigger is gone is marked. Two seconds later, also if he walked on inside the dark room, he is moved beside the nearest free partner; with none, the room's own teleport (the same `cof_teleport` the trigger fires) sends him on. The mark goes when he is more than 512 units away. Always on, also with `sc_noteleports 1`: it is K done for him. Log: `BOX player=N in the spawn room of <map> (trigger *N used): moved beside a partner` / `sent on by the room's teleport`.

### The respawn and the free partner

A respawned player (not a revived one: the get-up mode seen while down marks a revive) is moved beside the nearest **free partner**: alive, his game ready, not in a scene, on a ladder, frozen or in a spawn room. If none is free he waits up to 30 s for one, then stays where the game put him (log `RESPAWN player=N moved beside a partner`, `already beside a partner`, `left at the map's spawn: no free partner within 30 s`). The same choice is used by the fall respawn, K, "stuck", the late joiner and the spawn-room rescue (`rescue_partner`, `free_partner`).

### Saves

`checkpoint_save` (checkpoint-runtime.hpp): a partner who watches a scene camera or stands in a used spawn room is saved without his own position and lands beside the saver on load, as a busy partner already did.

## 3. A third or fourth player crashing after joining (Katz 2026-11-29)

No log came with the report. Read against the code and the decomp:

- The game's own co-op HUD (the list, health, syringe and follow icons, the lobby) is sized for 4 players (decomp HUDControl_guess.h, health.h); the adapter's tables (team list rows, score filter, colours, sprays, pickup copies, ladder copies) take 4 or more. None of them is the cause.
- **The likely cause: the running scene camera given too early.** `camera_join` (camera-runtime.hpp, coop-fixes-008) gives a player who joins while the others watch a scene that camera (engine SetView, the AttachCam and ViewEntity messages) one second after his player entity appeared. That entity exists from ClientPutInServer on, while his game is still loading, so the view and the camera messages reached a game that did not know the camera entity yet. The second player joins in the lobby, before any scene; a third or fourth usually joins while the others already watch one (the prologue's title sequence, a chapter opening), which is when this ran. The second now counts from his game's first move commands (`command_seen` in CmdStart, every map, `client_in_game`): a client sends them only once it is in the game.
- **Missing co-op spawns.** scripts/audit-v0109.mjs: 15 served maps have co-op spawns for two or three players only (cof_campaign_story4, s4_start and s4_nightmare with slots 1-2; s4_start_e2, s4_apartment2_e0, s4_apartment5_e0, s4_roofs2_e0 with 1-3; s4_avlopp_e0, s4_buscity_e1, s4_city_e2, s4_college1_e0, s4_college1dark_e1, s4_college2_e0/e1, s4_sewer2_e0 with 1-2). The game puts a player of a missing slot on the map's info_player_start (decomp player.cpp EntSelectSpawnPoint): on s4_start that is the dark room of block #119, on the prologue map outside the ready-up room. `spawn_slot_frame` (coop-runtime.hpp): such a player standing on an info_player_start, once his game is in, goes beside the co-op spawn of slot 1, 2 or 3 by turn (log `SPAWN player=N: <map> has no cof_coop_spawnN; moved beside cof_coop_spawn1`).
- Not changed: the game's own trigger_camera still sets the view of every connected player when a scene starts, loading or not, as in the original game; holding that back would hide scenes that start while everyone loads a new map.

Tests: test-camera-notes.cpp (a joiner still loading never gets the camera; 0.5 s after his first commands not yet; 1.5 s after, yes); test-qol2.cpp (s4_start with spawns 1-2: player 3 on the info_player_start goes beside spawn 1 once his game is in, not while loading, once a second at most; player 2 stays); tests/v0109.test.mjs (15 maps with fewer than 4 co-op spawns, slots always 1..n).
## Not changed

- Revive is the game's own and always on. `sc_norespawn 1` (hardcore) still turns the respawn off while a teammate can revive.
- `sc_noteleports 1` still keeps players where they are after scenes and story teleports; the respawn move and the spawn-room rescue ignore it.
- Black boxes the maps make outside these paths (a scene that never ends because its trigger chain breaks) are not detectable from the code; K still moves a player beside a free partner.

## Tests

- test-qol2.cpp v0.10.9 fixture: `sc_loseitems` off by default; on: 60 s, "you lose your items", nothing put back; a respawned player is moved beside player 1, a revived one stays, nobody free: left after 30 s; spawn room with the trigger present: nothing; gone: moved beside a partner after 2 s; both in the room: the room's teleport.
- tests/v0109.test.mjs: the option in the window, the server file, both installers (a kept window file without it is replaced once) and both READ MEs; the v0.10.8 server file replaced once; the save rule and the free-partner calls; the spawn-room table equals the audit of the served maps (with COF_SERVED_MAPS).
