# Cry of Fear co-op v0.12.8 (2026-12-20): teammates' flashlights, Steam friends on Linux, ladder review

v0.12.7 plus the items below. Maps are byte-identical to v0.12.7. None of these changes has been tried in the game yet.

| Area | Change |
|---|---|
| Teammates' flashlights | A teammate's light was only a small glow around him (phone in the hand), or nothing at all (Glock light, or the phone light while he holds something else). Your game now draws it as a real flashlight beam with the game's own flashlight texture, for the phone, the Glock light and the Maglite. It points where he looks, up and down too. It goes out while he is down, while either of you is in a cutscene, and about a second after he is out of your sight and the game stops sending him |
| Your own phone light | The light of the player in slot 1 or 2 could put out your own phone light. Teammates' lights no longer share its place |
| Steam friends on Linux | The co-op mod asked Steam for a version of its user interface that Proton 7 does not have. Steam friends stayed off without a message, and Join showed the IP box instead of the friends page. It now also takes the older versions. If the friends page still cannot open, the game says why, and the log has the reason and the Wine version. coop.sh shows the Proton version and warns when it is older than 7. Whether the reported player was on Proton 7 is not known |
| Ladders | The check added in v0.12.7, which lets a player go when his climb has come apart, could take a good climb for a broken one: after pressing E on a ladder while falling or at a run, and close to the limit on the longest climb animation. Both are fixed; a player who holds W or S while nothing moves is now let go after 35 seconds (it was 6) |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.12.8 |

On Linux, if the friends page does not open: in Steam, right-click Cry of Fear, Properties, Compatibility, and pick Proton 8 or newer. Then send the log if it still fails.

## Tests

test-story.cpp: which light each player's game is sent, for the phone in the hand and in the pocket, the Glock light and the Maglite, for a game that reports the fix and for one that does not. test-gamebytes.cpp: the light changes fit the real client.dll. test-qol2.cpp: Steam clients with and without the newer user interface. The interface versions were checked against the source of Proton 6.3 to 10; nothing was run on Linux. test-ladder.cpp: a fall and a slide during a climb, and the longest climb animation; the new cases were seen failing without their fix.

Also in this version: menu credit v0.12.8, launcher 0.12.8.
