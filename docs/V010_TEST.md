# v0.10 test run

Nothing in v0.10 has run in the game yet. Close Cry of Fear, open "Cry of Fear Co-op.exe", click Install, then Run Co-op Mod. Host log lines start with `[STORYCOOP_RC4]` (cryoffear\storycoop_logs, newest rc4-*.log). Every new host option starts off; test 1 checks that an untouched game plays like v0.9.

## Solo first (host alone)

1. Start Chapter 1 with every v0.10 option left off. Play a few minutes: no clock, no glow, no Simon, saving works. The sprays from the v0.9 Stability Fix still work (T at a wall, the hiss plays).
2. Launcher SETTINGS: the window shows Ping key G and Scare key J, Your colour, Black and white, Light with no torch (Game / Warm / Cold / Brighter) and Wider. Pick Green, Black and white, Warm, Wider. Save, start the mod: the picture is black and white on every map and stays so after a cutscene; the faint light around you (no torch out) is warmer and wider. Turn Black and white off again for the next tests.
3. Press G looking at a wall: a glow there for about 3 s and "<your name>: here (N m)" in green (`PING player=1 at ...`). Press G again at once: nothing (2 s wait). Press J: "Nobody to scare." (alone).
4. In the console: `dodgetoggle` (the game says dodge is off). Go through a level change: dodge stays off (`DODGE player=1 kept off`).
5. Create Server window, second page: "Run timer" = Chapter times. Start Chapter 1: at the chapter title card the log says `TIMER <chapter title> at 0:00:..`; 7 s after the card the screen shows "<chapter>: run 0:00:.." in grey. Set it to "Always on screen": a clock at the top right that is gone during cutscenes. Save with the recorder, quit, load that save: the clock goes on from the saved time, not 0.
6. "Harder with more players" on, alone: nothing changes (no `SCALE` line).
7. "Hardcore: no saves" on: the tape recorder says "saving is off on this server" and nothing is saved.
8. "Hardcore: no respawn while down" on: let a monster down you. No respawn after 60 s or after the auto respawn time; alone the game's own game over restarts the map. Fall off a ledge into a pit: the fall respawn (2 s) still works.
9. "Morphine trip time" 10: use morphine; the trip ends after about 10 s.
10. "No hint pop-ups" on: no "Press K" prompt, no objective pop-up after K, and the game's own hints are gone.
11. "Hunted" on, start Chapter 1 and play past the first maps (not the opening rooms): about 2.5 min into a story map, "Something is following you." (`HUNTED Book Simon appears at ...`). He walks toward you with the sledgehammer. Kill him (`HUNTED Book Simon is down`) or outrun him for 3 min (`gone (he never caught up)`). Start a cutscene while he is there: he is gone (`gone (a scene started)`). If the log says `HUNTED off on this map: models/booksimon.mdl is missing`, tell me which map. Leave a map while he is following you and come back to it: he is not there any more (nor after loading a tape save made while he was there).

## Two players

12. Player 2's SETTINGS colour Red. "Outline far teammates" on: walk apart more than about 10 m; each sees the other glowing (host: red partner; partner: the host's green). Close up the glow goes; in a cutscene it is gone; a downed player has none.
13. Player 2 presses G: both see the glow and "<name>: here (N m)" in red, each with his own distance. Player 2 presses J near the host: the host hears a laugh, player 2 reads "You scared <host>." Again at once: "Not yet." (`SCARE player=2 scared player=1`).
14. "Harder with more players" on with 2 players: `SCALE monster health x1.35 for 2 players`. A monster takes more hits than before; a boss does not. Go to the next map and back: the monsters left there are not tougher than before (no second `SCALE` for them).
15. Player 2 joins a running game for the first time while the host carries weapons (more than 15 s after the host is in): player 2 gets those weapons and, if far, is put beside the host (`CATCHUP player=2 joined late: N of the host's weapon(s) given`). He leaves and rejoins: nothing is given again. Two players who start a chapter together get no `CATCHUP` line.
16. Player 2 turns Black and white on: only his picture is grey; the host's stays in colour.
17. "No respawn while down" on: player 2 goes down and stays down until the host revives him; with both down the game over restarts the map. The host goes down, then player 2 leaves the game: the host can respawn again with Space within a minute.
18. Vote kick: player 2 types `votekick <host name>` in the console; the host is asked to vote (F1 yes, F2 no). Vote no.
19. Hunted with two players: Simon appears far from both; when he is killed he comes back about 4 min later.

## v0.10.1 fixes

