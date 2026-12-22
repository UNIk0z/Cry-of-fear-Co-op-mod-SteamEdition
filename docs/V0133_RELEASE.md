# Cry of Fear co-op v0.13.3 (2026-12-22): teammates' hands while dual wielding

v0.13.2 plus the item below. Maps are byte-identical to v0.13.2. This change has not been tried in the game yet.

| Area | Change |
|---|---|
| A teammate who dual wields | You now see what a teammate holds while dual wielding: the phone in the left hand, and the Glock, P345, revolver, VP70, switchblade, nightstick or branch in the right. The game shows empty hands for this. With a gun, the right arm keeps aiming and shooting and the left arm holds the phone in front |
| The phone alone | A teammate who holds only the phone is seen with it |
| Two weapons without the phone | The weapon in the right hand is seen; the other hand still looks empty |
| Your own player model | With a player model of your own (not Simon or his outfits), the items are seen too, but both arms keep the game's two-handed aim |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.13.3 |

## How it works

The game draws one weapon model per teammate and gives none for a dual wielder. Install builds eight models (models/storycoop) from your own game files, a weapon and the phone in one, and adds four poses to Simon's model and his outfits. No game file is changed. A weapon model of the game that is missing or changed is left out, and the installer says so.

## Tests

The models are built from the game's files and read back piece by piece, in the layout the engine needs; the Windows and the Linux installer give the same bytes. test-story.cpp: what each player's game is sent for each pair, with older games, missing models, outfits and own player models. 19 native suites and the Node tests pass. Nothing was run in the game.

Also in this version: menu credit v0.13.3, launcher 0.13.3.
