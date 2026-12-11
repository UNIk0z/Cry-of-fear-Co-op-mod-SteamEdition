# Cry of Fear co-op v0.12.3 (2026-12-11): the Steam link starts from both ends

v0.12.2 plus the items below. Maps are byte-identical to v0.12.2.

| Item | Change |
|---|---|
| Joining a Steam friend | A friend could get into the host's Steam lobby and then wait for ever at "linking through Steam": the host's game never answered. The host now reaches out too. Every second it sends each friend in its lobby a short hello of its own, which accepts that friend's Steam session from the host's side, and the friend answers it at once. Before, the link depended on the host accepting the friend's first message, which Steam can leave pending |
| Logs for a link that waits | While a link is not up, both games write what Steam knows of it every 5 s (the relay network's state, the link's state, Steam's reason code, the last send error: numbers only). The friend's game writes these lines itself now: before, they were lost once the game connected, which is why every earlier log ended at "linking through Steam" |
| Relay buffers | A 16 MB send buffer and 256 KB/s to 2 MB/s send rates, so a burst of game packets is not dropped |
| Partner inventory one pickup behind | A partner who took a pistol on one map and a shotgun on the next could have only the pistol in the save and on the next map. Each player's inventory is read once a second into a record that a save, a respawn, a rejoin and a level change fall back on; one item that could not be read failed the whole read, so the record stayed at what he had before. It is now read around such an item (left out, and the host's log says so), and a save reads a busy partner right then instead of using that record. A record that cannot be read at all still writes why to the host's log |
| White Witch | Her attack always went to the host. It now goes to the closest player she can see who holds a gun she can turn on him (the gun's own "can suicide" flag); with nobody like that, her own enemy, then the host, as before |
| Resist prompt | The game's "Tap to resist" hint does nothing in multiplayer. The player she grabs now gets "Tap Mouse 1 (attack) to resist!" on screen while his gun is turned on him; it goes away as soon as he resists, dies or the gun is put down |
| Respawn after a boss or scene | A player who died and respawned after a boss cutscene could come back with nothing: a scene weapon handed over on his first live frame made him look "not empty", so the record was never restored. Every weapon of his last record that the respawn took now comes back; what he has now stays, and so do the respawn's health and stamina |
| Saves and level changes | Every map-state capture made a new 24 MB block, and Cry of Fear is a 32-bit game: after a long session the block could not be found and the game closed with no crash log (a tester's log ended at "CHECKPOINT save player=2"). One 8 MB buffer is now taken once at game start and reused; if memory still runs out, that save is refused (the last one is kept) and the game goes on |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.12.3 |

A host who is not on your Steam friends list, or an IP you type in the console, still needs the host's port reachable: a forwarded port 27015, a VPN such as Radmin, or the same local network.

## Tests

test-relay.cpp: the fake Steam network follows Steam's session rule (a message waits until its receiver accepts the sender's session or sends to him). With an accept that never takes, the link still comes up: the host says hi first and the friend answers with his hello. A host that never hears the friend logs the link status every 5 s, six lines at most; a friend whose host does not answer logs it while waiting, not only at the 30 s timeout.

test-checkpoint-runtime.cpp: a respawn that took two weapons after a scene weapon arrived restores them; the White Witch picks the closer partner with a gun she can turn, the host when the partner's gun cannot be turned or the host is closer, and the engine's answer outside her think; the resist prompt shows once while the gun's suicide state is 2 and clears when he resists or dies. A partner holding one item the adapter cannot read picks up a shotgun: his record, a save made while he is busy and the level change all have the shotgun and the pistol (before the fix the record kept the pistol only); a partner whose carried inventory has not come back on this map yet keeps his record in a save. test-mapstate.cpp: every capture in the suite used one buffer, taken once.

Also in this version: menu credit v0.12.3, launcher 0.12.3.
