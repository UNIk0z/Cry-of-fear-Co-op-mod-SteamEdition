# Cry of Fear co-op v0.12.3 (2026-12-11): the Steam link starts from both ends

v0.12.2 plus the items below. Maps are byte-identical to v0.12.2.

| Item | Change |
|---|---|
| Joining a Steam friend | A friend could get into the host's Steam lobby and then wait for ever at "linking through Steam": the host's game never answered. The host now reaches out too. Every second it sends each friend in its lobby a short hello of its own, which accepts that friend's Steam session from the host's side, and the friend answers it at once. Before, the link depended on the host accepting the friend's first message, which Steam can leave pending |
| Logs for a link that waits | While a link is not up, both games write what Steam knows of it every 5 s (the relay network's state, the link's state, Steam's reason code, the last send error: numbers only). The friend's game writes these lines itself now: before, they were lost once the game connected, which is why every earlier log ended at "linking through Steam" |
| Relay buffers | A 16 MB send buffer and 256 KB/s to 2 MB/s send rates, so a burst of game packets is not dropped |
| Inventory records | A player whose inventory cannot be read for the once-a-second record writes why to the host's log. That record is what a save, a respawn and a rejoin fall back on |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.12.3 |

A host who is not on your Steam friends list, or an IP you type in the console, still needs the host's port reachable: a forwarded port 27015, a VPN such as Radmin, or the same local network.

## Tests

test-relay.cpp: the fake Steam network follows Steam's session rule (a message waits until its receiver accepts the sender's session or sends to him). With an accept that never takes, the link still comes up: the host says hi first and the friend answers with his hello. A host that never hears the friend logs the link status every 5 s, six lines at most; a friend whose host does not answer logs it while waiting, not only at the 30 s timeout.

Also in this version: menu credit v0.12.3, launcher 0.12.3.