20. Solo: "Hardcore: no saves" on, use a tape recorder as the host: the screen says "Could not save: saving is off on this server", no save window opens and nothing is saved (`Save refused: saving is off on this server`).
21. Two players: player 2 picks another model (Player Model) and Red as his colour, joins, then closes his game with Task Manager and clicks REJOIN in his launcher while the host stays on the same map. Back in, he has his own model and colour at once (a ping shows his red) and the host log has a new `NET tuned player=2` line for that map.
22. Bosses (s4_apartmentsick, Sawer): two players; before the arena, player 2 lets a monster or a fall down him: no game over, the host can revive him (`BOSS fight starts` comes only when the Sawer's bar appears). In the fight, player 2 dies: game over, the map restarts at the fight (autosave), the bar is shown again (`BOSS fight goes on after the load`) and a death is a game over again.
23. During a boss fight, player 2 rejoins (or a third player joins): he sees the boss bar (`BOSS health bar shown to player=...`).
24. "Harder with more players" on, ending 1-3 strangle or ending 4: the bar empties at the end as in single player. "Hunted" on: the log says `HUNTED off on this map: a boss fight is here` on every boss map.

## v0.10.2 fixes

25. Two players, "Doors that change the map wait for everyone" off in the Create Server window (`sc_doorwait 0`), a door that changes the map (for example the apartment corridor of clip 1): player 2 stays far away, the host uses the door. No "Please wait until everyone is ready!": both fade out and arrive on the next map (`DOORS a co-op level-change door opens for any player`).
26. Carcass (s4_roofs2): two players; skip the scene with R while a head is in the air, or let a head hit a player after the fight: no crash (`TOUCH roofboss_head hit a player after its owner was gone` if it happened).
27. Two players at a tape recorder with cassette tapes on the floor: walk over and around the spot where the other player's tape lies. Nothing pushes you; E still takes your own tape.
28. A story teleport (for example s4_subway2st1 arriving from s4_subwaysick2, or the elevator scene): the partner arrives facing the same way as the player the story moved, not sideways.
29. Metro (s4_subway2st1): each player carries a fuse. Player 2 puts his into one socket: the host keeps his fuse (`KEYITEM inventoryitems/fuse.txt used by player=2: 1 more lock(s) for it on this map, the others keep theirs`) and puts it into the other socket; the door opens.
30. Drop a fuse in a doorway (or find one inside a door or cabinet), look at it and press E: you take the fuse, not the door (`USE player=N takes inventoryitems/fuse.txt from inside func_door...`).
31. s4_subway1st1, where the story switches the phone off (cof_phonedisable): the phone of player 2 dies too (`PHONE died for player=1: also for player=2`).
32. Player 2 with RebuiltSimon in cryoffear\addons joins the host: no crash after connecting, and the RebuiltSimon HUD works. In storycoop_server.cfg remove the // in front of `sc_noteleports` and set it to 1: after a scene the others stay where they were.
33. s4_hamn3 to s4_hamn2 (the way back from the college): both arrive and stay on s4_hamn2. Walking back into that exit still takes you to s4_hamn3 (`ARRIVAL player=N left the exit he arrived in`).

## v0.10.3 (docs/V0103_RELEASE.md)

34. Solo, s4_apartment1 (Chapter 1): every ammo box and syringe spot shows one item, not a square of four. The host log has `ITEMS N extra pickup copies of the map removed: one of each pickup for each player` on each map with copies.
35. Two players, same spots: each sees one item. Player 2 takes it: it is gone on his screen, the host still sees his own and takes it too.
36. Two players, "Doors that change the map wait for everyone" on (the default). The apartment corridor door to the next map: the host uses it while player 2 is a corridor away. The host gets "Please wait until everyone is ready!" and nothing happens. Player 2 comes to the door: the door works and both arrive on the next map.
37. A plain door that changes the map, for example s4_college2 to s4_college1 (doorch1), s4_hamn3 to the college (doortc1) or s4_subway1st1 to the tunnel (lockedd1): the same wait (`DOORS player=1 waits at the door to ...: 1 of 2 living player(s) there`). A locked one still says it is locked until the key is used.
38. Player 2 is downed far away: the host's door works without him. Alone (solo or the other player left): no door ever waits.
39. The ending door of s4_village3 (endingcheck): it waits for both players too, then the ending map loads.

## v0.10.4 (docs/V0104_RELEASE.md)

40. Two players, the host holds the Glock with spare ammo and presses Q: a 9mm box lands in front of him, his spare ammo drops by 15 (the clip stays), he sees "You dropped 15 rounds." and player 2 sees "<host> dropped ammo for you". Player 2 takes it with E and gets 15 rounds (`AMMO player=1 dropped 15 rounds (ammo_glock)`).
41. Q again within a second: nothing. With less than one box of spare ammo: "Not enough spare ammo: a box is 15." Dual wielding: "Hold one gun to drop its ammo." Alone: "Nobody to drop ammo for."
42. The shotgun, the M16 and the revolver each drop their own box (9, 20 and 5 rounds).
43. SETTINGS in "Cry of Fear Co-op.exe" shows a sixth key, "Drop ammo key" (Q); changing it and saving moves the drop to that key.
44. A player who kept his own storycoop_comfort.cfg from v0.10.3: Q still drops ammo after Install (`COMFORT drop ammo bound to Q` in his log), unless his config.cfg uses Q for something else.

## v0.10.5 (docs/V0105_RELEASE.md)

45. Main menu, Player Model: the first page shows Simon and his outfits as before. Done opens the page titled "Hands": its picture is an arm in a sleeve, not the player model. Next goes through Same as the model, Simon, Leatherhoff, ModDB, Hello Kitty, Camo, HLC, Awesome, Sick Simon, Twitcher (10), and the picture changes with each.
46. Solo: pick Camo hands, start Chapter 1. Your first-person sleeves are camouflage with every weapon (knife, phone, Glock). The host log has `MENU co-op main menu set up in memory` (not "menu off").
47. Pick Simon hands with a Camo player model: the sleeves are Simon's grey ones. Pick "Same as the model" with the Hello Kitty model: Hello Kitty sleeves.
48. Two players, player 2 picks Twitcher hands: his sleeves are Twitcher's on his screen; the host's sleeves stay what the host picked.
49. Two players, any locked door opened with a key item both players carry: after player 1 uses the key, player 2's copy of it is taken too (`KEYITEM ... used by player=1: taken from 1 other player(s)`). The metro fuse sockets still keep the second fuse until both sockets are filled.
50. An older choice of Afraid of Monsters hands (storycoop_hands.txt "simon_aom") shows as Awesome on the Hands page.
51. Hand skin: copy cryoffear\models\costumes\Camo\Camo_Sleeve.tga to the mod's `handskins\test\sleeve.tga` and click Run Co-op Mod: the start shows `Hand skin added: test (sleeve)`. On the Hands page the last entry is "Hands: test (your own skin)" with the arm in camouflage (gfx\vgui\sc_mbhc<n>.tga).
52. Solo with that skin: your first-person sleeves are camouflage with every weapon; the host log has `MODEL player=1 hand skin test (parts 1)`. Change it, run the mod again: `Hand skin added` again and the new picture.
53. Two players, player 2 has a skin the host does not have: player 2 sees his skin, the host sees his own hands. Player 2 changes to Twitcher hands: the log has `hand skin off` and his sleeves are Twitcher's.
54. A skin folder whose name has a space, "Red Jacket", is skipped with `Hand skin Red Jacket skipped`; a file that is not a 24-bit TGA is not listed.

## v0.10.6 (docs/V0106_RELEASE.md)

55. Install with a blocked file, without Defender: in a fresh extraction of the v0.10.6 ZIP rename `files\native\storycoop_rc4.dll` to `storycoop_rc4.dll.off` and click Install. The launcher says "Windows Defender blocked storycoop_rc4.dll (a false alarm). Allow it in Windows Security > Protection history, exclude the co-op folder, extract the ZIP again and click Install." and launcher.log lists the four steps; nothing new is in the game folder. Rename the file back and click Install: it installs.
56. Two players on s4_stad with the stad door to the subway open (the fuse placed). One of you goes through it: the host log has `CARRY level change to s4_subway1st1_e0`, then `MAPSTATE kept s4_stad` with no `LOADWAIT released` line between them, then on the subway `LOADWAIT s4_subway1st1_e0: waiting for 2 player(s)`. Nobody can move until both are in.
57. Same arrival: when the wait ends, both players appear on the subway side of the door together, nobody stays in the dark room (`TRANSIT player=N carried by teleportst11_2 with player=M`). Walk away from the door into the subway: you stay on the subway.
58. Use the subway's door back to the stad: both arrive on the stad side together (`TRANSIT ... teleportst11_1`), nobody in a dark room, no trip back to the subway unless someone uses the stad door again.
59. The tester's slot1 (or any v0.10.5 save made after the stad fuse was placed and the snowy trigger at the stadium entrance passed): load it on s4_stad. The host log has `MAPSTATE repaired 1trainbutton: starts at 1stop2`, and E at the fuse box gives the fuse. Leave the map and come back: no `repaired` line, the fuse box stays empty, no second fuse.
60. A new game: place the stad fuse, come back later in the snow, take the fuse at the fuse box, leave and return: the box stays empty. On s4_subway2st1 (the metro) the two take-back buttons are still at their sockets after leaving and coming back.
61. Other arrivals into a transit room, for example s4_hamn2 from s4_hamn, s4_park3, s4_buscity2: both players come out into the map together.
62. Enter s4_subway1st1 from the tunnel (s4_subtunnel1) while carrying a fuse: you keep it (no `Chapter 4 fuse(s) left behind`).

## v0.10.7 (docs/V0107_RELEASE.md)

63. Solo or two players: any arrival through a transit room (s4_stad <-> s4_subway1st1 first, then s4_hamn2 from s4_hamn, s4_park3, s4_buscity2). Both players come out side by side, not inside each other, and nobody is standing in the door or trigger that leads back. The host log has `TRANSIT player=N carried by ... , beside him`. If it says `no clear spot beside him`, note the map and where you stood.
64. Same arrival with the host option collision off (sc_collision 0): both come out on the same spot, as in v0.10.6, and can walk apart.
65. Two players walk into two different exits at the same moment (for example both doors of a room, or one through a door while the other steps into a level-change trigger). The game goes to one map; the host log has one `CARRY level change to <map>:` line and, if the second was asked for, `CARRY level change to <other> ignored`. On the new map both arrive at the right place.
66. Install with the adapter removed after Install, without Defender: install v0.10.7, close the launcher, delete `cryoffear\cl_dlls\storycoop_rc4.dll` by hand, then click Run Co-op Mod. The launcher shows the Defender HELP lines ("exclude the co-op folder and cl_dlls") instead of "not installed"; launcher.log has the four steps with both folders. Click Install: it puts the adapter back.
67. Same with Join (delete the adapter, Join Simon's Story): the same steps, the game does not start.
68. The update check (Check for updates) with the adapter deleted: it says "the co-op maps, but not the co-op adapter" and prints the steps.
69. A save made with v0.10.6 on s4_stad (fuse placed and taken back once): load it with v0.10.7. The host log has no `MAPSTATE group ... kept as served (incomplete record)` line, and the fuse box stays as it was left. If such a line appears on any map, send the log.

## v0.10.8 (docs/V0108_RELEASE.md)

70. Keys: ] hides and shows the HUD (picture mode), H pings, J does nothing. SETTINGS in the launcher shows five keys (Unstuck K, Picture mode ], Spray T, Ping H, Drop ammo Q). If you had changed SETTINGS before, your file still works; with the old H/G defaults the log has `COMFORT v0.10.8 keys`.
71. Host lighting: switch the Maglite on, die and get revived (or respawn): the beam is there at once (log `LIGHT player=1 HUD reset: light state sent again (maglite=1`). Same after a level change with the Maglite on.
72. A map with lights you switch (a light switch or a breaker): switch them, leave the map and come back, or load a save made there: the lights are as you left them (`MAPSTATE N switched light(s) set to their saved style`).
73. Collision on (the default): go through a door that changes the map together, or arrive together. If you land inside each other, one of you is moved aside within a second (`COLLISION player=2 was inside player=1`).
74. Ladders, two players: the second player climbs while the first is on another ladder, and both on the same one. Hold W: you go up step by step; let go: you stop. Hold S: you go down. Nobody keeps climbing by himself, nobody is stuck after the get-on animation.
75. Enemies: shoot crawlers and other small or low monsters at the parts that stick out (head, arms) from both PCs. Note if hits still do not count, and whether it is only the joiner (then it is lag, not the hitbox).
76. Dying: go down, wait: "You can respawn in 30 s..." counts down, at 30 s "Press jump to respawn (you keep your items)". Press jump: you are back with your weapons and items; the text is gone. Go down again and get revived: the text is gone at once.
77. Hardcore (sc_norespawn 1) with a teammate alive: "Wait for a teammate to revive you (hardcore: no respawn)", no respawn.
78. Game over twice on the same map (both players die, the map restarts; then again): both times everyone has what they had when they entered the map (or the tape save, if one was made there). Host log: `AUTOSAVE map arrival on <map>: saved` a few seconds after each map change, and `GAME OVER restart of <map>: loading the last save (slot6)`.
79. A tape save on a map, then game over there: the tape save is loaded, not the arrival.
80. Skins: host and joiner pick different outfits. Each sees the other in the other's outfit, not his own; also after the joiner reconnects. If not: the host log lines `MODEL player=N ...`.
81. Launch from the launcher on both PCs and check the console (~) for "Info string length exceeded": it should not appear for setinfo sc_model any more.

