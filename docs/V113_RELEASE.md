# Cry of Fear co-op v1.1.3 (2027-01-02): police officers as skins, the menu after a level change, alt-tab, a start that checks Steam

v1.1.2 plus the items below. Maps are byte-identical to v1.1.2. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| Player models | Officer 1 to 4: the four police officers of the game's own co-op, after Dr. Purnell on the Player Model page. Install builds them from the player's own game files. With hands set to "same as the model" the first-person arms wear the police sleeves and gloves. While a player in the game has v1.1.2 or older, everyone sees Simon instead and the officer's player is told why |
| Stuck in the menu after a level change | A player's game asks the host for the new map once. If that request was lost, nobody asked again and the menu stayed until he restarted the game. The game now asks again when nothing has come for about 6 s, and connects again after the second try. His log then has a "MAPJOIN" line |
| Low FPS after alt-tab | The engine runs slowly while it thinks its window is in the background. If it still thinks so when the window is in front again, the mod corrects it within about 0.3 s. This is the likely cause, not a proven one; the player's log has "FOCUS" lines |
| "Failed to initialize authentication interface" | The game shows this and closes when it can't reach a signed-in Steam. Run Co-op Mod now waits up to 30 s for the sign-in when Steam is open but nobody is signed in, and puts the right game number into `steam_appid.txt`. If the game still stops there, the launcher closes the message and says what to do, or lets Steam start the game. READ ME.txt has the steps |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v1.1.3 |

## Tests

23 native suites and the Node tests pass. Test steps 258-269 in V010_TEST.md. Nothing was run in the game.

Also in this version: menu credit v1.1.3, launcher 1.1.3.
