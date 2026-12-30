# Low resolution on Linux, and the game closing when it is changed (2026-12-30)

On top of the released v1.0.0. A Linux player reported on 2026-12-30 that the game had a very low resolution, and that it closed when he changed it in the settings. His screen, distro and Proton version are unknown. NOT run in the game, NOT run under Proton.

## 1. The start at 640x480 (linux/coop-linux.py)
- The engine takes its size from -w/-h, else from its saved ScreenWidth/ScreenHeight, else 640x480 (decomp sys_getmodes.cpp CVideoMode_Common::Init). The game's own launcher window passes a size only when one is picked in its list; for a game without one, or at 640x480, the list shows "..." (coflaunchapp Form1.cs). coop.sh passed none.
- Now Run reads the size saved in the game's Proton prefix (user.reg). None yet, or under 800 wide (the smallest in the launcher's list): -w/-h with this screen's size (xrandr, else /sys/class/drm). The engine saves it, so this happens once. A size somebody picked is left alone. Screen unknown: a hint to use the launcher window's list, no guess.
- On that one start our size wins over the launcher window's list (the engine takes the first -w).
- Windows starts cof.exe directly without the launcher window, so a player who never picked a size gets 640x480 there too. Not changed.

## 2. The settings page closes the game (native/rc4/adapter.cpp DllMain; every player, not only Linux)
- "Apply" on the video page saves the size, then restarts the engine inside the same process (gameui OptionsSubVideo.cpp, host_cmd.c "_restart", launcher.cpp WinMain's loop). The engine frees the game DLL and its memory and loads everything again.
- The adapter loaded hl.dll and never freed it, so the second run got the old one: 449 of its 466 settings pointed into the freed memory, which Cvar_RegisterVariable reads without a check, and none of its 155 messages was registered again. A crash dump on this PC (2026-12-30 13:03, at a quit) also has hl.dll still loaded after hw.dll, client.dll and the adapter had gone.
- Now hl.dll leaves with the adapter, as the engine does it without the mod.
- Proven: test-restart.cpp runs the built adapter and the real hl.dll through two engine runs. The v1.0.0 adapter (d5479ca5) fails it, this one passes. Not proven: that this was the only reason the Linux player's game closed.

## Checked
22 native suites (new: restart, needs the game's hl.dll), Node 265 pass 0 fail, the Linux tests also in a real Linux shell (WSL).

## Test in the game
1. Windows, co-op mod: Options, Video, another resolution, Apply. The game comes back in the new size, the co-op menu is there, Host starts a chapter. Then change it back.
2. The same with a friend joining afterwards.
3. Linux, no resolution picked yet: `bash coop.sh`, 2 says "Resolution: ...", the game starts in the screen's size. The next start does not say it again.
4. Linux: pick another size in the game's launcher window at the second start: it is used.
