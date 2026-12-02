# Cry of Fear co-op v0.11.1 (2026-12-03): the valves' electricity hurts Mace again

Katz 2026-12-03: "either in downpour or in general the electricity that is supposed to damage mace is not working (when u turn the valve) fix it", as 0.11.1 from 0.11.0 (the 0.12.0 work stays on its own branch). v0.11.0 plus one fix. Maps are byte-identical to v0.11.0.

| Item | Cause | Change |
|---|---|---|
| Turning a valve in the Mace fight (s4_sewer3) did not hurt Mace, with or without DownPour | Since v0.10.8 the adapter widens every living monster's abs box to cover its animation. The engine also reads its water from that box, and the wider box put the point it tests under the floor: Mace was never "in the water", and the valves' shock hurts him only in the water | The box keeps the game's own bottom and centre, so the engine finds the water where the game does. Shots still hit the parts of a monster outside its move hull |

## Mace and the valves

The map: each of the four valves (func_valve) starts a multi_manager (but1-but4) that fires `fittfanfittfan` 3 s later, a `cof_cracker` with dmg 50. cof_cracker (decomp effects.cpp, `CCofCracker::Use`) hurts every monster_sewerboss and player within 1024 units whose `waterlevel` is above 0, with DMG_SHOCK, the only damage Mace takes (CoF_SewerBoss.cpp `TakeDamage`). The served s4_sewer3_e0/e1 have the same chain as the game's c_sewer3.

Cause: the engine sets a monster's waterlevel in `SV_CheckWaterTransition` (engine sv_phys.c) from its abs box: the contents of the point at the box's centre, 1 unit above its bottom. v0.10.8 (coop-runtime.hpp `monster_abs_box`, run after the game's SetAbsBox) made the box cover the sequence box, 12% larger (at least 2 units) and 1 unit more on every side. For a monster standing on the floor that moved the bottom about 12 units under its feet, so the tested point was inside the floor (solid, not water): waterlevel 0 for every living monster, and no shock ever reached Mace. A sequence reaching forward also moved the centre sideways, out of a narrow pool.

Change (coop-runtime.hpp `monster_abs_box`): the bottom of the box stays where the game's SetAbsBox puts it, and the box grows in x and y by the same amount on both sides of the game's centre. The engine's water point is then the game's own. Upward and sideways the box still covers the animation, so the v0.10.8 hitbox fix stays.

Test: test-qol2.cpp, v0.10.8 hitbox block: a monster standing on the floor of a narrow pool, with a sequence reaching 60 units forward, is in the water by the engine's test (centre of the box, 1 unit above its bottom) before and after the adapter's box. The fixture failed at that assertion on v0.11.0 and passes now.

Also in this version: menu credit v0.11.1, launcher 0.11.1.
