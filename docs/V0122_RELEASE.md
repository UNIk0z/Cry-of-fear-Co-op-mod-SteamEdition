# Cry of Fear co-op v0.12.2 (2026-12-08): the server browser joins through Steam, old saves work again

v0.12.1 plus the items below. Maps are byte-identical to v0.12.1.

| Item | Change |
|---|---|
| Server browser and Join Game | When you join a Steam friend who hosts co-op with the same version, the server browser and Steam's Join Game now go through Steam, the same way as the Steam Friends page, so the host needs no open port. Any other address is joined by IP as before |
| Steam Friends page crash | The game crashed as soon as the Steam Friends page listed a friend whose Steam name has characters outside plain English letters (accents, other alphabets, emoji, invisible marks): the game's panel font cannot draw them. The page now leaves those characters out, and a name with nothing left reads "Steam friend" |
| Old saves and inventories | A player who joined a host with Steam friends on did not get their inventory back from the host's save. Their game's player info is full (the game's own settings fill it: "Info string length exceeded" in the console), so the two IDs the save goes by never reached the host, and with Steam friends on the engine reports no Steam ID either. Each game now sends both IDs with the report the host already asks every game for, and the host finds the player's record by them |
| Player collision | Unticking Player collision did nothing when the host continued a save: the save's own setting won. The box now decides for saves too; a save keeps only its player count and difficulty |
| Create Server options | The Game tab's option names ran off the box. They are short now ("Steam friends can join", "Player collision", "Level doors wait for all", "Scale monsters", "DownPour" and so on); Install replaces an older copy of the options file once, so the window shows the new names (the choices in it go back to their defaults) |
| Steam link problems | When a Steam link to a friend times out, both games write what Steam knows of it to their co-op log: the relay network's state, the link's state, Steam's reason code and the last send error (numbers only) |
| Launcher updates | The launcher checks GitHub for a newer version every time it opens. If one is out it asks once, and Yes downloads, unpacks and installs it. The Update button does the same in one click. If GitHub can't be reached it says "No connection to the internet"; on the newest version it says nothing |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.12.2 |

A host who is not on your Steam friends list, or an IP you type in the console, still needs the host's port reachable: a forwarded port 27015, a VPN such as Radmin, or the same local network. If the server browser shows a friend's game at an address Steam doesn't report for that friend, the join goes by IP; the Steam Friends page (Join on the co-op main menu) goes through Steam every time.

## Tests

test-gamebytes.cpp: the engine's connect command, its name and the command list it is found in, as the hook reads them; the address parser. test-relay.cpp: a friend's game is found by the address Steam shows for it (not for another address, a stranger or another version), and the link's local port is open from the start; the page text is plain ASCII for UTF-8 names, versions and notes; a host that never answers makes the friend log the link status. test-checkpoint-runtime.cpp: an old save with a third player finds the guest by the Steam ID their game reports with sc_mdl. test-qol2.cpp: sc_mdl words 7 and 8. test-session.cpp: a loaded save takes Player collision from the window.

Also in this version: menu credit v0.12.2, launcher 0.12.2.
