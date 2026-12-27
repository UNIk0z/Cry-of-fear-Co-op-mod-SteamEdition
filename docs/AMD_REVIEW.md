# AMD and memory review (2026-12-27, branch claude/amd-memory, on top of v0.14.3)

Katz 2026-12-27 20:12Z, with a screenshot of `COM_LoadFile: not enough space for models/weapons/mobile/v_mobile.mdl`: "this is from amd user [...] fix any and all amd issues you might find". Which player, build and moment are not known. Fixture and small test programs only, NOT run in game, no AMD card here (RTX 5050).

## The error box: proven from the engine and the game's binary

- `COM_LoadFile` (common.c 2263) shows it when `Mem_Malloc(file size + 1)` fails: the process heap, not the 128 MB hunk.
- The engine loads models through its hunk (GL_MODEL.C Mod_LoadModel), not through COM_LoadFile. Two callers are left for an .mdl: the recolouring of player skins (r_studio.c 2751, only textures named DM_Base or Remap*, v_mobile.mdl has none) and the game's `PRECACHE_MODEL` (util.cpp, hl.dll 10116990).
- PRECACHE_MODEL loads each model file whole at every map start, only to see that it exists, and frees it. v_mobile.mdl (4,063,892 bytes) is the largest .mdl of the game, so it is the first to find no room. It runs where the map runs: the host, a solo game or the menu map.
- So the 2 GB of cof.exe were (nearly) used up or cut into small pieces. WHY is not proven. That AMD's driver takes more of them is a guess; the new log lines will show it.

## Changes

| | Change | Proof |
|---|---|---|
| A | `load_file_hook`/`free_file_hook` (session-runtime.hpp): a model asked for without a length is answered from the engine's own file size, nothing is loaded. This error cannot come from PRECACHE_MODEL any more | test-gamebytes.cpp runs the real function with and without: same results, same precaches |
| B | 4 GB: Install makes `cof_coop.exe` beside cof.exe from the player's own file (one header bit, both files pinned by SHA256); Start-CofGame starts it. cof.exe is never written. Uninstall removes it only if it is exactly ours. Any doubt or refusal: cof.exe as before (find-cof.ps1) | tests/memory-4gb.test.mjs with the real cof.exe |
| C1 | The game forgets its old Cg context at each map start: 398 KB a map lost, 70 KB with the context destroyed (hud_cg_stop) | the game's cg.dll and cgGL.dll in a test program, 60 rounds, the picture checked each time, arbvp1/arbfp1 (AMD's path) and vp40/fp40 |
| C2 | Unused water buffers (32 to 64 MB) | already in v0.14.3 |
| E | Log: `GRAPHICS` (card, driver), `MEMORY the game may use 2/4 GB (why)`, `MEMORY used: ...; largest: ...` at each map, `FATAL the game stops with this message: ...` with map, card and memory before the engine's box | test-session.cpp |

### 4 GB: what was checked

- cof.exe: 90,173 bytes, no signature, no packer or Steam wrapper, checksum field 0 (left 0). No library or program of the game names cof.exe except CoFLaunchApp.exe, which the launcher does not use. Steam's app id comes from steam_appid.txt.
- No signed compare of an allocated address in cof.exe, hw.dll, client.dll, hl.dll, GameUI.dll, FileSystem_Steam, Mss32, irrKlang or vgui; the hits in cg.dll and cgGL.dll are C runtime start-up codes, not addresses. String offsets (pr_strings) are 32-bit differences and wrap.
- Windows gives addresses above 2 GB only when the lower ones are used up (measured: after 1617 MB), so a game that fits in 2 GB runs as before.
- cg.dll and cgGL.dll loaded above 2 GB draw correctly. 18 of our 20 native suites pass with their memory above 2 GB (all but probe and relay, not set up for it). NOT tried: the whole game.
- Risks: the Windows Firewall may ask again for the new name when hosting; an antivirus may refuse the copy (then cof.exe starts); AMD/NVIDIA profiles set for cof.exe do not apply to the copy. With Steam closed the start goes through Steam: 2 GB, as before.
- Linux: no change. Proton is said to give every program 4 GB (PROTON_FORCE_LARGE_ADDRESS_AWARE); not confirmed from Valve's own page.

## Drawing code

Our only own OpenGL is the spray renderer; the rest are byte changes in the game's client.dll.

| Place | Finding |
|---|---|
| CCgWater::Init (game) | PROVEN BUG in the code, not seen on a card: a shader that does not load ends the game (reads address 24h). Now an empty program, a log line and cg_water 0. Note: the game saves cg_water, so it stays off until set to 1 |
| CCgContext::Shutdown (game) | PROVEN BUG, every card: leak, C1 |
| Spray renderer | RISK made safe: it switched off only 2D textures on units 1-3. Shader programs, other texture kinds, generated coordinates or a combine mode left on by the game's no-combiner path could have changed or hidden sprays. All off now, inside glPushAttrib/glPopAttrib |
| Spray renderer | FINE: extension function checked for null and 1, 2, 3, -1; attributes and matrices balanced; texture ids, sizes and memory checked before use; no textures or buffers made |
| Light patches (F light, lantern, second stencil volume) | FINE: one removed trace and one skipped volume, no GL state added. Without NVIDIA's combiners the game itself draws two more passes per specular light: slower on AMD, the game's own way |
| Grayscale, scenes' screen effects | FINE: we send the game's own messages only |
| Extension list copy (game's opengl32.dll) | FINE: 64 KB buffer, about 10 KB used here |
| Water pass | NOT changed: it runs on every map, also without water. The main menu and s4_start have water, so leaving it out elsewhere saves next to nothing |
| Our models | 8 held-phone models: 22 MB of textures; Simon and each outfit in use: about 5 MB each. Outfits nobody uses are not loaded. Nothing to save without losing something visible |

## Still open

The host (RX 9070 XT) whose game stops after the first picture: cause not proven, `cg_water 0` answer still wanted. Our own memory over many map changes has not been measured in game: compare the `MEMORY at the map's start` lines of one long session.
