# Cry of Fear co-op v0.11.0 (2026-12-02): DownPour, monster lag compensation, checkpoint review, ladders

Katz 2026-12-02: "label it as 0.11.0". The test builds of this version were named v0.10.10 (the first to the eighth); "build" below means those.

v0.10.9 plus Katz's DownPour mode (a host option) and two items carried over in the docs: monster lag compensation (left open in v0.10.8) and the review of checkpoint-runtime.hpp (CLAUDE.md "next file to review"). Maps are byte-identical to v0.10.9. **Nothing here has run in the game.**

| Item | Change |
|---|---|
| Create Server window without the respawn and DownPour options (Katz, first v0.10.10 build) | The window writes its options file (sc_setup.scr) in the game's root folder and reads that copy first; an old root copy with 6 options hid every option added since v0.10. Install now gives an outdated root copy the full file (the old one kept as sc_setup.scr.storycoop-old). "No teleports" (sc_noteleports, v0.10.2) is in the window too |
| DownPour after the first build (Katz: rain sounds but no rain or lightning to see on the first map; the storm sounds gone after a map change; the laugh "is a joke") | Rain from where each player is (the one height per map was rock over s4_start's start area), also on the maps whose own rain never starts in co-op; lightning brighter, flickering, by windows too, with a screen flash; thunder and rain sounds on every map; slowed, deepened monster calls of the game instead of the laugh. Section 3 |
| DownPour after the fourth build (Katz: rain in some spots only; birds chirping; a grey look; no day endings) | Rain wherever a player is outdoors (most maps' sky is only about 8 units thick: the drops now start in it or in the open air under it, never in a room); no birds or crickets; the picture slightly grey; dark, stormy copies of the five day endings, loaded instead of the day maps while DownPour is on. Section 3 |
| DownPour after the fifth build (Katz: "there are still some areas that dont have rain, check for ceillings and re-review the rain") | A ceiling textured sky with solid behind it (not sky contents) now counts as sky: rain in s4_start's start area and on s4_ending1b/2b/3b (none there before). Sewers, subways and the basement get rain where they open to the sky (fsewer1's forest, sewer2's and sewer3's streets, subwaysick1's street). s4_forest5's night sky is a black ceiling: rain there too. Section 3 |
| Every ladder stuck at the start of its climb (Katz, seventh build, solo: "something is wrong with the ladders"; the ladder trace: keys 0 on him and on the climb camera for 40 s while he held W) | A frozen climber's keys are empty after the game's own PreThink, and the v0.10.8 copy of his keys onto the climb camera wrote that 0 every frame, wiping the W the game's forwardpressed command had set: no ladder could be climbed since v0.10.8. The keys are now read before the PreThink, and the camera follows them only once that climb's keys have shown up; until then the game's own commands drive the climb, as in single player |
| DownPour after the sixth build (Katz, a screenshot of s4_start's spawn trench: no rain; "after skipping cutscene and spamming E on ladder i got stuck") | A brush entity over a player (a see-through grate, a fence, a tree: func_wall *136 over the trench) no longer counts as a roof for where he stands: rain there and at about 1,600 other standing spots (hamn2/3, the roofs, college1, subwaysick1). The ladder on s4_start_e0 (nerdclimb3, right after skipping multikasse) held the player from the start of its animation; the cause is not in the log, so the host log now traces each climb once a second (keys, the climb camera, its height, sequence and frame). V010_TEST steps 119-120 |
| DownPour (Katz: a storm, a "Total Chaos" atmosphere, meaner enemies, but no ragequits) | Host option `sc_downpour`, off. On, from the next map: storm, black fog, a haunting, darker and tougher monsters, drops at kills; a director eases off when players struggle. Section 3 |
| Moving monsters hard to hit for a player with ping (v0.10.8 note: "If moving crawlers are still hard to hit for the joiner ... that is the next step") | While a player attacks, his shots trace each living monster where his own game drew it, then the monster goes back |
| Review: five player identities in one session | Every later save and autosave was refused. A save now drops the oldest record of a player who left |
| Review: one failed player restore | Saving was blocked for the rest of the session, on every later map. It is now blocked on that map only |

## 1. Monster lag compensation

coop-runtime.hpp `lag_record_frame`, `lag_rewind`, `lag_restore`; adapter.cpp StartFrame, CmdStart and PlayerPostThink.

Why shots missed: the engine rewinds only players for a shooter (decomp sv_user.c `SV_SetupMove`). A monster moves in steps, once per think (about every 0.1 s). A game draws it sliding from the origin of its think before last to that of its last think, and reaches the last one a think interval after it was set (decomp cl_dll StudioModelRenderer.cpp `StudioSetUpTransform`, "current is reached 0.1 seconds after being set"; cl_ents.c gives a step monster the origin as sent, without ex_interp). The game's clock is the server time of the newest snapshot it has, which is about now minus its ping. A shot is traced on the server against the hitboxes where the monster is now (r_studio.c `SV_HullForStudioModel` takes origin, angles, sequence, frame, controller and blending). So a joiner with 100 ms of ping aimed at a crawler that, on the server, was already up to 0.2 s further on.

What it does:
- At every StartFrame (what the last snapshot carried) each living, solid monster's pose is kept, one entry per think (its animtime), up to 16.
- CoF fires weapons in PlayerPostThink (decomp player.cpp: `ItemPostFrame`, then the dual weapon). Before the game's PostThink of a player who held attack or aim (IN_ATTACK, IN_ATTACK2) in the last 1.5 s, every living monster is put where that player's game drew it: between its two thinks around "now minus his ping", turned the short way, with the sequence and frame of the newer think. Then the PostThink runs, and every monster goes back. A field that the PostThink changed (the shot killed it, a new sequence) keeps its new value. The pose is set first, then SetOrigin, so the engine relinks the monster and the v0.10.8 abs box covers the sequence it now plays.
- The host is compensated too. With no ping he still sees a monster up to one think behind, which is what his game draws.
- A teleport (more than 128 units between two thinks) is not slid. The rewind is never more than 1.5 s.
- Host console: `sv_unlag 0` turns it off, `sv_maxunlag` caps it (default 0.5 s), the same cvars the engine uses for players. A client with `cl_lc 0` gets none.
- Log once per player and map: `UNLAG player=N ping=Xms: M monster(s) put where his game drew them for his shots`.

Not changed: thrown objects and projectiles fly in the present (they are entities that move after the shot). Hitbox size stays as in v0.10.8 (12% larger).

## 2. checkpoint-runtime.hpp review

The whole file was read: identity, capture, restore, save, autosave, the slot list and the save window, Continue, game over and disconnect. Two defects found and fixed; the rest is listed below as checked.

### Five identities refused every later save

`checkpoint_save`. The bank keeps the record of every player who left (`checkpoint_capture_departing` at disconnect and map change), so a player who comes back gets his inventory. A save file holds at most 4 records (checkpoint.cpp). With 4 players, one leaving and another joining makes 5, and `next.size()>4` then refused that save and every later one, the map-arrival and boss autosaves included (they fail quietly). Identities can also change for the same person (Steam ID against `auto:guest`), which makes extra records without new people. Now the records of players who are not connected are dropped before the check, oldest first, until 4 remain. Every connected player keeps his record, a busy partner's included. Log: `SAVE drops the record of a player who left (N records, a save holds 4)`.

### One failed restore blocked saving for the whole session

`checkpoint_player_frame` sets `playerRestoreFailed` when a player's restore after a load fails (a landing readback, a missing weapon, a clip). Saves then stay refused so the loaded slot is not overwritten. Nothing cleared the flag except the main menu, so the rest of the playthrough, every later map and every autosave, could not be saved. The flag now clears at the end of the map (new `checkpoint_map_changed`, called from ServerDeactivate in place of the two lines it holds). On the next map a save goes to the slot the host picks, and autosaves go to slot 6. Log: `Saving allowed again: the map where a player restore failed is left`.

### Checked, no change

- Continue from the launcher accepts slots 1-3 only, but the launcher writes only 1-3 (read-coop-checkpoint.ps1); the main menu and the Create Server window load slots 1-5 through `menu_host_command`.
- Loading the autosave (slot 6) after a game over sets `checkpointSlot` to 6; every manual save sets the slot from the window or the list first, so slot 6 is never written by a manual save.
- `checkpoint_save`'s refusal text points into `checkpointFailure`; `carry_record` does not change it before the text is printed.
- s4_start, s4_start_e0, s4_start_e2 get no autosave by design (their landings are the two recorders' markers).

## 3. DownPour (host option sc_downpour)

native/rc4/downpour-runtime.hpp; design, numbers and phases: [DOWNPOUR_DESIGN.md](DOWNPOUR_DESIGN.md). Off by default; "DownPour: storm, haunting, meaner monsters (from the next map)" in the Create Server window, `sc_downpour 1` in storycoop_server.cfg. Read when a map loads. No map or game file is changed and nothing new is downloaded: it uses the game's own messages, entities, sounds and models.

- **Storm** on every campaign map: thunder and the sound of rain (quieter under a roof, quieter still underground). On the 134 maps with sky (scripts/audit-downpour.mjs; the title map, the nightmare and the train ride are left calm by name): the game's own rain for each player, starting in the sky over him (sky contents, or a face textured sky with solid behind it, which the engine's TraceTexture names; s4_forest5's black ceiling), or over the nearest window or door when he is inside, never where it would fall into a room; rain, never snow: on the 30 maps whose weather is snow (park, city, stad, buscity, sewer, ending1c and ending4b) DownPour's rain falls, and every RainData the game sends while DownPour is on asks for rain (Katz: "on some levels instead of rain its snowing"). the 13 maps whose own rain falls in co-op keep it; the maps whose rain only starts from a trigger (the game refuses that trigger in multiplayer) get this rain. Lightning: a bright flicker over each player outdoors or by his window, with a short screen flash (never over a fade of the game's own).
- **Black fog** on every map without its own fog; thicker as the storm builds. The picture slightly grey (the game's own black-and-white effect at about 40%; full for players with the noir option).
- **No birds or crickets** (the maps' bird and cricket loops are not played).
- **Dark endings:** the five day endings (s4_ending1-5) have DownPour copies, built at install from your own game maps: the lighting dimmed to about a third and a little blue, a black sky, a dim sun. While DownPour is on, the level change to one of them loads its copy; storm, rain and fog as on the other maps.
- **Director:** builds up for about 2.5 min, peaks, rests. A player down or under 35 health sends it to rest at once; after a game over the same map's next try is gentler. Scenes, notes, codes, the phone, the bag and boss fights stay calm.
- **Haunting:** footsteps coming up behind a player, a random monster call far behind, slowed and deepened with a lower echo after it, a phone ringing behind him; at a strike near the peak the slower stands ahead of an outdoor player for the flash; the Maglite flickers at a close strike. Never while a real monster is near or hunting a player.
- **Monsters:** darker (the game's own charred look), health x1.25 (x1.1 alone; x2.3 at most with monster scaling), about 10% faster while hunting a player. Bosses, boss bar targets, the hunted Simon and scene actors are left alone.
- **Drops at kills:** a box of the nearest player's gun ammo one kill in four (one in two while the director eases off); a syringe one kill in three while eased or that player is under 50 health. At most 12 boxes and 3 syringes a map.
- **Host log:** `DOWNPOUR on <map>`, `DOWNPOUR tension=` every minute, each strike, haunt and drop.

## Tests

- test-qol2.cpp DownPour fixture (storm, rain for each player outdoors and by a window, deeper past a tall hall, none where it would fall indoors, rain instead of snow (ours and the game's own message), own weather and own rain loops kept, flicker and screen flash, thunder and rain sound without sky, fog, director, haunting with the slowed monster calls and their echo, shape, Maglite flicker, shake, monsters, drops) and tests/downpour.test.mjs (the option in the menu, server file and installers; the storm table equals the audit of the served maps; no screen flash over a fade of the game's own; no model files).
- test-qol2.cpp v0.10.10 fixture: no attack, nothing moves; with IN_ATTACK and 100 ms ping a monster stands halfway between the thinks at 10.0 and 10.1, turned 350 -> 10 the short way, with the older think's sequence; it goes back with its frame; logged once; ping 0 is half a think back; a think since StartFrame counts; a kill during the PostThink keeps the new sequence and puts the place back; dead monsters, `sv_unlag 0`, `cl_lc 0` and 1.5 s after the last attack: nothing; `sv_maxunlag` caps 400 ms at 50 ms; through PlayerPostThink the game's PostThink sees the drawn place and the monster is back after; a teleport is not slid.
- test-checkpoint-runtime.cpp: three players who left plus two here: the save holds 4 records, the oldest who left is dropped, both players here stay; a failed restore refuses saves until `checkpoint_map_changed`, then a save is written.
