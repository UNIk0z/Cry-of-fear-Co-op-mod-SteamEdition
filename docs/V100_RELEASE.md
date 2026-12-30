# Cry of Fear co-op v1.0.0 (2026-12-28): logic review for 1 to 4 players

v0.14.4 plus the items below. Maps are byte-identical to v0.14.4. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| Achievements | New: 24 of the mod's own, a popup when you earn one and an Achievements row in the main menu. Each player's progress is on his own PC. Steam's achievements are not touched (ACHIEVEMENTS.md) |
| Saves with 3 or 4 players | The recorders of Chapter 1 refused every save with 3 or 4 players. They work now, and players 3 and 4 come back where they stood |
| A friend who is not in the save | He counted as loading until the next map, and what he picked up was lost there. Now he starts after a few seconds and gets the host's weapons |
| Way back through the stadium | Taking the fuse back out locked the metro door for good. Once open it stays open, also in older saves |
| Doors shut again after a load | A save that was refused could push out the stored doors and items of the last good save. It can't any more |
| The Doctor | The weapon a player chooses for him is kept for everyone (another player's old choice could undo it). When the player he aims at leaves, he goes on with the others |
| Small rooms | Players 3 and 4 no longer stay behind after a scene that ends in a small room |
| Boss health bar | A player still loading when the fight starts gets the bar once he is in |
| DownPour on the day maps | The boat lake, the day forest, the forest sewers, the day asylum and the villages have a night sky and night light like the rest of DownPour; the endings have night clouds. Without DownPour they are as in the game |
| DownPour | It no longer gives 50 health at every map change, and a save keeps the difficulty the host chose |
| Rejoin on a chapter's first map | No second set of weapons, no move back to the start |
| Refused saves | The host sees the reason on the screen |
| Steam closed | Run Co-op Mod opens Steam first and starts the game once you are signed in. Before, the game started with 2 GB instead of 4 and nothing said so |
| Updates | The launcher also finds a newer build of the same version number (for packages from v1.0.0 on) |
| Menu | The buttons of the main menu and of its pages make a click |
| Install | An Install that was cut off leaves no broken cof_coop.exe |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v1.0.0 |

## Not proven

Whether the refused save was the cause of the park doors that were shut after a load on 2026-12-25: there is no log of that game.
The host's game that stops after the first picture of a map (V0143_RELEASE.md) is still open. The whole game with more than 2 GB in use has not been tried.

## Tests

21 native suites and the Node tests pass (the first 1.0.0 pack also ran 18 suites with their memory above 2 GB), with new cases for these fixes. Nothing was run in the game. Findings: V100_REVIEW.md. Test steps 210-230 in V010_TEST.md.

This pack replaces earlier ones of the same day (without achievements, without the DownPour night levels). All say v1.0.0; Install over the earlier one says "an earlier build" and updates it.

Also in this version: menu credit v1.0.0, launcher 1.0.0.