## v0.10.9 (docs/V0109_RELEASE.md)

82. Default (Create Server window: "Respawn takes your items (60 s wait)" off): go down, wait 30 s, press jump. You come back with your weapons and items, next to your partner (host log `RESPAWN player=N moved beside a partner`), not at the start of the map. The text is gone.
83. Turn "Respawn takes your items (60 s wait)" on (or `sc_loseitems 1` in storycoop_server.cfg). Go down: the countdown starts at 60 s, then "Press jump to respawn (you lose your items)". Press jump: you are back next to your partner with no weapons or items (log `items lost (sc_loseitems 1)`). Get revived instead: you keep everything.
84. Revive (either setting): you get up where you lay, next to the reviver; nobody is moved.
85. s4_subway2st1 (Chapter 5, arriving from the sick subway): one player dies right after arriving and respawns, or a player joins late on that map. He must not stay in the dark corridor: within 2 s he is next to the other (`BOX player=N in the spawn room of s4_subway2st1_e2`). Same on the roofs (s4_roofs2) and the ending maps if you get there.
86. K while your partner watches a cutscene: "No partner" or a clear spot, never the dark room the scene uses. Press K again after the scene.
87. Save at a tape recorder while your partner watches a cutscene, then load that save: the partner lands next to the saver, not in a dark room.
88. Any black box you still end up in: note the map, what happened just before (death, cutscene, join, load, door) and send the host log. K should get you out.
89. Three or four players: the third (and fourth) joins while the others are in a cutscene (the prologue title, a chapter opening). He loads in without a crash and sees the cutscene once his game is in (host log `CAMERA join player=3 gets the running scene camera`).
90. Three or four players on Chapter 1 (s4_start) and the prologue: players 3 and 4 start next to the others, not in a dark room (`SPAWN player=3: s4_start has no cof_coop_spawn3; moved beside cof_coop_spawn1`).

