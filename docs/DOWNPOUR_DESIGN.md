# DownPour mode (design; phases 1-5 built, fixture only)

**TL;DR:** one host option, `sc_downpour`, off by default. On: a storm over every map that has sky, black fog, lightning, a haunting, and darker, meaner enemies. The goal is a more intense playthrough, **not a harder one**. A hidden director keeps it fair.

## What changes

| Area | DownPour on |
|---|---|
| Weather | Rain on maps with real sky only, thunder, lightning flashes, sometimes a screen shake |
| Light | Black fog; the Maglite is your light. The base light stays: the game's renderer builds its own lightmaps, so a light style change could darken some surfaces and not others |
| Haunting | Footsteps, whispers, a phone ringing behind you; a shape seen in a flash; the Maglite flickers at close strikes |
| Enemies | Health x1.25 (x1.1 solo), about 10% faster while hunting you, darker (the game's own charred look). Not done: spotting you sooner, less colourful skins |
| Balance | Kills sometimes drop an ammo box for your gun; a syringe while you struggle. Not done: fuller pickups |

## Fairness rules (always)

- The atmosphere does most of the work, the fights change only a little. Never more damage per hit, harder bosses, longer respawns or fewer saves.
- The fog works both ways: monsters see and hear only as far as you do.
- Fake threats never hurt, and never happen with a real monster close.
- No Maglite cut-out while a monster is near or hunting you. Flashes never blind.
- Calm during cutscenes, notes, puzzles, codes, saves and boss fights: only plain rain.
- The buffs are capped together with party-size scaling; solo is gentler.

## The director

One hidden tension level (0 to 1) drives everything: **build-up** (heavier storm, more sounds), **peak** (close strikes, a shape, the flashlight), **rest** (quiet, the fog pulled back).
It backs off when players struggle (low health, someone down, low ammo, a recent game over): enemy buffs fall back to normal, more ammo drops, less fog. After a game over the map gets easier on the next try.
Host log: `DOWNPOUR tension=... ` now and then, for tuning.

## How (reusing what exists)

- **Storm:** the native co-op maps' setup (c_outofit1, c_start2): an `env_dynlight` flash (renderamt 10000, colour 116 129 160) switched on for 0.1-0.2 s, `ambience/loud_thunder.wav`, the game's rain. The adapter makes one `env_dynlight` per player and sends the game's own `RainData` message; maps are not changed.
- **Fog:** the game's `SetFog` message (what `env_fog` sends; the client draws it black).
- **Enemies:** the v0.10 monster scaling plus a DownPour factor. Ammo drops reuse the Q drop-ammo boxes.
- **Darker skins:** the game's own render effects 31-40 (it darkens burning monsters with them): no model files, so every player sees it with the game as installed. Since v0.12.0 the palette copies are done too (Own textures, below); every player needs them.
- **Map audit** (script, like audit-v0109.mjs): which maps have sky (rain allowed), the sky height (rain starts there and does not fall inside rooms), skips sewers, tunnels, subways and nightmare maps, and checks precache space (512 models or sounds per map) for the extra sounds and skin copies. A hand-checked allowlist comes out of it.
- **Map start only:** new sounds and models must be precached when a map loads, so the option takes effect at the next map, not mid-map.
- **Tuning:** all numbers in one table in the source.

## Phase 1 (built, fixture only)

Code: `native/rc4/downpour-runtime.hpp`; host option `sc_downpour` (Create Server window, `storycoop_server.cfg`), read when a map loads.

- **Maps** (`scripts/audit-downpour.mjs` over the 194 served maps, a flag per map): thunder and the rain sound on every campaign map (quieter on maps without sky or underground). On the 134 maps with sky (all but the title map, the nightmare and the train ride, which stay calm by name; sewers, subways and the basement get rain where they open to the sky): rain and flashes. The sky over a point: sky contents, or a world face textured sky (many maps' sky faces have solid behind them: s4_start's start area, all of s4_ending1b/2b/3b had no rain before the sixth build), named by the engine's TraceTexture; on s4_forest5, whose night sky is a black ceiling over the whole forest, its "black" faces (flag BlackSky). 25 maps have their own rain or snow that really falls in co-op (a rain_settings and an unnamed rain_modify); the 13 with rain keep it; the other maps with a rain_settings only have named rain_modify entities, which the game refuses in multiplayer (`CRainModify::Use`), so in co-op they never rained: they get ours (110 maps in all). 30 maps have snow as their weather: DownPour rains there instead (Katz, v0.11.0: "on some levels instead of rain its snowing"), with its own rain over the 12 whose own snow falls in co-op, and every RainData the game sends while DownPour is on asks for rain (adapter.cpp write_short, downpour_rain_short). 14 maps play their own rain loop from the start: no rain bed of ours. 58 maps have their own fog and keep it. Underground by name: sewers, tunnels, subways, trains, basement, attic, the nightmare.
- **Rain (fix after the first v0.10.10 build, Katz: no rain to see on s4_start):** the game's client starts every drop at one height around the local player (`rain.cpp`). The first build sent one height per map (43 maps); on s4_start that height was rock over the start area, so the client skipped every drop. Now each player gets his own height, looked at every 0.5 s and again after walking 160 units (`downpour_rain_scan`): 16 units into the sky over him, or, under a roof, into the sky over the nearest column within 640 units that sees the sky (a window, a door, a yard), so the rain is seen falling outside. The drops reach out to 1000 units, less where a column at that height is open air under a roof (a tall hall: rain would fall inside); deeper heights (64, 128, 256, 512 units into the sky) are tried then. A start inside solid (a roof) is skipped by the client and one inside the sky falls through it (engine pmovetst.c stops a trace only at solid), so only open air under a roof counts. With no drops for a player the last height is still sent (with 0 drops the client places one more drop at it). No safe height near: no drops for that player. Sent again every 4 s (the game sends its own at a spawn). 600 drops/s at calm, up to 2200 at the peak (fewer when the reach is shorter; half for snow), a little wind. A looped rain sound outdoors (`rain_urban.wav`), quieter under a roof (`raingarage.wav`).
- **Fog:** black, from 150 units; ends at 2400 at calm, 1100 at the peak.
- **Strikes:** about every 50 s at calm, every 12 s at the peak, on every map. Each flash flickers (on 0.1 s, off, on again 0.12 s); a close strike flickers once more. The light (brighter than the game's: colour 170 185 235) is up to 400 units over a player outdoors, or over the column by his window when he is inside, with a short blue-white screen flash (strong outdoors, faint by a window). No screen flash for a player while a fade of the game's own runs for him (the client keeps one fade: a story blackout would be cut short), nor after one that stays dark (FFADE_STAYOUT) until a later fade (adapter.cpp watches each ScreenFade the game sends). Everyone hears thunder 0.8-2.5 s later (lower under a roof, lower still on maps without sky). Above tension 0.75, one strike in three is close: `loud_thunder.wav` right away.
- **Director:** build-up about 2.5 min, peak 25 s, rest down to 0.15 and 50 s there. A player down or under 35 health: rest at once, tension capped at 0.3 for 45 s. A game over: that map's next try peaks at 0.6, after two at 0.35. Scenes, notes, codes, the phone, the bag and boss fights: no strikes, no build-up.
- **Host log:** `DOWNPOUR on <map>: ...` at each map, `DOWNPOUR tension=` every minute, each strike, `DOWNPOUR eases off`.
- **Not yet:** monsters seeing only as far as the fog (phase 3). The extra sounds (13: thunder, rain beds and six monster calls) and sprite (1) are not counted against the 512 precache limit.

### After the fourth build (Katz: rain in some spots only, birds, grey, dark endings)

- **Rain in some spots only:** most maps' sky is about 8 units thick, with the map's solid shell right above it. "16 units into the sky" was in that shell, so the client skipped every drop; rain showed only where the sky was thicker (s4_start, s4_asylum1day, s4_village1, s4_bridge: none at all). Now the heights tried are 4 units into the sky (every 24 while it is sky) and the open air under it (every 32 down to 96 over the eye). Each column of a grid around the player (160 apart, out to 960) is walked down once over those heights; at each step into open air a trace up tells the sky from a roof. The square reaches to the nearest room column less 100 (under 150: none); the widest wins, the highest among equals. Offline on the served maps (hull-0 contents): rain at 97-100% of outdoor spots on s4_start, s4_start2, s4_asylum1day, s4_village1, s4_bridge, s4_city, s4_hamn, s4_forest1 and s4_ending2, and no drop starting in a room out of about 140,000 random ones. A bug of the previous round was fixed too: a comment had swallowed `s.scanned=true`, so every player was looked at again every half second.
- **No birds or crickets:** the maps' ambient_generic loops `ambience/birdsmorning.wav` (asylum1day, forestday, fsewer1, lake, the villages), `cricketsnight.wav` and `d_crickets.wav` (bridge, the city, the parks, forest1, the basement) are not played while DownPour is on (adapter.cpp `emit_ambient_sound`, `emit_sound`). The crow on s4_start stays.
- **Grey:** the game's own BlackWhite message (client gl_postprocess.cpp: strength/255) at 100 (about 40%) for each player at every map load; a scene's own black and white keeps its strength if higher and its "off" comes back to 100; a player with sc_noir keeps full black and white.
- **Dark endings:** s4_ending1-5 (both aliases) are day maps (sun 230 146 89, lightmaps about twice as bright as the night endings). The package adds a copy of each, `<map>_dp` (scripts/dark-endings.mjs): the served map's install plan plus a "lighting" step that both installers apply to the map they build from the player's own game files: every colour lightmap block scaled by 87/95/118 out of 256 (darker, a little blue); the bump light directions (style 63) kept. The blocks are found from the faces' texture extents as the engine computes them (float) and must tile the lighting lump exactly, or the build stops. On the copy the 3D sky marker (envpos_sky) is not spawned, so the sky is the maps' own black, and the sun for models (sv_skycolor) is dimmed to 60 66 84. While sc_downpour is on and the copy is installed, a level change, a `changelevel` command or a save load to one of those maps goes to its copy (adapter.cpp `change_level`, `server_command_hook`, session-runtime.hpp `host_start_command`). The copy answers to its own map's name (`map_name`), so saves, checkpoints, map state and every table keyed by the name treat it as that map. Host log: `DOWNPOUR s4_ending2_e0: its dark copy s4_ending2_e0_dp`, `DOWNPOUR on s4_ending2_e0 (the dark copy): ...`. The storm, rain, fog and grey then apply as on any map with sky. Not covered: the old test file `Continue RC4 slot1.cmd` (+map on the command line, not in the player ZIP) loads the day map.
- **The other day maps (v1.0.0, Katz 2026-12-28: "the skybox is still daytime skybox, the light has severe issues most likely cause it was baked"):** he was right about both. The sky: in multiplayer the client draws only a black sky box; the day is two env_model spheres with renderfx 137 (sky_sphere_rise and sky_sphere_dimma, `2` variants too) on the lake, the day forest, the forest sewers, the day asylum, the villages and the endings. While DownPour is on, the first is loaded as sky_sphere4 (the game's own night clouds over s4_start), the second is hidden, and the ring of trees (forest3d, renderfx 137) gets renderfx 70, lit by the map (downpour-runtime.hpp `downpour_sky_model`, `downpour_sky_spawned`). envpos_sky stays, so the endings have these clouds too instead of plain black. The light: 16 more dark copies (lake, forestday, fsewer1, village1-3, all aliases) with their own scale (`DARK_MAPS`): lake 87 87 87, forest 128 128 132, villages 70 76 94, sewers 100 100 100 on the blue daylight faces only, so the lamps down there stay. s4_asylum1day's light is as dark as a night map's: no copy. Rooms in the village houses get darker with the rest. sv_skycolor on the copies: 30 34 44. Sky props are never kept in or restored from a map state (`state_sky`), so an older save cannot bring the day back. No new texture or model file; one map is loaded at a time as before, installed size +16 maps.

## Phase 2 (built, fixture only)

The haunting, in the same file (`downpour_haunt`, `downpour_shape`, `downpour_close_strike`). On every DownPour map, storm or not.

- **Sounds behind you:** one player is picked; everyone near hears it. Footsteps start 420 units behind and come 55 units closer each step (5 steps, dirt outdoors, concrete inside; a monster call instead if a wall is right behind). A monster call 600 units behind, slowed and deepened, with a lower echo. A phone ringing twice 260 units behind (may be in the next room).
- **How often:** none in a map's first 45 s, then one every 80 s at calm, every 30 s at the peak. None in the rest, the calm (scenes, notes, codes, bosses) or while eased.
- **A shape in a flash:** from tension 0.5, at most once a minute, the game's slower stands 450-650 units in front of an outdoor player, in clear sight on the ground, facing him, visible only until the strike's last flash. Not solid, no AI, cannot hurt.
- **Close strikes:** the Maglite flickers (off, on, off, on in half a second); if the player switches it off meanwhile it stays off; a map change mid-flicker puts it back. A small screen shake for players outdoors.
- **Fair:** nothing fake while a real monster is within 1200 units of that player or any monster is hunting a player; a haunt in progress stops when one comes.
- **Precache:** the footsteps, `phone/phone_ringing.wav` and `models/slower3.mdl` are loaded on every map by the game already. No laugh (Katz: "the laughter track is a joke ... instead of laugh we should put random slow and scarily edited enemy sounds"): a random monster call of the game (the slower's six, loaded on every map; the faceless, a child, the sewer monster, the baby and the taller, precached at world spawn), played at pitch 60-76 (slower and deeper) 600 units behind, with an echo 0.3 s later, 150 units further back, 14 lower and quieter. Nothing new is installed.
- **Host log:** `DOWNPOUR haunt: ...`, `DOWNPOUR haunt stopped`, `DOWNPOUR a shape in the flash`, `DOWNPOUR the Maglite flickers`.
- **Not heard yet:** the slowed monster calls in the game; whether the shape is visible enough in the black fog.

## Phase 3 (built, fixture only)

Enemies and the balance, in the same file (`downpour_monsters`, `downpour_drop`). On every DownPour map. Monsters looked at five times a second. Bosses, boss bar targets, the hunted Simon and `monster_generic` (scene actors) are left alone, as under `sc_scale` (the same list, `scale_kept`).

- **Slightly darker:** render effect 31 (ambient light -0.1; 33, -0.3, until 2026-12-06), only on a monster that has no render effect of its own. Burning still darkens it further, as in the game.
- **Health:** x1.25 with two or more players, x1.1 alone, when the monster is first seen. v0.12.0: every enemy but the bosses also gets x1.1 more health in DownPour only (qol2-runtime.hpp `downpour_enemy_health`, at the same moment as `sc_scale`). With `sc_scale` on, both together stop at x2.3 (4 players: 2.05 x 1.12). A monster a map state or a save brings back is not buffed twice. A monster first seen while the director is easing off gets no buff.
- **Speed:** about 10% faster (animation and walk) only while it hunts a living player; back to normal when it stops, while eased, and during scenes. Same damage per hit.
- **Drops at a kill** (where it fell, for the nearest living player within 1500 units): one box of that player's held gun's ammo one time in four (one in two while eased), the same boxes as the Q drop. While eased or that player is under 50 health, one kill in three drops a syringe instead. At most 12 boxes and 3 syringes per map. A monster that is gibbed away at once may drop nothing.
- **Own textures** (v0.12.0, Katz 2026-12-06: "more bloodier (a bit more not entirely) ... like a colorless husk", "slight distortion on enemy faces", then "across all enemies and bosses"): every enemy and boss model has a DownPour copy, `models/<name>_dp.mdl` (and `_dpT.mdl` for the four twitchers whose textures are in a T file), listed in scripts/downpour-models.mjs. Each palette loses 45% of its colour and 10% of its light, with no tint; red (blood, wounds) turns a deeper, wet red. Face textures (named head, face or huvud; not headless or a hammer's head) are warped a little, edges kept for the UV seams. A model whose face is part of one body skin (faceless2, twister, the sewer boss, the roof boss) gets the colours only. Both installers build the copies from the player's own files with the same integer steps (install-story-package.ps1 `StoryCoopDownpourModel`, linux/coop-linux.py `downpour_model`); a missing or different source model only skips that copy. While DownPour is on, precaching a game model also precaches its copy when installed, and any monster (bosses too, and the roof boss's flying head) setting that model gets the copy (adapter.cpp `precache_model_hook`, `set_model_hook`). Bones, sequences and hitboxes are the game's own. Health and darkness above still leave bosses alone. Not swapped: chainsawguy2 (the chainsaw guy's kill scene sets it without SetModel), biden_box (sv_joebiden) and scene actors' own models. A player without the copies joining a host who has them may fail to join a DownPour game.
- **Host log:** `DOWNPOUR monsters: health x1.25, darker ...` once per map, `DOWNPOUR ammo_glock dropped by ...`, and `monsters= boxes= syringes=` in the minute line.
- **Not done:** spotting players sooner and monsters seeing only as far as the fog (the AI's sight fields are not verified in this hl.dll), fuller pickups.

## Phase 4, the DownPour difficulty (v0.13, built, fixture only)

Katz 2026-12-21: DownPour applies its own difficulty whatever the host picks, Nightmare's monsters, Nightmare's stamina, saves as on the normal difficulties, then bonus health. `downpour_difficulty_world` (before each campaign map's worldspawn, adapter.cpp spawn): the difficulty cvar is 3 (Hard) and Hard's skill.cfg column holds Nightmare's values for 33 monster damage cvars (`DownpourHits`). Monster health is Hard's own since v0.14.1 (Katz 2026-12-22: "reduce the health of enemies on downpour its too hard"; a zombie 70 instead of 110); it was Nightmare's in v0.13 to v0.14.0. Not 4, because Nightmare's tape cost and cassette pickups read difficulty 4 (CoF_TapeRecorder.cpp 172, CoF_KeyItem.cpp 164). Headshots, the players' hit groups, syringe, pills and flares stay Hard's. Nightmare stamina comes from the players' own flag (coop-runtime.hpp nightmare_frame). The host's difficulty and Hard's values go back at the first map without DownPour. Players: 150 health, 175 alone (`downpour_bonus_health`). DownPour's monster health buffs (x1.25, x1.1) are gone. MAPTIME host log lines give each map's play time, DownPour or not.

## Phase 5, fear and the Pursuer (v0.13, built, fixture only)

The storm hunts whoever strays. Each player's fear (0 to 1, `downpour_fear`) rises while no living teammate is within 800 units, with his light off, under 40% health, and by 0.1 per hit; half as fast in the rest. It falls with a teammate within 400 units, with his light on and someone near, and in the calm (scenes, notes, codes, boss fights). His own fog closes in (to 45%, never under 450 units) and his grey deepens (BlackWhite +90 at full fear). The haunting picks the most frightened player (fear 0.3 and up). From 0.7 he sees a teammate who is not there (`downpour_twin`: the teammate's outfit, or Simon, since v0.14.1; models/player.mdl, the police officer, before; facing away, 350-550 units ahead in sight, 6 s or until 300 units, only his game gets it, one per 2 min per map; never with a monster near, in the calm or the rest).

v0.14.1: his arrival shut the host's server down ("server shutdown" for everyone). He is made in play, and his Spawn asked for his DownPour model for the first time then; the engine takes a new precache only while a map loads (Host_Error). His copy is now loaded with the map, and `downpour_precached` does nothing after ServerActivate, for any monster made in play.

Solo: there is no teammate to stray from, so fear comes only from darkness, wounds and hits; the figure is his own double; the Pursuer goes after him.

The Pursuer (every DownPour campaign map while host option sc_pursuer is on, the default; with it off sc_hunted is the old hunted mode; `pursuer_mode`, qol2-runtime.hpp hunt_frame): one clock of play time across maps, first visit after 10-15 min, then 15-25 min after he gives up, 30 min after a kill. The director must be building up (tension 0.4+) or at its peak; the next lightning shape is Book Simon, and he spawns 20-40 s later on a breadcrumb out of sight, nearest the most frightened (or loneliest) player. Health 120 x party scale, x1.25 per earlier kill up to x2. He follows the team through a level change. Killed: a syringe and an ammo box (`downpour_reward`). Never on boss maps, nightmare maps or the train ride. Without DownPour sc_hunted works as before. Average story length ~8.5 h (DekuDeals, GG.deals): about 20-30 visits in a full run; MAPTIME logs will tune the gaps.

Proposed, not built: small local achievements (docs: the DownPour review doc of 2026-12-21).

## Phases

1. Storm, fog, darkness, the director. **Built** (above).
2. The haunting. **Built** (above).
3. Enemies (buffs, darker skins) and the balance. **Built** (above).
4. The DownPour difficulty. **Built** (v0.13).
5. Fear, the teammate who is not there, the Pursuer. **Built** (v0.13).

Each phase can be its own release.

## Test steps (later, in V010_TEST.md)

- Outdoor map: rain, flashes and thunder for every player; no rain indoors or in tunnels.
- Fight a few monsters: they feel meaner but fair; ammo keeps up.
- Go down twice on a map: the storm and enemies ease off (log `DOWNPOUR tension`).
- Cutscene, note, code, boss: calm.
- DownPour off: everything exactly as before.
