# Cry of Fear co-op v0.13.4 (2026-12-22): teammates climb ladders as Simon

v0.13.3 plus the item below. Maps are byte-identical to v0.13.3. This change has not been tried in the game yet.

| Area | Change |
|---|---|
| A teammate on a ladder | You now see Simon climbing, in his own outfit, instead of two floating arms: hands and feet on the rungs, stepping over the top, turning round and jumping down where the ladder has that. It works on every ladder of the game, with the same moves and the same speed as the climber sees |
| His body at the foot | The body that stood at the foot of the ladder during the climb is no longer seen, and with player collision on nobody bumps into it |
| Both climbing at once | Each of you sees the other climb as well |
| Your own player model | With a player model of your own (not Simon or his outfits), your teammates see plain Simon while you climb |
| Dual wielding | Everything from v0.13.3: the phone and the weapon are seen in a dual wielder's hands |
| Going back to an earlier map | The game is saved again when you arrive there, also when no save was made in between. Before, a game over on such a return could load the old save of that map and undo what you had done since |
| Boss fights | When the save at the start of a boss fight does not work the first time, it is tried again. Before, a game over could start you at the entrance of the map instead |
| A damaged save file | The next save in that slot works again; the damaged file is kept beside it as slotN.cofsave.damaged. Before, that slot refused every later save |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.13.4 |

What the climber sees does not change.

## How it works

The game plays a climb on a model of two arms that the climber looks from, and leaves his body where he got on. Install adds 15 climbing moves to Simon's model and his outfits, one for each move of the arms, with the same length and speed. The host sends teammates Simon with that move in place of the arms. No game file is changed.

## Tests

The moves are built into the models from the game's files and read back frame by frame: he stays with the climber's view, his hands hold the rungs the game's hands hold, no limb jumps, and one move leads into the next. All 125 ladders in 63 maps use only these moves. The Windows and the Linux installer give the same bytes. test-story.cpp: what each player's game is sent in every case (watching, climbing too, at a keypad, in a scene, an older game, outfits, own player models). 19 native suites and the Node tests pass. Nothing was run in the game.

Second build (bug check, 2026-12-22): when a climb ends, Simon no longer shows for a moment at the end of the ladder he came from.

Third build (full review, 2026-12-22): the three save fixes above. test-checkpoint.cpp and test-checkpoint-runtime.cpp cover each one, and each test fails without its fix.

Also in this version: menu credit v0.13.4, launcher 0.13.4.