## v0.11.0 (test builds named v0.10.10; docs/V0110_RELEASE.md)

91. Joiner: shoot moving crawlers and other monsters that walk or run at you (aim at the body as you see it). Hits should count as often as they do for the host. Host log: `UNLAG player=2 ping=...ms: N monster(s) put where his game drew them` once per map. Note the ping in that line if hits still miss.
92. Host: the same with moving monsters. Hits should count at least as well as in v0.10.9. If anything feels worse, type `sv_unlag 0` in the host console, try again, and say which felt better.
93. Melee (the switchblade, the hammer) on a moving monster from the joiner's PC: the swing lands where you see the monster.
94. A monster killed by the joiner falls where it was on the host's screen as well; nothing jumps, slides or ends up in a wall after the shot.
95. Saves after a player left: four players, one leaves, another person joins, then save at a tape recorder. The save works (host log `SAVE drops the record of a player who left` if it was needed). The map-arrival autosaves go on working too (`AUTOSAVE map arrival ... saved`).

## DownPour phase 1 (docs/DOWNPOUR_DESIGN.md; branch claude/downpour)

96. DownPour off (default): play a forest or village map. No new rain, fog or thunder; host log has no `DOWNPOUR` line.
97. Turn on "DownPour: storm, haunting, meaner monsters (from the next map)" in the Create Server window (or `sc_downpour 1`). New game, first map (s4_start): rain falls around you outside, never inside; black fog closes in over a few minutes; thunder now and then, each with a bright flicker and a short white flash on screen. Host log: `DOWNPOUR on s4_start: storm on (4 lights), rain on where each player is`.
98. Walk inside: the rain sound gets quieter, thunder is lower; by a window or an open door you still see rain outside and the flicker lights the room. Walk out: back to normal.
99. Get hurt below 35 health or go down: host log `DOWNPOUR eases off`; the fog pulls back and strikes get rare for about a minute. Read a note or watch a scene: no thunder during it.
100. Change map several times (s4_start, s4_start2, the basement): thunder and the rain sound go on after every change (quieter underground). On s4_start2 rain falls too. On s4_park, s4_city, s4_stad, s4_buscity and the sewers it rains, not snows, with the rain sound (their own weather is snow; DownPour turns it to rain). Say if anything feels too dark to play.

## DownPour phase 2, the haunting (same branch)

101. DownPour on, stay on one map a few minutes away from monsters: now and then footsteps come up behind you, a monster's call far behind you, slow and deep with a lower echo after it (it can be any monster of the game, not only the ones on that map), or a phone rings behind you. Host log `DOWNPOUR haunt: ...`. Say if one sound is silly rather than scary.
102. Start a haunt, then let a monster come close: the sounds stop (`DOWNPOUR haunt stopped`). With a monster near or chasing you, no haunts at all.
103. Outdoors near the storm peak (fog thick, strikes close together): sometimes a figure stands ahead of you for the length of the flash, then is gone. It cannot be shot or touched. Host log `DOWNPOUR a shape in the flash`. Say if it is too hard to see.
104. Maglite on at a close strike (loud thunder right after the flash): the light flickers and comes back; switch it off during the flicker: it stays off. Outdoors the view shakes a little. No flicker with a monster near.
105. Scenes, notes, codes and bosses: no haunts. Going down: no haunts until the storm eases back up.

## DownPour phase 3, enemies and the balance (same branch)

106. DownPour on: ordinary monsters look darker, a bit charred; bosses look as before. Host log `DOWNPOUR monsters: health x1.25, darker (render effect 33)`. Say if they are too dark to see in the fog.
107. Fight a slower with the Glock: it takes a few more shots than with DownPour off, and walks a little faster while it chases you. Say if it feels unfair.
108. Kill monsters while holding a gun: now and then an ammo box for that gun drops where one fell (`DOWNPOUR ammo_glock dropped by ...`). Pick it up with E.
109. Get under 50 health (or go down so the log says `eases off`), then kill a monster: sometimes a syringe drops instead. Pick it up and use it.
110. Turn on monster scaling too (sc_scale) with 3-4 players: monsters are tougher but not endless; boss fights unchanged.

## DownPour after the fourth build

111. DownPour on: walk around s4_start, the church yard of the asylum and the village. It rains wherever you stand outdoors, also next to buildings and under a tall church; never inside a room. Say where it stops.
112. Maps with birds or crickets (the lake, the village, the parks): none to hear with DownPour on; with it off they are back.
113. The picture is slightly grey all the time, also after a cutscene that goes black and white and back. With Noir on, full black and white as before.
114. Play to an ending (or load a save just before one): the ending's daytime village is dark, a little blue, with dark night clouds, rain and lightning. Host log `DOWNPOUR s4_ending..: its dark copy s4_ending.._dp`. With DownPour off the ending is daytime as before.

## DownPour after the fifth build

115. DownPour on, s4_start: walk the start area under the rock and the yard. Rain all around you; never inside a room or the shed.
116. The second endings (s4_ending1b, 2b, 3b; load a save near one): rain where the sky is open.
117. Maps that run underground for a while: the forest after the first sewer (fsewer1), the streets in the sewer chapters and the sick subway street: rain outdoors, none in the tunnels. The nightmare and the train ride stay without rain.
118. The dark forest with the hanging bodies and the lantern (s4_forest5): rain falls from the black sky over the whole forest. Say if it looks wrong there.

## After the sixth build

119. DownPour on, s4_start: the trench where the chapter starts, under the grate: rain around you.
120. s4_start_e0: skip the cash-desk scene after the slower dies (R), then climb the first ladder (press E once, then hold W). If it holds you again, send the host log: it has `LADDER trace` lines. Then try the same ladder without skipping the scene and say if it works.
121. Every ladder (solo and with two players at once): press E, hold W to climb, S to go back down. Say if one still holds you.

## v0.13: DownPour difficulty, fear, the Pursuer, closing the game

