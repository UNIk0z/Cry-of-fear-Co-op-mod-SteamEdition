# Cry of Fear co-op v0.11.2 (2026-12-04): revive after a story teleport, bosses hold one target, endings

Katz 2026-12-04, after a playthrough: "when a player goes down and then cutscene happens which teleports the downed player, it doesnt teleport the collision box for the player revive ... the bosses get confused between players, we need to make AI not get confused otherwise they get stuck targeting one of them without doing much", and "make sure the ending flags are also properly saved and that the ending wheelchair and all of that stuff is fixed that needs fixing". v0.11.1 plus these fixes. Maps are byte-identical to v0.11.1.

| Item | Cause | Change |
|---|---|---|
| A downed player moved by a story teleport (a cutscene started by another player) could not be revived | The game revives a body only while it is on the ground. The body was put up to 36 units above the floor and, as a dead body does not move, it never landed: never "on the ground" again | The body is put on the floor under its new spot and counts as on the ground at once |
| Bosses switched between players and stood there doing little | The game's AI takes the nearest player it sees, and each change of that player interrupts what the boss was doing; with two players at about the same distance it starts over again and again. The Doctor kept the host as its target for the whole fight, down or not | Each boss holds one target. It changes only when that player is down or gone, after 3 s out of sight while another player is in sight, or after 10 s while another player in sight is nearer by 64 units. The Doctor's own target follows it. Alone, nothing changes |
| Ending 4b: the wheelchair Simon only ever shot at the host | It keeps the first player and aims and fires at that player's wheelchair | It takes the boss target above, when that player has a wheelchair (every player gets one) |
| Ending choices after a game over with saving off | With no save of the map, a game over restarts it with what everyone had on entering it, but the ending flags, the doctor's weapon and the health cap kept what the failed try chose (a P345 given and then undone still counted) | They go back to their values on entering the map. A save of the map is still loaded and wins |

## Checked, no change needed

- Ending flags (roof boss killed, P345 given, package delivered) are shared by every player, kept across map changes, saved with each checkpoint and cleared for a new campaign.
- Ending 4b: every player gets a wheelchair, players who join later too, and the stop at the end reaches everyone. The boss bar reaches every player.
- The strangle endings use the same valve chain as chapter 8 (fixed in v0.5); the credits reach every player.

## Tests

test-qol2.cpp: a downed body moved by the story is on the floor and on the ground; the boss target sequence (nearest, no flip, down, out of sight, 10 s hold), the Doctor's and the wheelchair Simon's target. test-story.cpp: a game over with no save undoes the failed try's ending choice, and a loaded save still wins. Each failed before its fix and passes now.

Also in this version: menu credit v0.11.2, launcher 0.11.2.
