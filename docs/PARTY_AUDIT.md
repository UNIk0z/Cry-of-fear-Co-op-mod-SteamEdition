# Maps built for a party of two (audit of 2026-12-27)

Made by scripts/audit-party.mjs from the 194 served maps. Read from the map data; no map was run in the game.

- Affected: 3 (cof_campaign_story4, s4_nightmare, s4_start). All are covered by the adapter.
- Cannot be told: 0.
- Not affected: 191.

## Affected maps

### cof_campaign_story4

- Party move `sc3_party_346` (from kunitei2): carried players 1 and 2 only. One holding point, shared by all.
- Zone `sc_begin_story` counts the players for `sc3_ready_count` (limit 2, then `multiintroduct`): the limit follows the players.
- Zone `sc4_final_zone` counts the players for `sc4_final_count` (limit 2, then `sc_level_291`): the limit follows the players.

### s4_nightmare

- Party move `sc3_party_254` (from pulla): carried players 1 and 2 only. Places for players 3 and 4: (-75 -149 39) and (41 -149 39).
- Party move `sc3_party_434` (from beforetele): carried players 1 and 2 only. Places for players 3 and 4: (-739 -1452 -283) and (-739 -1336 -283), unless the wall the scene switches there (walltoggle) is closed; then they share the places of 1 and 2.
- The scene `sc3_spawn_complete` started at player 2's HUD: it now waits for every client that is loading.

### s4_start

- Party move `sc3_party_536` (from mainteleport): carried players 1 and 2 only. Places for players 3 and 4: (-135 -2684 -793) and (-171 -2720 -793).
- Party move `sc3_party_537` (from 1teleport): carried players 1 and 2 only. Places for players 3 and 4: (641 -2986 -730) and (671.61 -2876.09 -730), unless the wall the scene switches there (block) is closed; then they share the places of 1 and 2.
- The scene `sc3_spawn_complete` started at player 2's HUD: it now waits for every client that is loading.

## Other counters above 1 (events, not players)

| Map | Counter | Limit | Used by |
|---|---|---|---|
| s4_buscity2_e0 | cunter1 | 3 | func_breakable |
| s4_buscity2_e0 | cunter2 | 3 | func_breakable |
| s4_buscity2_e1 | cunter1 | 3 | func_breakable |
| s4_buscity2_e1 | cunter2 | 3 | func_breakable |
| s4_buscity2_e2 | cunter1 | 3 | func_breakable |
| s4_buscity2_e2 | cunter2 | 3 | func_breakable |
| s4_down | hasse | 4 | monster_faceless |
| s4_ending1c | valvecount | 4 | func_valve |
| s4_ending1c | countgate | 4 | func_valve |
| s4_ending2c | valvecount | 4 | func_valve |
| s4_ending2c | countgate | 4 | func_valve |
| s4_ending3c | valvecount | 4 | func_valve |
| s4_ending3c | countgate | 4 | func_valve |
| s4_ending5c | mycunt1 | 4 | monster_twitcher2 |
| s4_ending5c | mycunt2 | 4 | monster_twitcher2 |
| s4_ending5c | mycunt3 | 6 | monster_twitcher2 |
| s4_ending5c | mycunt4 | 8 | monster_twitcher2 |
| s4_hamn_e0 | ewwe | 3 | func_breakable |
| s4_hamn_e0 | cunter | 3 | func_breakable |
| s4_hamn_e1 | ewwe | 3 | func_breakable |
| s4_hamn_e1 | cunter | 3 | func_breakable |
| s4_start2 | cof_note243_dispatch | 2 | each player once; one place per player, up to 4 |
| s4_start2 | cof_note243_dispatch | 3 | each player once; one place per player, up to 4 |
| s4_start2 | cof_note243_dispatch | 4 | each player once; one place per player, up to 4 |
| s4_start2 | cof_note242_dispatch | 2 | each player once; one place per player, up to 4 |
| s4_start2 | cof_note242_dispatch | 3 | each player once; one place per player, up to 4 |
| s4_start2 | cof_note242_dispatch | 4 | each player once; one place per player, up to 4 |
| s4_subway2st1_e0 | cunters | 2 | func_button |
| s4_subway2st1_e1 | cunters | 2 | func_button |
| s4_subway2st1_e2 | cunters | 2 | func_button |
| s4_subway2st1_e3 | cunters | 2 | func_button |
| s4_subway2st1_e4 | cunters | 2 | func_button |
| s4_subway2st3_e0 | cunters | 2 | func_button |
| s4_subway2st3_e1 | cunters | 2 | func_button |
| s4_subway2st3_e2 | cunters | 2 | func_button |
| s4_subway2st3_e3 | cunters | 2 | func_button |