122. Host with DownPour on and Easy picked. Host log `DOWNPOUR difficulty: Nightmare's monsters ... (the host chose 1)`. A zombie takes about six slashes of your health from full; you tire as on Nightmare. Saving at a tape recorder uses no tape.
123. Next map with DownPour off: the log says `DOWNPOUR difficulty off`, monsters as on the difficulty you picked.
124. Health shows 150 (175 alone) at a map start and after a respawn.
125. Two players: one walks far away in the dark with his light off. His fog closes in and his picture goes greyer; the other's does not. Come back together: it fades. Say if it is too strong or too weak. Host log `DOWNPOUR player N is alone in the dark`.
126. Stay apart a while: the frightened player may see a teammate standing ahead in the fog, facing away (host log `sees a teammate who is not there`). The other player must not see him. Solo: you see yourself.
127. DownPour on (hunted off), play 10-15 minutes: a lightning flash shows Book Simon (log `PURSUER due`), he comes 20-40 s later. Change the map while he is alive: he follows (`he follows them to the next map`). Kill him: a syringe and an ammo box.
128. Close the game with the window's X (and Alt+F4) while hosting with Steam friends on: no crash report. Send the log if one appears.
129. After a long session, send the host log: its MAPTIME lines give each map's play time.
130. The subway tunnels: two players crouch into the vent after the fan room and save at its recorder. Quit to the menu, load the save: both are back in the vent, crouched, with their inventory (host log: no `RESTORE` failure; a `RESTORE soft differences ... no-landing` line means no spot fitted and the player went beside a teammate). Stand up where there is room.
131. Same place: one player drops back down to the fan room and dies there. He comes back beside the one in the vent (crouched), or after 6 s gets "You can respawn in ..." and respawns with his items.
132. Turn "DownPour: the Pursuer" off in the Create Server window with DownPour on: Book Simon never comes (with hunted on, the old hunted mode instead).
133. After the apartments with the rifle and the spade: fill the bag (six cards), save at a recorder, use or drop a key, pick up another card, then load the save (quit and Continue, or a game over). Every saved weapon comes back with its clip. Host log: `RESTORE soft differences ... extra-item-removed:` names the card that went; `no-room (at his feet)` means a weapon or key lies at the player's feet. Send the host log if a weapon is missing.
134. Load a save made with v0.12.4 or older after several maps, then go back to an earlier map: its enemies stay dead and its doors as you left them. Host log: `MAPSTATE slotN loaded: ... map(s)`, then `MAPSTATE restored s4_...`; never `has no matching map-state file` for such a save.
135. s4_city from the s4_city2 side on a run where the city was not visited before: crawl through the vent under the street. The wall at its end opens (`VENT s4_city`) and you come out in the small room.
136. s4_city_e2 (back from the sewers with a fuse): the door to the bus map, near -315 -1048 240, opens. Host log: `BUSDOOR s4_city: the door to the bus map unlocked, and stays unlocked` once; leave and come back several times, it still opens. A new game in Chapter 3: the same door is locked on the first visit.

