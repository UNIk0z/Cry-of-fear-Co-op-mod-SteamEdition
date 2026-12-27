# Cry of Fear co-op v0.14.4 (2026-12-28): the "not enough space" error, 4 GB for the game

v0.14.3 (its second build) plus the items below. Maps are byte-identical to v0.14.3. These changes have not been tried in the game yet.

| Area | Change |
|---|---|
| "COM_LoadFile: not enough space for ..." | At every map start the game loaded each model file whole, only to see that it exists. The largest one (the phone, v_mobile.mdl, 4 MB) was the first to find no room. The mod now answers from the file's size and loads nothing |
| 4 GB instead of 2 | Cry of Fear is a 32-bit program that may use 2 GB. Install now makes a copy of your own cof.exe named cof_coop.exe that may use 4 GB, and Run Co-op Mod starts that copy. cof.exe itself is never changed. If the copy is missing or blocked, cof.exe starts as before. Uninstall removes the copy. Windows only; needs Steam to be running at the start |
| Memory lost at each map | The game kept about 0.4 MB of graphics data from every map it had left. It is freed now |
| Water effect | A graphics driver that refuses one of the water shaders no longer ends the game: the effect is switched off (`cg_water 0`) and stays off until you set `cg_water 1` |
| Sprays | Graphics settings the game leaves on no longer change or hide sprays |
| Log | New lines: `GRAPHICS` (card and driver), `MEMORY the game may use 2/4 GB`, `MEMORY used` with the largest free block at each map, `FATAL` with the text of an error box |
| Version | Steam friends can only join a host with the same co-op version: everyone needs v0.14.4 |

This is ordinary memory (address space), not the memory of the graphics card. The error is not limited to AMD cards.

Windows may ask once about the firewall for cof_coop.exe when you host: allow it, or nobody can join.
Settings made for cof.exe in the AMD or NVIDIA control panel do not apply to cof_coop.exe; set them again for that file if you use them.

## Not proven

Why some PCs run out of memory and others do not. The new log lines show it: send the newest `rc4-*.log` from `Cry of Fear\cryoffear\storycoop_logs`.
The host's game that stops after the first picture of a map (V0143_RELEASE.md) is still open.

## Tests

test-gamebytes.cpp runs the game's own model check with and without the change: same results. tests/memory-4gb.test.mjs makes the copy from the real cof.exe: one byte differs, cof.exe is untouched, a missing, damaged or foreign copy starts cof.exe. The Cg change ran 60 map starts in a test program with the game's cg.dll. 20 native suites and the Node tests pass. Nothing was run in the game, and no AMD card was available. Findings: AMD_REVIEW.md. Test steps 205-209 in V010_TEST.md.

Also in this version: menu credit v0.14.4, launcher 0.14.4.