## Every map

| Map | Result |
|---|---|
| cof_campaign_story4 | affected, covered |
| s4_apartment1_e0 | not affected |
| s4_apartment1_e1 | not affected |
| s4_apartment1_e2 | not affected |
| s4_apartment1_e3 | not affected |
| s4_apartment1_e4 | not affected |
| s4_apartment1_e5 | not affected |
| s4_apartment1_e6 | not affected |
| s4_apartment1_e7 | not affected |
| s4_apartment2_e0 | not affected |
| s4_apartment2_e1 | not affected |
| s4_apartment2_e2 | not affected |
| s4_apartment2_e3 | not affected |
| s4_apartment3_e0 | not affected |
| s4_apartment3_e1 | not affected |
| s4_apartment3_e2 | not affected |
| s4_apartment3_e3 | not affected |
| s4_apartment3_e4 | not affected |
| s4_apartment3sick_e0 | not affected |
| s4_apartment3sick_e1 | not affected |
| s4_apartment3sick_e2 | not affected |
| s4_apartment3sick_e3 | not affected |
| s4_apartment3sick_e4 | not affected |
| s4_apartment4_e0 | not affected |
| s4_apartment4_e1 | not affected |
| s4_apartment4_e2 | not affected |
| s4_apartment4sick_e0 | not affected |
| s4_apartment4sick_e1 | not affected |
| s4_apartment4sick_e2 | not affected |
| s4_apartment5_e0 | not affected |
| s4_apartment5_e1 | not affected |
| s4_apartmentsick_e0 | not affected |
| s4_apartmentsick_e1 | not affected |
| s4_asylum1_e0 | not affected |
| s4_asylum1_e1 | not affected |
| s4_asylum1_e2 | not affected |
| s4_asylum1dark_e0 | not affected |
| s4_asylum1dark_e1 | not affected |
| s4_asylum1day_e0 | not affected |
| s4_asylum1day_e1 | not affected |
| s4_asylum2_e0 | not affected |
| s4_asylum2_e1 | not affected |
| s4_asylum2dark_e0 | not affected |
| s4_asylum2dark_e1 | not affected |
| s4_asylumb_e0 | not affected |
| s4_asylumb_e1 | not affected |
| s4_attic_e0 | not affected |
| s4_attic_e1 | not affected |
| s4_avlopp_e0 | not affected |
| s4_avlopp_e1 | not affected |
| s4_basement_e0 | not affected |
| s4_basement_e1 | not affected |
| s4_bridge_e0 | not affected |
| s4_bridge_e1 | not affected |
| s4_broscene_e0 | not affected |
| s4_broscene_e1 | not affected |
| s4_buscity2_e0 | not affected |
| s4_buscity2_e1 | not affected |
| s4_buscity2_e2 | not affected |
| s4_buscity_e0 | not affected |
| s4_buscity_e1 | not affected |
| s4_buscity_e2 | not affected |
| s4_city2_e0 | not affected |
| s4_city2_e1 | not affected |
| s4_city_e0 | not affected |
| s4_city_e1 | not affected |
| s4_city_e2 | not affected |
| s4_city_e3 | not affected |
| s4_college1_e0 | not affected |
| s4_college1_e1 | not affected |
| s4_college1dark_e0 | not affected |
| s4_college1dark_e1 | not affected |
| s4_college1dark_e2 | not affected |
| s4_college2_e0 | not affected |
| s4_college2_e1 | not affected |
| s4_down | not affected |
| s4_ending1_e0 | not affected |
| s4_ending1_e1 | not affected |
| s4_ending1b_e0 | not affected |
| s4_ending1b_e1 | not affected |
| s4_ending1c | not affected |
| s4_ending2_e0 | not affected |
| s4_ending2_e1 | not affected |
| s4_ending2b_e0 | not affected |
| s4_ending2b_e1 | not affected |
| s4_ending2c | not affected |
| s4_ending3_e0 | not affected |
| s4_ending3_e1 | not affected |
| s4_ending3b_e0 | not affected |
| s4_ending3b_e1 | not affected |
| s4_ending3c | not affected |
| s4_ending4_e0 | not affected |
| s4_ending4_e1 | not affected |
| s4_ending4b | not affected |
| s4_ending5_e0 | not affected |
| s4_ending5_e1 | not affected |
| s4_ending5b_e0 | not affected |
| s4_ending5b_e1 | not affected |
| s4_ending5c | not affected |
| s4_forest1_e0 | not affected |
| s4_forest1_e1 | not affected |
| s4_forest2_e0 | not affected |
| s4_forest2_e1 | not affected |
| s4_forest3_e0 | not affected |
| s4_forest3_e1 | not affected |
| s4_forest4_e0 | not affected |
| s4_forest4_e1 | not affected |
| s4_forest5_e0 | not affected |
| s4_forest5_e1 | not affected |
| s4_forest6_e0 | not affected |
| s4_forest6_e1 | not affected |
| s4_forest7_e0 | not affected |
| s4_forest7_e1 | not affected |
| s4_forest7_e2 | not affected |
| s4_forestday_e0 | not affected |
| s4_forestday_e1 | not affected |
| s4_fsewer1_e0 | not affected |
| s4_fsewer1_e1 | not affected |
| s4_hamn2_e0 | not affected |
| s4_hamn2_e1 | not affected |
| s4_hamn3_e0 | not affected |
| s4_hamn3_e1 | not affected |
| s4_hamn3_e2 | not affected |
| s4_hamn3_e3 | not affected |
| s4_hamn_e0 | not affected |
| s4_hamn_e1 | not affected |
| s4_lake_e0 | not affected |
| s4_lake_e1 | not affected |
| s4_nightmare | affected, covered |
| s4_park2_e0 | not affected |
| s4_park2_e1 | not affected |
| s4_park2_e2 | not affected |
| s4_park3_e0 | not affected |
| s4_park3_e1 | not affected |
| s4_park3_e2 | not affected |
| s4_park3_e3 | not affected |
| s4_park_e0 | not affected |
| s4_park_e1 | not affected |
| s4_roofs2_e0 | not affected |
| s4_roofs2_e1 | not affected |
| s4_roofs_e0 | not affected |
| s4_roofs_e1 | not affected |
| s4_sewer2_e0 | not affected |
| s4_sewer2_e1 | not affected |
| s4_sewer3_e0 | not affected |
| s4_sewer3_e1 | not affected |
| s4_sewer_e0 | not affected |
| s4_sewer_e1 | not affected |
| s4_stad_e0 | not affected |
| s4_stad_e1 | not affected |
| s4_stad_e2 | not affected |
| s4_start | affected, covered |
| s4_start2 | not affected |
| s4_start_e0 | not affected |
| s4_start_e2 | not affected |
| s4_subtunnel1_e0 | not affected |
| s4_subtunnel1_e1 | not affected |
| s4_subtunnel2_e0 | not affected |
| s4_subtunnel2_e1 | not affected |
| s4_subway1st1_e0 | not affected |
| s4_subway1st1_e1 | not affected |
| s4_subway2st1_e0 | not affected |
| s4_subway2st1_e1 | not affected |
| s4_subway2st1_e2 | not affected |
| s4_subway2st1_e3 | not affected |
| s4_subway2st1_e4 | not affected |
| s4_subway2st2_e0 | not affected |
| s4_subway2st2_e1 | not affected |
| s4_subway2st2_e2 | not affected |
| s4_subway2st2_e3 | not affected |
| s4_subway2st3_e0 | not affected |
| s4_subway2st3_e1 | not affected |
| s4_subway2st3_e2 | not affected |
| s4_subway2st3_e3 | not affected |
| s4_subwaysick1_e0 | not affected |
| s4_subwaysick1_e1 | not affected |
| s4_subwaysick2_e0 | not affected |
| s4_subwaysick2_e1 | not affected |
| s4_trainride2 | not affected |
| s4_trainride_e0 | not affected |
| s4_trainride_e1 | not affected |
| s4_trainride_e2 | not affected |
| s4_trainscene_e0 | not affected |
| s4_trainscene_e1 | not affected |
| s4_village1_e0 | not affected |
| s4_village1_e1 | not affected |
| s4_village2_e0 | not affected |
| s4_village2_e1 | not affected |
| s4_village3_e0 | not affected |
| s4_village3_e1 | not affected |
| s4_village3_e2 | not affected |
| s4_village3_e3 | not affected |
| s4_village3_e4 | not affected |
| s4_village3_e5 | not affected |