v0.13.1 (2026-12-22):
137. Two players, both lights on: your teammate looks slowly up and down, and walks past while doing so. His beam moves smoothly and does not flicker; it follows where he looks. Repeat with the phone, the Glock light and the Maglite.
138. Kill the monster that leaves the class key on the harbour map (s4_hamn3), leave the key on the floor, go to another map and come back; then the same with a save and a load. The key lies where it fell. Host log: `MAPSTATE kept ... created-in-play=N` when leaving and `recreated=N` when back.
139. Drop a weapon on the floor, change map and come back: it is there once, not twice.
140. The backtracking for the two fuses (s4_city, s4_city2, s4_buscity, sewers): save and load once on every map, and go back once more after each load. No dead enemy returns, no opened door is shut. Host log: `STORYFLAG ...` lines name the story steps that are now only switched on. If something is reset, send the host log and the place (cl_showpos).
141. Host with Steam friends on, play a minute with a friend, then close the game from the menu, and once with the window's X. No crash and no new `storycoop_logs/crash-*.dmp`. Host log: `RELAY the game's own Steam shutdown stops the relay first (...)` names client.dll and ServerBrowser.dll.
142. The save where a story key was lost (nobody has it, its lock is shut): load it and wait 10 seconds. Host log: `KEYITEM ... was lost: back at its place on this map`, or `given back`. A key you have already used does not come back.
143. `host-story-coop.ps1 -ContinueSlot 5` with a save in slot 5: it loads that save.
144. A game where the statue park (s4_park) was not visited, for example started at Chapter 4: walk from the gardens (s4_park2) through the gate into the park and back. The gate opens. Host log: `PASSEDDOOR s4_park: the door for gatekey1 is unlocked`. In a new Chapter 3 the gate is locked until you have the key from the shed.
145. v0.13.3, two players: one dual wields the phone with each of the Glock, P345, revolver, VP70, switchblade, nightstick and branch he has. The other sees the phone in the left hand and the weapon in the right; with a gun the right arm aims and the left holds the phone in front. Host log: `HELD 8 of 8 models with the phone ready` at each map start and one `HELD player=N is seen by M with ...` per pair.
146. The same while walking, running, crouching, shooting, hitting, and after a level change and a load. The arm does not jump back between shots. Then swap: the host looks at the joiner.
147. Only the phone out: the other sees it in the hand. Two weapons without the phone: the right-hand one is seen.
148. The same with an outfit, and with a player model of your own (both arms aim, the phone is seen).
149. v0.13.4, two players: one climbs a ladder up and down (s4_start has several), the other watches from the ground. He sees Simon climb, hands and feet on the ladder, no floating arms and nobody left standing at the foot. Host log: `CLIMB player=N is seen climbing by M (his own model)`. Then swap: the host watches the joiner.
150. Watch the ends: getting on, stepping over the top, getting on from the top, and the jump down on the roofs (s4_roofs). When the climb ends Simon stands where he got off, without sliding there, without showing for a moment at the end he came from, and without a flash of the arms. Try a short ladder and a long one, up and down.
151. Both climb the same ladder, and two ladders next to each other: each sees the other climb. Host log: `(a model of its own: ...)`.
152. The same with an outfit, and with a player model of your own (he climbs as plain Simon).
153. The climber's own view is as before, and he gets off normally; K on the ladder still lets him go, and the other sees him standing again.
154. With "Players collide" on: walk through the spot at the foot of the ladder while your teammate climbs. Nothing blocks you.
155. v0.13.4 third build: arrive on a map (host log: `AUTOSAVE map arrival on MAP: saved`), go on to the next map and come straight back within 3 seconds, wait 5 seconds. The host log has `AUTOSAVE map arrival on MAP: saved` again. Then let everyone die: you start with what you had when you came back.
156. Reach a boss (for example the Sawer) and let the fight begin: host log `AUTOSAVE boss fight on MAP: saved`. When it says `not saved yet`, it is tried again every 2 seconds for 30 seconds.
157. v0.14.0, two players through Steam: the joiner picks up a weapon, stands still for 3 seconds, gets killed, and ends his game with the Task Manager while down (the host stays alive). He starts the game and joins again: he has his items and stands where he last stood safely. Host log: `REJOIN player=N left while down; kept their level-change record (weapons=N) and their last safe place`, then `inventory restored (weapons=N), back where they left`.
158. The same, joining again as fast as possible in a game for 2 players: no "Server is full" after about 30 seconds. Host log: `REJOIN player=N dropped from his old slot: ...`.
159. The same on the map right after loading a save, with a weapon picked up after the load: he has that weapon.
160. The joiner ends his game with the Task Manager while alive: back where he stood, with his health.
161. Create Server window, "Flashlight on F" on: F switches a flashlight on and off for both players, each sees the other's beam, the phone's light works beside it. Off (the default): F says there is no F flashlight.
162. v0.14.1, the save that is stuck at the tram (s4_buscity_e1, on the city's side): the host loads it. Within a second the tram's window is gone and you can walk through the tram to the metro side. Host log: `PASSEDEVENT s4_buscity_e1: multiattack1 is over ... (2 way(s) opened)`. Save, load, and go to the city and back: it stays open.
163. A new game or an earlier save, first time through the tram from the metro: the window is whole and the Slower breaks it as always (no PASSEDEVENT line).
164. Host with "Flashlight on F" on, same spot and same view, note the FPS (net_graph 1 or the Steam counter) with (a) no light, (b) only the phone light, (c) only F, (d) both, (e) with the teammate's F on as well. Both players' rc4 logs: `LIGHT flashlight extra work off (unused traces, doubled setup)`.
165. Chapter 5 from the chapter list, or a save on s4_subway2st1 in Chapter 5 with empty sockets: both fuses are in their sockets beside the metro door, and E takes each out. Host log: `METROFUSES s4_subway2st1_e...: the first socket had no fuse in Chapter 5, filled`. Take both to the gate on s4_subway2st3: it opens and the metro comes.
166. Chapter 4, first time at that door: the sockets are empty and ask for a fuse, no METROFUSES line.
167. DownPour on, "DownPour: the Pursuer" on: play 15-20 minutes until the Pursuer appears (host log: `PURSUER due`, then `PURSUER appears at ...`). Nobody is thrown out ("Server shutting down"), and he has his DownPour look.
168. DownPour on: a zombie dies after as many hits as on Hard (70 health). Host log: `DOWNPOUR difficulty: Nightmare's hits (33 values), monster health, ...`.
169. v0.14.1, two players, on a map with fog, rain or grey (and once with DownPour): one dies and respawns, one leaves and rejoins. His screen looks like his teammate's. Host log: `SCREEN player=N got the map's effects again: ...`.
170. s4_forest6_e0, about 651 1462 -1768: one player falls into a pit under a hatch. About 2 seconds later he is back beside his teammate, not on a hatch.
171. s4_forest6_e0: one player goes ahead: down the shaft, below the last hatch, through the exit door. At each place the one still behind is brought to him. Host log: `FOLLOW player=N at ...`.
172. "Flashlight on F" on: the joiner leaves and rejoins, on a normal map and once while a scene runs. F works, and "Players collide" does what the host chose. If not, send the host's log: the lines `REJOIN player=N state: ...` and `LIGHT player=N F ...`.
173. s4_attic, the Doctor, two players on different sides: he aims at both in turn, and nobody behind a wall is hurt. Once through s4_asylum1 with a gun choice, once with `changelevel s4_attic_e0` (host log: `DOCTOR no weapon was chosen before this map: the P345`).
174. Die in the Doctor fight with little health before it: the next try starts with at least 50.
175. s4_asylum1_e1: enter the sobbing room, die before and after the plate appears, start again: both halves come (about 16 s after entering the room) and combine. Also with a save and with leaving the map and coming back. Host log if a half had to be made again: `PLATE ... was lost: made again`.
176. Ending 4, the final boss, two players: each sees the other whole in the wheelchair, with head, right arm and pistol, and hears his shots. Host log: `WHEELCHAIR player=N is seen whole by M`.
177. DownPour on, nightstick against a zombie: 5 body hits instead of 7. Host log at the map start: `MELEE damage x1.5`. DownPour off, on Hard: 7 hits and no such line.
178. After a DownPour game, leave to the main menu and start the original single-player campaign in the same session: melee is as in the original game (host log: `MELEE damage: the game's own values back`).
179. v0.14.1, two players, both updated: one holds only the lantern. The other sees it hanging in his right hand. Host log: `HELD player=N is seen by M with models/storycoop/p_phone.mdl, lantern`. The same with a flare.
180. The lantern with the branch, then with each other one-handed weapon he has (Glock, P345, revolver, VP70, switchblade, nightstick): the other sees the lantern hang from the left hand and the weapon in the right, also while walking, hitting, shooting and after a level change. Then swap: the host watches the joiner.
181. The same with the Maglite and with a flare in place of the lantern. Switch between the phone and the lantern: the item in the hand changes with it.
182. The phone with a pistol and the phone alone look as before (steps 145-148).
183. The phone with each pistol, both players looking: say whose hands miss the pistol, your own or the other player's, and send the newest `rc4-*.log` of the PC that saw it. It has `SECONDWEAPON your hands: ...` for your own and `SECONDWEAPON player N is drawn with ...` for the other player; `SECONDWEAPON ... was off in your hands` means the repair turned it on again.
184. DownPour on, stay alone with the light off until the figure appears (host log: `DOWNPOUR player N sees a teammate who is not there`): it is Simon or your teammate's outfit, not a police officer, and nobody is thrown out.
185. v0.14.2, both players updated, s4_forest5 or another dark forest map: one holds only the lantern. The other sees a lantern, not a phone, and the ground and trees around him lit in the same grey light as around a player's own lantern. Host log: `LANTERN player=N lights the place around him for M`. Then swap: the host looks at the joiner.
186. The lantern with the branch and with the Glock: the same. Switch to the phone: the phone is in the hand and the light around him goes out. The Maglite and the flare beside a weapon are a Maglite and a flare, also with the F flashlight on.
187. The teammate with the lantern does not pulse red from near, the light goes with him while he walks, and it is gone when he puts the lantern away, dies or a scene starts. Say if the FPS drops when he takes it out.
188. v0.14.2, two players, the slot that was stuck (or: changelevel s4_park3_e3 with a fuse in a bag): walk to the two cabins of the park, about
    -21 -680 617 and -388 398 617. Both open. Host log: `CABIN s4_park3_e3: chdoor12 is open and stays open`, the same for chdoor22.
189. The whole way: metro, bus map, the three giants, break one door's planks, park, s4_stad, take the fuse, back to the metro. Save and load once on each
    map. The door you broke open stays open on both sides; the other one still has its planks. No `CABIN` line is needed for that.
190. s4_subway2st3, the sledgehammer: one player takes it, the other waits outside at about -355 -1000 -580. The one outside can walk in at any time. When
    either walks out past -355 -1103 the monster climbs in; if a player stands on its spot it comes once he steps away. Host log: `APPEARWALL s4_subway2st3_e2`.
191. The same on the tram (s4_buscity), in s4_city, s4_hamn2, s4_park3, s4_start and s4_trainride2: the monsters still climb in, nobody runs into an unseen wall.
192. Both updated, two players side by side: walk forward 10 seconds along a long street, then sprint, then sidestep and walk back. Nobody pulls ahead. Send the joiner's `rc4-*.log`: `SPEED the host's walking speed A/B/C counts in this game (this PC's own: D/E/F)` shows whether the two PCs had different speeds, and `SPEED ready: ... whole frame times` that the frame-rate part is on.
193. Both sprint from a full bar until it is empty, then stand still until it is full. Both bars empty and fill at the same time, once on DownPour or Nightmare and once on another difficulty.
194. The joiner leaves, then hosts or plays alone: his own walking speed is back.
195. Branch alone, host and joiner in turn, against a monster that stands and one that walks at you: aim at the body, 10 swings each. Host log: `SWING player=N: monster_... D units away, hit` or `missed`. The same with the nightstick and the switchblade.
196. Both hold a light and the branch (1+2) and swing at different monsters at the same time: each swing hits the monster of the player who made it. Host log: `SWING player=N (dual): ...` for both.

v0.14.3 (2026-12-27), only the host needs the build:
197. Four players (then three), New Game in Chapter 0: watch the whole prologue. After the train scene s4_nightmare loads for everyone. Once more with everybody pressing R. Host log: `PARTY sc3_party_346 moves 4 player(s)` and `PARTY sc3_party_346 runs`. A line `PROLOGUE ... going on` means somebody was not in the end room: send the log.
198. The same game on s4_nightmare and later s4_start: the opening scene starts only when all four are in ("Waiting for players 3/4"). After the scene all four stand in the first room, nobody inside another. Host log: `JOINWAIT ...: scene started with 4 of 4 player(s)`.
199. One of the four closes his game during the prologue: the other three still reach s4_nightmare.

v0.14.3 (2026-12-27), alt-tab: EVERY player needs the build:
200. Three or four players on a story map: one presses Esc (all see *paused*), then alt-tabs. Within a second the others play on. Host log: `AWAY player=N has another window in front`, `PAUSE ended`. He comes back with the menu still open: paused again; he closes it: everyone goes on. Once with a joiner, once with the host.
201. One opens his menu and closes the game from the Task Manager: the others play on at the latest when he is dropped (about a minute).
202. A level change while one alt-tabs during the loading, and another opens his menu on the new map: "Waiting for players" keeps counting, the map starts, nobody stays black.
203. During a skippable scene one player is alt-tabbed: the votes of the others are enough.
204. The host whose game stopped on 2026-12-27: host Chapter 1 with 4 players, then with 2. If it stops again, wait 70 seconds before closing it and send the newest rc4-*.log: it must have a `FRAME`, `STALL` or `FAULT` line. In the second v0.14.3 build the last `HUDINIT` line names the step, and `MEMORY` says how much was free.

AMD and memory (2026-12-27, branch claude/amd-memory, version not chosen), EVERY player needs the build:
205. Install: the last lines say `4 GB mode: ready (cof_coop.exe, ...)`. Run Co-op Mod: the Task Manager shows cof_coop.exe. The newest rc4-*.log has `MEMORY the game may use 4 GB (on: cof_coop.exe)` and `GRAPHICS` with your card. Windows may ask about the firewall once when hosting: allow it.
206. Solo, Chapter 1: play through at least five level changes, watch the water, sprays, phone, flashlight and grey scenes. Anything that looks or sounds different from before: say where. Send the log: `MEMORY at the map's start` should not fall steadily.
207. The AMD player from the error box: host the same map as then. If a box comes again, send the log: it must have a `FATAL` line.
208. The host whose game stops at the first picture: once with this build, and send the log either way.
209. Uninstall: cof_coop.exe is gone, cof.exe is still there and the normal game starts from Steam.

v1.0.0 (2026-12-28), EVERY player needs the build:
210. Three or four players, Chapter 1 (s4_start): save at the recorder after the wake-up scene. It says saved. Load it: all four stand where they were, with their things.
211. Load a save made by two players with a third who is not in it. After about 5 seconds he gets the host's weapons (up to a minute if one of the two is missing). He picks something up; it is still there on the next map.
212. s4_stad: put the fuse in the box, go into the metro, come back in Chapter 5 and take the fuse out. The metro door still opens. Save and load there: still open. Host log: `STADDOOR` only for a save in which it was already locked.
213. The fuse way back once more: metro, bus map, giants, park, s4_stad, take the fuse, back. Save and load on two of the maps. No door behind you is shut again.
214. Try to save when it is not possible (a player still loading): the reason is on the screen. Then save properly, load: every map is as you left it.
215. s4_asylum1: the JOINER chooses the Doctor's weapon. s4_attic: the Doctor holds that one. Host log: `DOCTOR weapon=N ... from player=2`.
216. The Doctor with three players: he shoots at each in turn, nobody is hit through a wall. The one he aims at closes the game: he goes on with the others, also when only one is left.
217. DownPour, 60 health: the next map starts with 60, not more.
218. Chapter start from the menu, a player leaves on that map and rejoins: he has his own things and is not moved to the chapter's start.
219. Four players through the scenes that end in a small room: nobody stays behind in a black room.
220. Steam closed, click Run Co-op Mod: the launcher says it opens Steam, then the game starts by itself. Task Manager shows cof_coop.exe. Signed out of Steam: nothing starts and the launcher says to sign in and click again.

Achievements (2026-12-28, branch claude/achievements), EVERY player needs the build:
221. Main menu: six rows, Host, Join, Player Model, Achievements, Options, Quit, and each one opens its own thing. Achievements: Next turns the six pages, Close and the red button close it.
222. Two players: one goes down, the other revives him. The one who revived sees the popup at the bottom right for 6 seconds with a sound; the other reads who earned it. Again: no popup.
223. Kill the Sawer: both get "Eye for an Eye". Quit the game, start it, open Achievements: it is in colour, the count at the top right is right.
224. Finish a chapter in DownPour: "Bring a Coat" shows when the name of the next chapter appears.
225. The popup during a scene, with the HUD hidden (it waits), and right before a level change: no black picture, no wrong colours, nothing missing from the HUD after it.

DownPour on the day maps (2026-12-28, branch claude/downpour-day), EVERY player needs the build and Install:
226. DownPour on, the boat lake: dark night clouds, no sunrise, dark ground and jetty, no birds. Host log: `DOWNPOUR s4_lake_e..: its dark copy s4_lake_e.._dp` and `DOWNPOUR sky: the night clouds instead of the day sky`. Row across: the sky stays in place around you, also for the joiner.
227. The same on the day forest, the forest sewers (the lamps below are as bright as before), the day asylum and the three villages. Say where it is too dark to find the way with the light on.
228. Save on the lake or in a village, leave, load it: still night. Load a save made there with an older version: night too. Go on to the next map and back.
229. DownPour off, the same maps: the day sky, daylight and birds as in the game.

The click of the menu's buttons (2026-12-28, branch claude/menu-click):
230. Main menu: each row (Host, Join, Player Model, Achievements, Options, Quit) clicks once when pressed, Host and Options at once and not again when their window closes. Next, Done, Cancel on the pages click too. The game's sound volume at half and at 0: the click follows. A computer in the story: as in the game, no new click. Host log: `MENU buttons click`.

The game's folder (2026-12-29, branch claude/game-folder), the launcher only:
231. GAME FOLDER in the launcher: choose cof.exe in the game's folder. The line at the bottom shows that folder, and it is still there after closing the launcher and after a new ZIP. A folder without the game: a box says what the right one looks like.
232. A player whose game was not found: Install asks for the folder by itself, then installs. Run Co-op Mod starts that copy.
233. Linux: `bash coop.sh`, 4, type or drag in the folder with cof.exe. Install and Run use it.

Sophie, David and Dr. Purnell (2026-12-30, branch claude/character-skins), EVERY player needs the build and Install:
234. Player Model page: after the outfits come Sophie, David and Dr. Purnell, each with its picture. Done, then Hands "same as the model": David has the Leatherhoff sleeve, the other two Simon's.
235. Two players, one as each of the three: the other sees the person walk, crouch, jump, go down and be revived; face, hair and Purnell's visor look right in the dark and in a flashlight. Host log: `MODEL player=1 is story_sophie`.
236. The same with a gun and the phone, the lantern, a flare, the knife, the shotgun: the things sit in the hands as with Simon.
237. Up and down a ladder, also while the other one climbs or watches from a keypad: the person climbs, not Simon and not two arms.
238. A player with v1.0.0 joins a game where someone is Sophie: everyone sees Simon, never a police officer, and Sophie's player reads why. When he leaves, Sophie is back.

Resolution (2026-12-30, docs/LINUX_RESOLUTION.md):
239. Windows, co-op mod: Options, Video, another resolution, Apply. The game comes back in the new size, the co-op menu is there, Host starts a chapter. Then change it back.
240. The same with a friend joining afterwards.
241. Linux, no resolution picked yet: `bash coop.sh`, 2 says "Resolution: ...", the game starts in the screen's size. The next start does not say it again.
242. Linux: pick another size in the game's launcher window at the second start: it is used.

## Player reports on v1.1.0 (2026-12-31)

243. Steam join after a stopped one: the friend joins through Join, and closes his game while the map still loads. He starts it and joins again, twice. He gets in each time; the host log has no "his link through Steam is gone" right after "a friend linked".
244. The host dies, his partner starts a long ladder climb, the host presses SPACE (30 s after he died) during the climb. He sees and moves at once, and his guns, phone and knife are back. Host log: "not held by the cutscene wait", then "RESPAWN player=1 back: inventory restored".
245. The same with the two roles changed, and once while the partner watches a real cutscene: the picture may stay black until the scene ends, then controls, HUD and items are back without a loading door.
246. Asylum telescope: both players use it at the same time, turn the view, and leave one after the other with E or the left mouse button. Nobody is stuck, and both can use it again.
247. One player finds the number in the telescope while the other still looks: the other can still leave.

## Player reports on v1.1.1 (2027-01-01)

248. Joiner (by Steam and by IP): drop a weapon, go through a door to another map. It is not back in his bag there, nor after the next door.
249. Joiner: pick up a fuse, go through a door. He still has it; after it is used and one more door it is not back.
250. Joiner: use the syringe, go through a door. It stays used. Host log: no "is known by another ID now".
251. Endings 1-3, last fight (s4_ending1c, 2c, 3c): skip the scene with R. 14 s later the gates on both sides go down and the monsters come at 17 s.
252. The same fight with two players: one places the valve, the other's copy goes too. The next wave comes each time until all four are placed.
253. Everyone dies in that fight after a skipped scene: after the restart the monsters come again.
254. A save stuck in that fight from v1.1.1 or before: a valve is given to the players about 12 s after everyone is in (host log "VALVE on").
255. Host and a friend through Steam, several level changes: the wait is shorter than in v1.1.1. Host log: "LOADNET player=2 has the map's data N s after his game asked for it (M pieces sent ahead)" beside "LOADWAIT released".
256. A friend joins from the menu in the middle of a map, and three or four players change the level together: everyone gets in, nobody sees "retrying connection".
257. If someone does: the host's log, then sc_fastload 0 in the host's console and the same place again.

## "Failed to initialize authentication interface" (2027-01-02)

258. Steam open at its sign-in window, click Run Co-op Mod: the launcher says to sign in, and the game starts by itself after that.
259. Steam signed in, click Run Co-op Mod: the game starts as fast as before, the launcher shows nothing new.
260. Steam in offline mode: the game starts, at most 30 s later than before.
261. Write 480 into steam_appid.txt in the game folder, click Run Co-op Mod: the game starts and the file says 223710 again.

## Officers as player models (2027-01-02, branch claude/officer-skins), EVERY player needs the build and Install

262. Player Model page: after Dr. Purnell come Officer 1 to 4, each with his picture. Done, then Hands "same as the model": the picture shows the police uniform's arm.
263. As an officer in first person: dark uniform sleeve and black gloves with every weapon and the phone, also after a level change and a respawn. Officer 3 has darker fingers.
264. A partner sees the officer with each weapon, with pistol and phone, the lantern, a flare, and on a ladder.
265. Hands set to Simon or a costume: those arms, not the uniform. Back to "same as the model": the uniform again.
266. A player with v1.1.2 or older joins: everyone sees Simon in the officer's place, and the officer's player reads why. Sophie, David and Dr. Purnell still show if that player's version has them.

## The menu at a map change, 15 FPS after alt-tab (2027-01-02, every player needs the build)

267. Host and a friend, many level changes: nobody stays in the menu. If the menu stays, wait 20 s without clicking: the map comes by itself. That player's log: "MAPJOIN".
268. In the game, alt-tab to Discord for some seconds and back, several times, also quickly and also with the menu open: the FPS are as before within a second. That player's log: "FOCUS" lines, if any.
269. Stay alt-tabbed for a minute while the others play on: they are not stuck, and the game does not come to the front by itself.
