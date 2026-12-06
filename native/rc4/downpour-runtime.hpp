// Included in adapter.cpp after qol2-runtime.hpp. DownPour (Katz 2026-12-01, docs/DOWNPOUR_DESIGN.md), phase 1:
// the storm, the black fog and the director. Host option sc_downpour (qol2-runtime.hpp), off by default; read
// when a map loads, so a change takes effect at the next map. No map is changed: the storm uses the game's own
// messages and entity, as the native maps do (s4_start2 horalightning: an env_dynlight switched on for 0.1 s,
// ambience/loud_thunder.wav, rain_settings):
//  - rain: the game's own rain, its RainData message (decomp player.cpp 9731, client hud_msg.cpp 710, rain.cpp
//    ProcessRain), for each player (downpour_rain_scan): the drops start in the sky over him, or over the nearest
//    column near him that sees the sky, out to 1000 units, less where a column at that height is a room (no drop
//    falls indoors). The sky: sky contents or a world face textured sky (downpour_sky_face). One height per map (first v0.10.10 build) left most players with none (s4_start: rock over
//    the start area). A map whose own rain falls in co-op keeps it (StormMaps flags, scripts/audit-downpour.mjs);
//    a named rain_modify never starts in co-op, so those maps get this rain. Rain, never snow (Katz, v0.11.0: "on
//    some levels instead of rain its snowing"): on the snow maps this rain falls, also where the map's own snow
//    would fall in co-op, and every RainData the game sends while DownPour is on asks for rain (downpour_rain_short);
//  - black fog: the game's SetFog message (effects.cpp CEnvFog; client tri.cpp draws it black); a map with its own
//    env_fog keeps its fog; the client clears the fog at ResetHUD/InitHUD (hud_msg.cpp 401, 450): sent again;
//  - flashes: one env_dynlight per player slot (effects.cpp CDynamicLight, client gl_renderer.cpp 1070, renderfx 71),
//    made on the map's first frame (state_capture keeps only monsters made in play, so no map state holds them),
//    moved up to 400 units above an outdoor player (or above the column by his window) and shown in a flicker,
//    with a short screen flash (the game's ScreenFade message);
//  - sounds on every campaign map: the game's ambience/thunder1-4.wav and loud_thunder.wav (quieter under a roof,
//    quieter still on maps without sky); rain_urban.wav (looped) outdoors and raingarage.wav (looped) under a
//    roof, except on maps that play their own rain loop.
// No birds or crickets (Katz: "the maps that have birds chirping should not have them so that the player always feels
// intense"): the maps' loops of them (ambient_generic: birdsmorning on asylum1day, forestday, fsewer1, lake and the
// villages; cricketsnight and d_crickets on the bridge, the city, the parks, forest1 and the basement) are not played
// (adapter.cpp emit_ambient_sound and emit_sound ask downpour_quiet_sample).
// Grey (Katz: "a post process that slightly desaturates the colors ... like in total chaos"): the game's own BlackWhite
// message (client gl_postprocess.cpp GetGrayscaleFactor: strength/255) at 100 for each player at every map load
// (the client clears it at VidInit); a scene's BlackWhite keeps its own strength if higher, and its "off" comes back
// to ours (qol2-runtime.hpp qol2_wire_byte); a player with sc_noir keeps full black and white.
// The base light stays as it is: the game's renderer builds its own bump lightmaps (cl_dll gl_lightmap.cpp), so a
// light style change could darken some surfaces and not others. The darkness is the black fog.
// The director: one tension level (0 to 1). Build-up raises it, the peak holds it, the rest lowers it, never under
// its floor: 0.15 at first, 0.1 higher after each peak, up to 0.45. The tension and the floor go on to the next map
// (a map is often shorter than the build-up); a new game, a loaded save and a game over start calm. A player going
// down or under 35 health sends it to rest and caps it for 45 s, once each time: the game gives no health back by
// itself, so a player who stays hurt does not keep the storm calm (Katz 2026-12-06: "sometimes it just stays the
// same"). After a game over the same map is capped lower. The rain grows with the tension: drops 600 to 3000 a
// second, the rain bed louder (ambient_generic's own volume change, SND_CHANGE_VOL on the looped sound). Scenes,
// notes, codes, the phone, the bag and boss fights stop the strikes and the build-up (only the rain goes on).
// Phase 2, the haunting. Fake threats never hurt, and none comes while a real monster is within 1200 units of the
// player or hunting any player (m_hEnemy, coop-runtime.hpp drowned_enemy), nor in the rest, the calm or while eased:
//  - sounds behind one player, heard by everyone near it (EmitAmbientSound at a point): footsteps coming closer, a
//    monster's call far behind, slowed and deepened with a lower echo after it (Katz: "random slow and scarily edited
//    enemy sounds" instead of the laugh), a phone ringing twice. The footsteps, the phone and the slower's calls are
//    loaded on every map already (client.cpp ClientPrecache, weapon_mobile, W_Precache's monster_slower3); six other
//    monster calls of the game are precached at world spawn. Nothing new is installed;
//  - a shape in a flash: at a strike from tension 0.5, the game's slower (models/slower3.mdl, loaded on every map by
//    W_Precache's monster_slower3) stands 450-650 units in front of an outdoor player while the flash is on: an
//    info_target with the model (not solid, no think, idle pose), hidden with EF_NODRAW otherwise;
//  - the Maglite flickers at a close strike: FlashFlags bit 8 (player +0x5D0, camera-runtime.hpp) cleared twice for
//    a moment and set again only while the light is still switched on (+0x1EA8);
//  - a small screen shake (the game's ScreenShake message) for players outdoors at a close strike.
// Phase 3, enemies and the balance. Monsters that keep their own health under sc_scale (qol2-runtime.hpp scale_kept:
// bosses, boss bar targets, the hunted Simon, monster_generic) are left alone here too:
//  - slightly darker: render effect 31 (+0x160, Katz 2026-12-06: "only slightly darker"; 33 before), the game's own darkening of a model's ambient light (client
//    gl_studiomodel.cpp: 31-40 take 0.1-1.0 off; combat.cpp TakeDamage raises it on burning monsters), only on a
//    monster with no render effect of its own. No model files: every player sees it with the game as installed;
//  - health x1.25 (x1.1 alone) when first seen, with sc_scale held to x2.3 together; none while eased, and a monster
//    a map state or a save brings back (scale_restored) is not given it twice;
//  - about 10% faster while hunting a living player (m_hEnemy): framerate +0x13c 1.0 -> 1.1, which CBaseMonster::Move
//    multiplies into the ground speed (monsters.cpp 2237); back to 1.0 when not hunting, eased or in the calm. Same
//    damage per hit;
//  - drops: a kill near a living player (1500 units) drops one box of that player's held gun's ammo one time in
//    four (one in two while eased), the game's ammo box as the Q drop makes it (qol2-runtime.hpp AmmoBoxes); while
//    eased or that player is under 50 health, one kill in three drops a syringe (weapon_syringe, W_Precache) first.
//    At most 12 boxes and 3 syringes a map. Not done: sight (m_flDistLook/m_flFieldOfView offsets unverified),
//    fuller pickups, less colourful skins (needs model copies every player must have).
constexpr int MapSky=1,MapOwnWeather=2,MapSnow=4,MapRainLoops=8,MapBlackSky=16;
struct StormMap {const char* map;int flags;};
// scripts/audit-downpour.mjs: every campaign map with a flag. 1 sky (rain, flashes, the shape), 2 the map's own
// rain or snow falls in co-op (kept), 4 the map's weather is snow, 8 the map plays its own rain loop from the start,
// 16 the map's sky is a black ceiling (its "black" faces count as sky).
// A map not listed has no sky, no weather and no rain loop: thunder and the rain on the roof, quieter.
constexpr StormMap StormMaps[]={
 {"s4_apartment2_e0",1},
 {"s4_apartment2_e1",1},
 {"s4_apartment2_e2",1},
 {"s4_apartment2_e3",1},
 {"s4_apartment4_e0",1},
 {"s4_apartment4_e1",1},
 {"s4_apartment4_e2",1},
 {"s4_apartment4sick_e0",1},
 {"s4_apartment4sick_e1",1},
 {"s4_apartment4sick_e2",1},
 {"s4_apartment5_e0",1},
 {"s4_apartment5_e1",1},
 {"s4_asylum1_e0",11},
 {"s4_asylum1_e1",11},
 {"s4_asylum1_e2",11},
 {"s4_asylum1dark_e0",11},
 {"s4_asylum1dark_e1",11},
 {"s4_asylum1day_e0",1},
 {"s4_asylum1day_e1",1},
 {"s4_avlopp_e0",1},
 {"s4_avlopp_e1",1},
 {"s4_basement_e0",11},
 {"s4_basement_e1",11},
 {"s4_bridge_e0",1},
 {"s4_bridge_e1",1},
 {"s4_broscene_e0",1},
 {"s4_broscene_e1",1},
 {"s4_buscity2_e0",7},
 {"s4_buscity2_e1",7},
 {"s4_buscity2_e2",7},
 {"s4_buscity_e0",7},
 {"s4_buscity_e1",7},
 {"s4_buscity_e2",7},
 {"s4_city2_e0",5},
 {"s4_city2_e1",5},
 {"s4_city_e0",5},
 {"s4_city_e1",5},
 {"s4_city_e2",5},
 {"s4_city_e3",5},
 {"s4_college1_e0",1},
 {"s4_college1_e1",1},
 {"s4_college1dark_e0",1},
 {"s4_college1dark_e1",1},
 {"s4_college1dark_e2",1},
 {"s4_ending1_e0",1},
 {"s4_ending1_e1",1},
 {"s4_ending1b_e0",1},
 {"s4_ending1b_e1",1},
 {"s4_ending1c",7},
 {"s4_ending2_e0",1},
 {"s4_ending2_e1",1},
 {"s4_ending2b_e0",1},
 {"s4_ending2b_e1",1},
 {"s4_ending2c",1},
 {"s4_ending3_e0",1},
 {"s4_ending3_e1",1},
 {"s4_ending3b_e0",1},
 {"s4_ending3b_e1",1},
 {"s4_ending3c",1},
 {"s4_ending4_e0",1},
 {"s4_ending4_e1",1},
 {"s4_ending4b",7},
 {"s4_ending5_e0",1},
 {"s4_ending5_e1",1},
 {"s4_ending5c",1},
 {"s4_forest1_e0",1},
 {"s4_forest1_e1",1},
 {"s4_forest2_e0",1},
 {"s4_forest2_e1",1},
 {"s4_forest3_e0",1},
 {"s4_forest3_e1",1},
 {"s4_forest4_e0",1},
 {"s4_forest4_e1",1},
 {"s4_forest5_e0",17},
 {"s4_forest5_e1",17},
 {"s4_forest6_e0",1},
 {"s4_forest6_e1",1},
 {"s4_forest7_e0",11},
 {"s4_forest7_e1",11},
 {"s4_forest7_e2",11},
 {"s4_forestday_e0",1},
 {"s4_forestday_e1",1},
 {"s4_fsewer1_e0",1},
 {"s4_fsewer1_e1",1},
 {"s4_hamn2_e0",1},
 {"s4_hamn2_e1",1},
 {"s4_hamn3_e0",1},
 {"s4_hamn3_e1",1},
 {"s4_hamn3_e2",1},
 {"s4_hamn3_e3",1},
 {"s4_hamn_e0",1},
 {"s4_hamn_e1",1},
 {"s4_lake_e0",3},
 {"s4_lake_e1",3},
 {"s4_park2_e0",5},
 {"s4_park2_e1",5},
 {"s4_park2_e2",5},
 {"s4_park3_e0",5},
 {"s4_park3_e1",5},
 {"s4_park3_e2",5},
 {"s4_park3_e3",5},
 {"s4_park_e0",5},
 {"s4_park_e1",5},
 {"s4_roofs2_e0",1},
 {"s4_roofs2_e1",1},
 {"s4_roofs_e0",1},
 {"s4_roofs_e1",1},
 {"s4_sewer2_e0",7},
 {"s4_sewer2_e1",7},
 {"s4_sewer3_e0",1},
 {"s4_sewer3_e1",1},
 {"s4_sewer_e0",7},
 {"s4_sewer_e1",7},
 {"s4_stad_e0",5},
 {"s4_stad_e1",5},
 {"s4_stad_e2",5},
 {"s4_start",1},
 {"s4_start2",1},
 {"s4_start_e0",1},
 {"s4_start_e2",1},
 {"s4_subwaysick1_e0",1},
 {"s4_subwaysick1_e1",1},
 {"s4_subwaysick2_e0",1},
 {"s4_subwaysick2_e1",1},
 {"s4_trainride2",10},
 {"s4_trainride_e0",8},
 {"s4_trainride_e1",8},
 {"s4_trainride_e2",8},
 {"s4_village1_e0",1},
 {"s4_village1_e1",1},
 {"s4_village2_e0",1},
 {"s4_village2_e1",1},
 {"s4_village3_e0",1},
 {"s4_village3_e1",1},
 {"s4_village3_e2",1},
 {"s4_village3_e3",1},
 {"s4_village3_e4",1},
 {"s4_village3_e5",1},
};
// All the numbers in one place.
struct DownpourTuning {
 float build=1.f/150.f,peakHold=40.f,rest=1.f/20.f,restLevel=0.15f,restHold=50.f,restStep=0.1f,restTop=0.45f;   // calm to peak in about 2.5 min
 float struggleHealth=35.f,struggleRest=45.f,struggleCap=0.3f,easeOne=0.6f,easeMore=0.35f;
 int dripsLow=600,dripsHigh=3000;float wind=60.f,windRandom=20.f;
 // Where the drops start, for each player (downpour_rain_pick): out to 1000 units, less near a room at that height.
 float rainDistance=1000.f,rainMinDistance=150.f,rainMargin=100.f,rainStep=160.f,rainDown=32.f,rainLowest=96.f,rainRescan=96.f,rainResend=4.f;
 float outsideReach=640.f,outsideStep=128.f;
 float fogStart=150.f,fogFarCalm=2400.f,fogFarPeak=1100.f;
 float gapCalm=50.f,gapPeak=12.f,flashOn=0.1f,flashGap=0.07f,flashAgain=0.12f,closeTension=0.75f,lightAbove=400.f;
 int fadeOutdoors=80,fadeNear=30;float fadeTime=0.35f;int grey=100;   // grey: the BlackWhite strength (0-255)   // the screen flash at each flash: under the sky, by a window
 float bedOutdoors[2]={0.45f,1.f},bedIndoors[2]={0.2f,0.45f},bedNoSky[2]={0.12f,0.3f},bedChange=0.05f,thunderOutdoors=1.f,thunderIndoors=0.55f,thunderNoSky=0.4f;
 // Phase 2: a haunt every 80 s at calm down to every 30 s at the peak, none in a map's first 45 s.
 float hauntFirst=45.f,hauntGapCalm=80.f,hauntGapPeak=30.f,hauntRetry=10.f,threatRange=1200.f;
 int steps=5;float stepGap=0.55f,stepFrom=420.f,stepCloser=55.f,stepClear=220.f,stepVolume=0.55f;   // 420 units behind, then closer
 float voiceDistance=600.f,voiceVolume=0.8f,voiceEcho=0.3f,voiceEchoVolume=0.45f,voiceEchoBack=150.f;int voicePitchLow=60,voicePitchHigh=76,voiceEchoLower=14;float phoneDistance=260.f,phoneGap=3.f,phoneVolume=0.6f;
 float shapeTension=0.5f,shapeGap=60.f,shapeNear=450.f,shapeFar=650.f,shapeDrop=400.f;
 float shakeAmplitude=2.f,shakeFrequency=10.f,shakeDuration=0.8f;
 // Phase 3: monsters looked at five times a second.
 int darkFx=31;float health=1.25f,healthSolo=1.1f,healthCap=2.3f,speed=1.1f,monsterLook=0.2f;
 int dropChance=4,dropChanceEased=2,syringeChance=3,dropsPerMap=12,syringesPerMap=3;float dropReach=1500.f,syringeHealth=50.f;
};
const DownpourTuning downpourTuning{};
const char* const DownpourThunder[4]={"ambience/thunder1.wav","ambience/thunder2.wav","ambience/thunder3.wav","ambience/thunder4.wav"};
const char* const DownpourBeds[3]={"","ambience/rain_urban.wav","ambience/raingarage.wav"};   // 1 outdoors, 2 under a roof
const char* const DownpourSteps[2][4]={{"player/footsteps/concrete1.wav","player/footsteps/concrete2.wav","player/footsteps/concrete3.wav","player/footsteps/concrete4.wav"},
 {"player/footsteps/dirt1.wav","player/footsteps/dirt2.wav","player/footsteps/dirt3.wav","player/footsteps/dirt4.wav"}};   // indoors, outdoors
// The haunt's enemy voices: the game's own monster calls. The first six (the slower's) are loaded on every map by
// W_Precache; the others are precached at world spawn.
const char* const DownpourVoices[12]={"slower3/slower_alert10.wav","slower3/slower_alert20.wav","slower3/slower_alert30.wav","slower3/slower_attack1.wav","slower3/slower_pain1.wav","slower3/slower_pain2.wav",
 "faceless/faceless_alert10.wav","faceless/faceless_alert20.wav","children/child_alert10.wav","sewmo/sewmo_alert10.wav","baby/b_alert1.wav","taller/taller_alert.wav"};
constexpr int DownpourVoicesLoaded=6;
const char* const DownpourPhone="phone/phone_ringing.wav";
const char* const DownpourShape="models/slower3.mdl";
const char* const DownpourHaunts[4]={"","footsteps","an enemy voice","a phone"};
constexpr std::pair<float,bool> DownpourCuts[4]={{0.f,true},{0.12f,false},{0.2f,true},{0.45f,false}};   // the Maglite at a close strike: off, on, off, on
struct DownpourPlayer {
 int serial=-1,drips=-1,fogFar=-1,bed=0;bool outdoors=false,hud=false,cut=false,grey=false,scanned=false,scannedOutdoors=false,outside=false;float nextLook=0,skyBottom=0;
 std::array<float,3> scanAt{},outsideAt{};float outsideSky=0,rainHeight=0,rainReach=0,sentHeight=0,sentReach=-1,nextRain=0,bedVolume=0;bool hurt=false;   // rainReach 0: no drops here
};
struct DownpourFlash {float at=0;bool on=false;};
struct DownpourHaunt {int kind=0,step=0,serial=-1,voice=0,pitch=100;Edict* target=nullptr;float next=-1,dirX=0,dirY=0,distance=0;std::array<float,3> spot{};};   // kind 1 footsteps, 2 an enemy voice, 3 a phone
struct DownpourCut {Edict* e=nullptr;int serial=-1;float at=0;bool off=false;};
struct DownpourMonster {int serial=-1;bool seen=false,kept=false,buffed=false,dead=false,fast=false;};
struct Downpour {
 bool on=false,storm=false,ourRain=false,snow=false,loops=false,ownFog=false,close=false,struggling=false;int flags=0,phase=0,lines=0;   // phase 0 build-up, 1 peak, 2 rest
 float windX=0,windY=0,tension=0.15f,restFloor=0.15f,cap=1.f,phaseEnd=-1,last=-1,nextStrike=-1,thunderAt=-1,easeUntil=0,nextLog=0;
 std::array<Edict*,4> light{};std::array<int,4> lightSerial{};std::vector<DownpourFlash> flashes;
 std::unordered_map<Edict*,DownpourPlayer> players;
 DownpourHaunt haunt;std::vector<DownpourCut> cuts;float nextHaunt=-1,nextShape=0,shapeUntil=-1;Edict* shape=nullptr;int shapeSerial=-1;
 std::unordered_map<Edict*,DownpourMonster> monsters;float nextMonsters=0;int buffed=0,drops=0,syringes=0;
};
Downpour downpour;
bool downpour_on(){return downpour.on;}
bool downpourDark=false;   // this map is a dark copy (set at its world spawn, whatever sc_downpour says)
std::string downpourEaseMap;int downpourGameOvers=0;   // kept across map changes: a game over eases the next try
struct DownpourCarry {bool set=false,fresh=false;float tension=0,restFloor=0;int phase=0;};
DownpourCarry downpourCarry;   // the storm as the last map left it; fresh: a new game or a load, nothing to carry
void downpour_new_game(){downpourCarry={};downpourCarry.fresh=true;}   // adapter.cpp reset()
const StormMap* storm_map(const char* map){if(map)for(const auto& m:StormMaps)if(!std::strcmp(map,m.map))return &m;return nullptr;}
std::int32_t downpour_random(std::int32_t low,std::int32_t high){return engine[90]?eng<std::int32_t(__cdecl*)(std::int32_t,std::int32_t)>(90)(low,high):low;}
void downpour_log(const char* line){if(downpour.lines<60){++downpour.lines;log(line);}}
// DownPour's own enemy models (v0.12.0, Katz 2026-12-06: "on downpour enemy textures are different from the normal non
// downpour mode"; scripts/downpour-models.mjs): models/<name>_dp.mdl, the game's model with husk-grey, bloodier
// textures and slightly warped faces, built by the installer from the player's own files. While DownPour is on, a
// precache of an enemy's model also precaches its copy when this game has it (and its T file, for a model whose
// textures are there), and a monster (bosses too, and the roof boss's flying head) setting that model gets the copy (adapter.cpp
// precache_model_hook, set_model_hook). Bones, sequences, hitboxes and sizes are the game's own.
struct DownpourModel {const char* game;const char* copy;const char* textures;};
constexpr DownpourModel DownpourModels[]={
 {"models/slower.mdl","models/slower_dp.mdl",nullptr},{"models/slower2.mdl","models/slower2_dp.mdl",nullptr},{"models/slower3.mdl","models/slower3_dp.mdl",nullptr},
 {"models/faceless.mdl","models/faceless_dp.mdl",nullptr},{"models/twisterv.mdl","models/twisterv_dp.mdl",nullptr},{"models/faster.mdl","models/faster_dp.mdl",nullptr},
 {"models/flygare.mdl","models/flygare_dp.mdl",nullptr},{"models/baby.mdl","models/baby_dp.mdl",nullptr},{"models/children.mdl","models/children_dp.mdl",nullptr},
 {"models/crazywoman.mdl","models/crazywoman_dp.mdl",nullptr},{"models/krypande.mdl","models/krypande_dp.mdl",nullptr},{"models/sewmo.mdl","models/sewmo_dp.mdl",nullptr},
 {"models/runningcrazy.mdl","models/runningcrazy_dp.mdl",nullptr},{"models/sawcrazy.mdl","models/sawcrazy_dp.mdl",nullptr},{"models/sawrunner.mdl","models/sawrunner_dp.mdl",nullptr},
 {"models/tenslower2.mdl","models/tenslower2_dp.mdl",nullptr},{"models/spitter.mdl","models/spitter_dp.mdl",nullptr},{"models/stranger.mdl","models/stranger_dp.mdl",nullptr},
 {"models/suicider.mdl","models/suicider_dp.mdl",nullptr},{"models/taller.mdl","models/taller_dp.mdl",nullptr},{"models/watro.mdl","models/watro_dp.mdl",nullptr},
 {"models/props/blandat/zombie.mdl","models/props/blandat/zombie_dp.mdl","models/props/blandat/zombie_dpT.mdl"},
 {"models/props/blandat/zombie2.mdl","models/props/blandat/zombie2_dp.mdl","models/props/blandat/zombie2_dpT.mdl"},
 {"models/props/blandat/zombie3.mdl","models/props/blandat/zombie3_dp.mdl","models/props/blandat/zombie3_dpT.mdl"},
 {"models/props/blandat/zombie4.mdl","models/props/blandat/zombie4_dp.mdl","models/props/blandat/zombie4_dpT.mdl"},
 // the other enemies the story maps set by their model key, the crawling monster_ruben, and the bosses (Katz 2026-12-06:
 // "across all enemies and bosses"): Book Simon, the chainsaw guy, the Doctor, the sewer boss, the roof boss and its head
 {"models/citalopram.mdl","models/citalopram_dp.mdl",nullptr},{"models/faceless2.mdl","models/faceless2_dp.mdl",nullptr},{"models/faceless3.mdl","models/faceless3_dp.mdl",nullptr},
 {"models/krypandenej.mdl","models/krypandenej_dp.mdl",nullptr},{"models/psycho.mdl","models/psycho_dp.mdl",nullptr},{"models/slowerno.mdl","models/slowerno_dp.mdl",nullptr},
 {"models/tenslower.mdl","models/tenslower_dp.mdl",nullptr},{"models/twister.mdl","models/twister_dp.mdl",nullptr},{"models/upper.mdl","models/upper_dp.mdl",nullptr},
 {"models/props/blandat/headcrab.mdl","models/props/blandat/headcrab_dp.mdl",nullptr},{"models/booksimon.mdl","models/booksimon_dp.mdl",nullptr},{"models/chainsawguy.mdl","models/chainsawguy_dp.mdl",nullptr},
 {"models/doctor_boss.mdl","models/doctor_boss_dp.mdl",nullptr},{"models/sewer_boss.mdl","models/sewer_boss_dp.mdl",nullptr},{"models/carcassboss.mdl","models/carcassboss_dp.mdl",nullptr},
 {"models/hookedhead.mdl","models/hookedhead_dp.mdl",nullptr}};
constexpr std::size_t DownpourModelCount=sizeof(DownpourModels)/sizeof(DownpourModels[0]);
std::array<bool,DownpourModelCount> downpourModelReady{};int downpourModelsLogged=0;   // this map: the copy precached
int downpour_model_slot(const char* s){if(s)for(std::size_t i=0;i<DownpourModelCount;++i)if(!_stricmp(s,DownpourModels[i].game))return static_cast<int>(i);return -1;}
void downpour_precached(const char* s){
 if(!downpour.on||!engine[0])return;const int i=downpour_model_slot(s);if(i<0||downpourModelReady[i])return;
 const auto& m=DownpourModels[i];const auto dir=game_dir_path();std::error_code error;if(dir.empty())return;
 for(const char* f:{m.copy,m.textures})if(f&&!std::filesystem::is_regular_file(dir/std::filesystem::path(f),error))return;   // not installed here: the game's own
 eng<int(__cdecl*)(const char*)>(0)(m.copy);downpourModelReady[i]=true;
 if(downpourModelsLogged++==0)downpour_log("[STORYCOOP_RC4] DOWNPOUR enemies: their own models (husk, blood, warped faces)\n");
}
const char* downpour_model_for(Edict* e,const char* s){
 if(!downpour.on||!live(e))return s;const int i=downpour_model_slot(s);if(i<0||!downpourModelReady[i])return s;
 const char* cls=classname(e);if(std::strncmp(cls,"monster_",8)&&std::strcmp(cls,"roofboss_head"))return s;
 return DownpourModels[i].copy;
}
// World spawn (the precache window): on or off for this map. The storm's sounds on every campaign map (thunder and the
// rain on the roof are heard underground too, quieter); rain, flashes and the shape only on maps with sky.
void downpour_world_spawned(){
 downpour=Downpour{};downpourModelReady.fill(false);downpourModelsLogged=0;const char* map=map_name();downpourDark=globals&&map&&std::strcmp(map,string_at(load<int>(globals,0x0c)))!=0;
 if(!scoped()||!campaign_map()||!map||!std::strcmp(map,"cof_campaign_story4")||cvar_value("sc_downpour")==0)return;
 auto& d=downpour;d.on=true;const auto m=storm_map(map);d.flags=m?m->flags:0;
 d.storm=(d.flags&MapSky)!=0;d.ourRain=d.storm&&(!(d.flags&MapOwnWeather)||(d.flags&MapSnow));d.snow=(d.flags&MapSnow)!=0;d.loops=(d.flags&MapRainLoops)!=0;
 if(engine[1]){for(const char* s:DownpourThunder)eng<int(__cdecl*)(const char*)>(1)(s);for(const char* s:{"ambience/loud_thunder.wav",DownpourBeds[1],DownpourBeds[2]})eng<int(__cdecl*)(const char*)>(1)(s);
  for(int i=DownpourVoicesLoaded;i<12;++i)eng<int(__cdecl*)(const char*)>(1)(DownpourVoices[i]);}
 if(d.storm&&engine[0]){eng<int(__cdecl*)(const char*)>(0)("sprites/null.spr");eng<int(__cdecl*)(const char*)>(0)(DownpourShape);}   // env_dynlight Spawn precaches null.spr again at the first frame; W_Precache has the slower already
 const float w=static_cast<float>(downpour_random(0,359))*0.0174533f;d.windX=std::cos(w)*downpourTuning.wind;d.windY=std::sin(w)*downpourTuning.wind;
 if(downpourEaseMap==map)d.cap=downpourGameOvers>1?downpourTuning.easeMore:downpourTuning.easeOne;
 if(downpourCarry.set){d.tension=(std::min)(downpourCarry.tension,d.cap);d.restFloor=downpourCarry.restFloor;d.phase=downpourCarry.phase;}   // the peak's hold starts again at the first frame
}
// The Maglite flicker: off clears FlashFlags bit 8 while the light is on; on sets it again only if the player has
// not switched the light off meanwhile (TurnOff/ToggleSwitch clear +0x1EA8). UpdateClientData sends the change.
void downpour_cut(Edict* e,bool off){
 auto it=downpour.players.find(e);if(it==downpour.players.end()||!live(e)||it->second.serial!=serial(e)||!engine[64])return;
 void* p=eng<void*(__cdecl*)(Edict*)>(64)(e);if(!p)return;auto& s=it->second;const unsigned f=load<unsigned>(p,0x5d0);
 if(off){if(load<int>(p,0x1ea8)&&(f&8u)){store(p,0x5d0,f&~8u);s.cut=true;}}
 else if(s.cut){s.cut=false;if(load<int>(p,0x1ea8))store(p,0x5d0,f|8u);}
}
// The game's own fades (scene and story blackouts, deaths): the client keeps one fade, so our screen flash would cut
// one short. adapter.cpp message_begin/write_short show each ScreenFade the game sends: no flash for that player until
// it is over, nor after one that stays (FFADE_STAYOUT, 4) until a fade that does not.
struct DownpourGameFade {bool active=false;int dest=0,shorts=0,duration=0,hold=0;Edict* to=nullptr;};
DownpourGameFade downpourGameFade;std::unordered_map<Edict*,float> downpourFadeUntil;
// The game's own RainData (at a spawn, a rain_modify, a fade; decomp player.cpp 9731): its second short is the mode
// (rain_settings m_iMode, 1 snow). While DownPour is on it asks for rain.
int downpourGameRainShorts=-1;
int downpour_rain_short(int value){if(downpourGameRainShorts<0)return value;return downpourGameRainShorts++==1?0:value;}
void downpour_fade_begin(int dest,int type,Edict* e){downpourGameRainShorts=downpour.on&&rainDataMessage>0&&type==rainDataMessage?0:-1;downpourGameFade={};downpourGameFade.active=screenFadeMessage>0&&type==screenFadeMessage;downpourGameFade.dest=dest;downpourGameFade.to=e;}
void downpour_fade_short(int value){
 auto& f=downpourGameFade;if(!f.active)return;if(f.shorts==0)f.duration=value&0xffff;else if(f.shorts==1)f.hold=value&0xffff;if(++f.shorts<3)return;f.active=false;
 const float now=globals?load<float>(globals,0):0.f,until=(value&4)?1e30f:now+static_cast<float>(f.duration+f.hold)/4096.f+0.5f;
 if((f.dest==1||f.dest==8)&&f.to)downpourFadeUntil[f.to]=until;else for(auto p:connected_players())downpourFadeUntil[p]=until;   // MSG_ONE; anything else reaches everyone
}
bool downpour_fade_busy(Edict* e,float now){auto it=downpourFadeUntil.find(e);return it!=downpourFadeUntil.end()&&now<it->second;}
// ServerDeactivate, after checkpoint_game_over_check: a game over on a map eases that map's next try.
void downpour_map_changed(){
 for(auto& [e,s]:downpour.players)if(s.cut)downpour_cut(e,false);   // no Maglite left dark by a flicker cut short
 if(gameOverMap.empty()){downpourEaseMap.clear();downpourGameOvers=0;}
 else if(downpourEaseMap==gameOverMap)++downpourGameOvers;else{downpourEaseMap=gameOverMap;downpourGameOvers=1;}
 if(!gameOverMap.empty()||downpourCarry.fresh)downpourCarry={};else if(downpour.on)downpourCarry={true,false,downpour.tension,downpour.restFloor,downpour.phase};   // off on this map: the last one's stays
 downpour=Downpour{};downpourFadeUntil.clear();downpourGameFade={};
}
// The dark DownPour copies of the day endings (Katz: "on the ending maps ... no day maps but rather turn them into
// rainy thundery and dark maps ... make sure that before the player is changing the level to that particular map then
// the map is the downpour version"). The package builds <map>_dp from the player's own map at install time: the
// lightmaps dimmed and tinted blue (the bump light directions, style 63, kept), the 3D sky marker taken out (the
// sky is the maps' own "black") and the sun for models dimmed (scripts/dark-endings.mjs). A level change or a
// save load to one of them goes to its copy while sc_downpour is on and the copy is installed (adapter.cpp
// change_level and server_command_hook, session-runtime.hpp host_start_command). The copy answers to its own map's
// name (map_name), so every table, save, checkpoint and map state keyed by the name treats it as that map.
constexpr const char* DownpourDarkMaps[10]={"s4_ending1_e0","s4_ending1_e1","s4_ending2_e0","s4_ending2_e1","s4_ending3_e0","s4_ending3_e1","s4_ending4_e0","s4_ending4_e1","s4_ending5_e0","s4_ending5_e1"};
const char* downpour_base_name(const char* map){
 if(!map)return map;const std::size_t n=std::strlen(map);if(n<4||n>60||std::strcmp(map+n-3,"_dp"))return map;
 static char base[64];std::memcpy(base,map,n-3);base[n-3]=0;
 for(const char* m:DownpourDarkMaps)if(!std::strcmp(base,m))return base;
 return map;
}
bool downpour_drop_spawn(Edict* e){return downpourDark&&live(e)&&!std::strcmp(classname(e),"envpos_sky");}   // no 3D sky: the map's own black sky
std::string downpour_route(const char* map){
 const std::string name=map?map:"";if(name.empty()||cvar_value("sc_downpour")==0)return name;
 for(const char* m:DownpourDarkMaps)if(name==m){const auto dir=game_dir_path();std::error_code error;
  if(!dir.empty()&&std::filesystem::is_regular_file(dir/L"maps"/std::filesystem::path(name+"_dp.bsp"),error)){log(("[STORYCOOP_RC4] DOWNPOUR "+name+": its dark copy "+name+"_dp\n").c_str());return name+"_dp";}}
 return name;
}
const char* const DownpourQuiet[3]={"ambience/birdsmorning.wav","ambience/cricketsnight.wav","ambience/d_crickets.wav"};
bool downpour_quiet_sample(const char* sample){
 if(!downpour.on||!sample)return false;if(*sample=='*'||*sample=='!')++sample;
 for(const char* q:DownpourQuiet){std::size_t i=0;while(q[i]&&sample[i]&&std::tolower(static_cast<unsigned char>(sample[i]))==q[i])++i;if(!q[i]&&!sample[i])return true;}
 return false;
}
int downpour_grey(Edict* e){return downpour.on&&!noir_for(e)?downpourTuning.grey:0;}   // qol2_wire_byte: the floor for the game's own BlackWhite
void downpour_disconnect(Edict* e){downpour.players.erase(e);downpourFadeUntil.erase(e);}
void downpour_hud_reset(Edict* e){auto it=downpour.players.find(e);if(it!=downpour.players.end()&&it->second.serial==serial(e))it->second.hud=true;}
// The flash lights: the game's env_dynlight as its own lightning (s4_start2 horalightning: renderamt 10000, on for
// 0.1 s), brighter.
void downpour_lights(){
 for(std::size_t i=0;i<downpour.light.size();++i){
  auto c=eng<Edict*(__cdecl*)(int)>(23)(eng<int(__cdecl*)(const char*)>(67)("env_dynlight"));if(!live(c))return;
  for(const auto& [k,value]:{std::pair<const char*,const char*>{"renderamt","10000"},{"rendercolor","170 185 235"},{"spawnflags","1"}}){KeyValue data{const_cast<char*>("env_dynlight"),const_cast<char*>(k),const_cast<char*>(value),0};native<void(__cdecl*)(Edict*,KeyValue*)>(6)(c,&data);}
  if(native<int(__cdecl*)(Edict*)>(1)(c)!=0){if(live(c)){assist_unlink(c);eng<void(__cdecl*)(Edict*)>(22)(c);}return;}
  downpour.light[i]=c;downpour.lightSerial[i]=serial(c);
 }
}
// The shape: an info_target (effects.cpp CInfoTarget: not solid, no think) with the slower's model in its idle pose.
void downpour_shape_make(){
 auto c=eng<Edict*(__cdecl*)(int)>(23)(eng<int(__cdecl*)(const char*)>(67)("info_target"));if(!live(c))return;
 if(native<int(__cdecl*)(Edict*)>(1)(c)!=0||!vars(c)){if(live(c)){assist_unlink(c);eng<void(__cdecl*)(Edict*)>(22)(c);}return;}
 eng<void(__cdecl*)(Edict*,const char*)>(2)(c,DownpourShape);auto v=vars(c);
 store(v,0x12c,0);store(v,0x134,0.f);store(v,0x13c,0.f);store(v,0x118,load<unsigned>(v,0x118)|0x80u);   // sequence 0 (idle), frame 0, still; hidden
 downpour.shape=c;downpour.shapeSerial=serial(c);
}
void downpour_first_frame(float now){
 auto& d=downpour;d.last=now;d.nextHaunt=now+downpourTuning.hauntFirst;if(d.phase==1)d.phaseEnd=now+downpourTuning.peakHold;d.ownFog=find_next(nullptr,"classname","env_fog")!=nullptr;
 if(downpourDark&&engine[60])for(const auto& [cvar,value]:{std::pair<const char*,const char*>{"sv_skycolor_r","60"},{"sv_skycolor_g","66"},{"sv_skycolor_b","84"}})eng<void(__cdecl*)(const char*,const char*)>(60)(cvar,value);   // the sun on models: a dim storm light (the map's light_environment set 230 146 89)
 if(d.storm&&engine[23]&&engine[67]&&original[1]&&original[6]){downpour_lights();if(engine[2])downpour_shape_make();}
 int lights=0;for(auto l:d.light)if(l)++lights;
 const char* weather=!d.storm&&!(d.flags&MapOwnWeather)?"off (no sky or underground)":!d.ourRain?"the map's own":d.snow?"on where each player is (the map's snow turned to rain)":"on where each player is";
 char line[240]{};std::snprintf(line,sizeof(line),"[STORYCOOP_RC4] DOWNPOUR on %s%s: storm %s (%d lights), rain %s, black fog %s%s\n",map_name(),downpourDark?" (the dark copy)":"",d.storm?"on":"sounds only (no sky or underground)",lights,
  weather,d.ownFog?"the map's own":"on",d.cap<1.f?", eased after a game over":"");downpour_log(line);
}
using DownpourLine=void(__cdecl*)(const float*,const float*,int,Edict*,Trace*);
int downpour_contents(const std::array<float,3>& p){return eng<int(__cdecl*)(const float*)>(45)(p.data());}
std::array<float,3> downpour_origin(const void* v){return {load<float>(v,8),load<float>(v,12),load<float>(v,16)};}
std::array<float,3> downpour_eye(const void* v){return {load<float>(v,8)+load<float>(v,0x178),load<float>(v,12)+load<float>(v,0x17c),load<float>(v,16)+load<float>(v,0x180)};}
// The world face a trace up stopped at is drawn as sky: textured "sky" with solid behind it, not sky contents
// (Katz, fifth v0.10.10 build: "there are still some areas that dont have rain, check for ceillings": s4_start's
// start area, all of s4_ending1b/2b/3b; scratch ceil.mjs/sim3.mjs), or "black" on a map whose night sky is a
// black ceiling (MapBlackSky: s4_forest5). The engine's TraceTexture (engine 36) names the first face on the line.
bool downpour_sky_face(const std::array<float,3>& from,const Trace& t){
 if(!engine[36]||(t.hit&&engine[71]&&eng<int(__cdecl*)(Edict*)>(71)(t.hit)!=0))return false;   // the world's faces only
 const float to[3]={from[0],from[1],t.end[2]+8.f};const char* name=eng<const char*(__cdecl*)(Edict*,const float*,const float*)>(36)(nullptr,from.data(),to);
 const auto is=[name](const char* want){if(!name)return false;std::size_t i=0;for(;want[i];++i)if(std::tolower(static_cast<unsigned char>(name[i]))!=want[i])return false;return name[i]==0;};
 return is("sky")||((downpour.flags&MapBlackSky)&&is("black"));
}
// Straight up from a point ends in the sky brush (hull-0 traces pass sky leaves in some engines and stop at them in
// others: either side of the end point is sky) or at a face drawn as sky; bottom: where the sky starts over that point.
// pastEntities: a brush entity on the way (a grate, a fence, a tree; up to four) does not make a roof, the trace goes
// on above it (Katz, sixth build, a screenshot of s4_start's spawn trench: no rain; func_wall *136, a see-through
// grate 155 x 500 units, rendermode 4, 140 units over the spawn, sky above it). For where a player stands and for the
// column by his window; the room test of the drop height (downpour_rain_pick) still counts them as roofs, and the
// game's client stops each drop on them (rain.cpp EV_PlayerTrace).
bool downpour_sky_above(const std::array<float,3>& from,Edict* skip,float* bottom,bool pastEntities=false){
 std::array<float,3> at=from;Trace t{};
 for(int hop=0;;++hop){
  const std::array<float,3> up{at[0],at[1],at[2]+8192.f};t=Trace{};eng<DownpourLine>(31)(at.data(),up.data(),1,skip,&t);if(t.fraction>=1.f)return false;
  if(!pastEntities||hop>=4||!t.hit||!engine[71]||eng<int(__cdecl*)(Edict*)>(71)(t.hit)==0)break;
  at={at[0],at[1],t.end[2]};skip=t.hit;
 }
 float hi=0;bool sky=false;for(float dz:{2.f,-2.f})if(!sky&&downpour_contents({t.end[0],t.end[1],t.end[2]+dz})==-6){hi=t.end[2]+dz;sky=true;}
 if(!sky){if(!downpour_sky_face(at,t))return false;if(bottom)*bottom=t.end[2];return true;}   // the drops start in the open air under the face
 if(!bottom)return true;   // only whether the sky is there
 float lo=at[2];for(int i=0;i<16&&hi-lo>1.f;++i){const float mid=(lo+hi)*0.5f;if(downpour_contents({at[0],at[1],mid})==-6)hi=mid;else lo=mid;}
 *bottom=hi;return true;
}
bool downpour_outdoors(Edict* e,float& bottom){
 auto v=vars(e);if(!v||!engine[31]||!engine[45])return false;
 return downpour_sky_above(downpour_eye(v),e,&bottom,true);
}
// The game's client starts each drop at one height, anywhere in a square of +-distance around the local player, and
// lets it fall to the first solid (cl_dll rain.cpp; the trace runs from that height, so the start it then lowers by
// up to a frame's fall ends where that trace did). A start in solid is skipped, one in the sky falls through it
// (pmovetst.c PM_RecursiveHullCheck stops only at solid), one in open air under the sky falls outdoors; only a start
// in open air under a roof (a room) would rain indoors.
// The heights tried, in the column that sees the sky (the player's, or the one by his window): in its sky every 24
// units (most maps' sky is only about 8 units thick under the map's solid shell: the first build's "16 into the sky"
// was solid there, so no drop fell), then the open air under it every 32 units down to 96 over his eye. Each column
// of a grid around him (160 units apart, out to 960) is walked down once over those heights; at each step into open
// air a trace up tells the sky from a roof. At each height the square reaches to the nearest room column less 100
// units; under 150: none. The widest wins, the highest among equals. Offline on the served maps (scratch
// sim2.mjs/val.mjs): rain at 97-100% of outdoor spots on s4_start, s4_start2, s4_asylum1day, s4_village1, s4_bridge,
// s4_city, s4_hamn, s4_forest1 and s4_ending2 (the one-height build: 0-100%), no drop starting in a room.
float downpour_rain_pick(const std::array<float,3>& at,const std::vector<float>& heights,Edict* skip,float& height){
 const auto& t=downpourTuning;if(heights.empty())return 0.f;
 std::vector<float> order(heights);std::sort(order.begin(),order.end(),[](float a,float b){return a>b;});
 std::vector<float> room(order.size(),1e9f);const int n=static_cast<int>(t.rainDistance/t.rainStep);
 for(int i=-n;i<=n;++i)for(int j=-n;j<=n;++j){
  const float dx=static_cast<float>(i)*t.rainStep,dy=static_cast<float>(j)*t.rainStep,square=(std::max)(std::fabs(dx),std::fabs(dy));
  int previous=1;bool roofed=false;
  for(std::size_t k=0;k<order.size();++k){
   const std::array<float,3> p{at[0]+dx,at[1]+dy,order[k]};const int v=downpour_contents(p);
   if(v==-1&&previous!=-1)roofed=!downpour_sky_above(p,skip,nullptr);
   if(v==-1&&roofed&&square<room[k])room[k]=square;
   previous=v;
  }
 }
 float best=0.f;
 for(std::size_t k=0;k<order.size();++k){float reach=(std::min)(t.rainDistance,room[k]-t.rainMargin);if(reach<t.rainMinDistance)reach=0.f;if(reach>best){best=reach;height=order[k];}}
 return best;
}
std::vector<float> downpour_rain_heights(const std::array<float,3>& column,float bottom,float eyeZ){
 const auto& t=downpourTuning;std::vector<float> heights;
 for(float h=bottom+4.f;heights.size()<8&&h<4090.f&&downpour_contents({column[0],column[1],h})==-6;h+=24.f)heights.push_back(h);
 for(float h=bottom-8.f;h>=eyeZ+t.rainLowest&&h>-4090.f;h-=t.rainDown)heights.push_back(h);
 return heights;
}
// Where this player's drops start. Outdoors: over him. Indoors: over the nearest column within 640 units that sees the
// sky (a window, a door, a yard), so the rain is seen outside it; none near: the last height if it still keeps the
// drops out of rooms here.
void downpour_rain_scan(Edict* e,DownpourPlayer& s){
 const auto& t=downpourTuning;auto v=vars(e);if(!v)return;const auto eye=downpour_eye(v);
 bool found=s.outdoors;float bottom=s.skyBottom;std::array<float,3> column=eye;s.outside=false;
 if(!found){
  float best=t.outsideReach*t.outsideReach+1.f;const int n=static_cast<int>(t.outsideReach/t.outsideStep);
  for(int i=-n;i<=n;++i)for(int j=-n;j<=n;++j){
   const float dx=static_cast<float>(i)*t.outsideStep,dy=static_cast<float>(j)*t.outsideStep,d2=dx*dx+dy*dy;if(d2>=best)continue;
   const std::array<float,3> p{eye[0]+dx,eye[1]+dy,eye[2]};float b=0;
   if(downpour_contents(p)==-1&&downpour_sky_above(p,e,&b,true)){best=d2;bottom=b;column=p;found=true;}
  }
  if(found){s.outside=true;s.outsideAt=column;s.outsideSky=bottom;}
 }
 float height=0,reach=0;
 if(found&&downpour.ourRain)reach=downpour_rain_pick(eye,downpour_rain_heights(column,bottom,eye[2]),e,height);
 else if(!found&&s.rainReach>0)reach=downpour_rain_pick(eye,{s.rainHeight},e,height);
 if(reach>0)s.rainHeight=height;   // no drops here: the last height stays (the client places one more drop at it)
 s.rainReach=reach;s.scanAt=eye;s.scanned=true;s.scannedOutdoors=s.outdoors;
}
float downpour_mix(float calm,float peak){return calm+(peak-calm)*downpour.tension;}
void downpour_send_rain(Edict* e,int drips,float reach,float height){
 if(rainDataMessage<=0||!engine[46])return;const auto& t=downpourTuning;
 eng<void(__cdecl*)(int,int,const float*,Edict*)>(46)(1,rainDataMessage,nullptr,e);eng<void(__cdecl*)(int)>(50)(drips);
 for(float c:{reach,downpour.windX,downpour.windY,t.windRandom,t.windRandom})eng<void(__cdecl*)(float)>(53)(c);
 eng<void(__cdecl*)(int)>(50)(0);eng<void(__cdecl*)(float)>(53)(height);eng<void(__cdecl*)()>(47)();
}
void downpour_send_fog(Edict* e,int distance){
 if(setFogMessage<=0||!engine[46])return;
 eng<void(__cdecl*)(int,int,const float*,Edict*)>(46)(1,setFogMessage,nullptr,e);for(int c:{0,0,0})eng<void(__cdecl*)(int)>(48)(c);
 for(int s:{0,static_cast<int>(downpourTuning.fogStart),distance})eng<void(__cdecl*)(int)>(50)(s);eng<void(__cdecl*)()>(47)();
}
float downpour_bed_volume(int bed){const auto& t=downpourTuning;const float* v=bed==1?t.bedOutdoors:downpour.storm?t.bedIndoors:t.bedNoSky;return v[0]+(v[1]-v[0])*downpour.tension;}
void downpour_bed(Edict* e,int bed,float volume,int flags){   // flags 0 start, 1 SND_CHANGE_VOL, 32 SND_STOP
 if(!engine[29]||bed<1||bed>2)return;
 eng<void(__cdecl*)(Edict*,int,const char*,float,float,int,int)>(29)(e,6,DownpourBeds[bed],flags==32?0.f:volume,2.f,flags,100);   // CHAN_STATIC, ATTN_IDLE
}
void downpour_player(Edict* e,float now){
 auto& d=downpour;const auto& t=downpourTuning;if(!client_ready(e))return;auto& s=d.players[e];if(s.serial!=serial(e)){s=DownpourPlayer{};s.serial=serial(e);}
 if(s.hud){s.hud=false;s.drips=-1;s.fogFar=-1;if(s.bed){downpour_bed(e,s.bed,0.f,32);s.bed=0;}}
 if(d.storm&&now>=s.nextLook){s.nextLook=now+0.5f;s.outdoors=downpour_outdoors(e,s.skyBottom);
  if(engine[31]&&engine[45]){const auto eye=downpour_eye(vars(e));   // also on maps with their own weather: the column by a window for the flash
   const float dx=eye[0]-s.scanAt[0],dy=eye[1]-s.scanAt[1];
   if(!s.scanned||s.outdoors!=s.scannedOutdoors||dx*dx+dy*dy>t.rainRescan*t.rainRescan||std::fabs(eye[2]-s.scanAt[2])>96.f)downpour_rain_scan(e,s);}}
 if(d.ourRain){   // the game's own rain message; sent again every 4 s, as the game sends its own at a spawn
  const float share=s.rainReach/t.rainDistance,base=downpour_mix(static_cast<float>(t.dripsLow),static_cast<float>(t.dripsHigh))*share*share;
  const int drips=s.rainReach>0?(std::max)(100,static_cast<int>(base/100.f+0.5f)*100):0;
  if(drips!=s.drips||s.rainReach!=s.sentReach||s.rainHeight!=s.sentHeight||now>=s.nextRain){s.drips=drips;s.sentReach=s.rainReach;s.sentHeight=s.rainHeight;s.nextRain=now+t.rainResend;downpour_send_rain(e,drips,s.rainReach,s.rainHeight);}
 }
 if(!d.loops){const int bed=d.storm&&s.outdoors?1:2;const float volume=downpour_bed_volume(bed);   // the rain heard on every map, unless the map plays its own
  if(bed!=s.bed){if(s.bed)downpour_bed(e,s.bed,0.f,32);downpour_bed(e,bed,volume,0);s.bed=bed;s.bedVolume=volume;}
  else if(std::fabs(volume-s.bedVolume)>=t.bedChange){downpour_bed(e,bed,volume,1);s.bedVolume=volume;}}
 if(!d.ownFog){const int distance=static_cast<int>(downpour_mix(t.fogFarCalm,t.fogFarPeak)/50.f+0.5f)*50;if(distance!=s.fogFar){s.fogFar=distance;downpour_send_fog(e,distance);}}
 if(!s.grey&&blackWhiteMessage>0&&engine[46]&&downpour_grey(e)>0){s.grey=true;eng<void(__cdecl*)(int,int,const float*,Edict*)>(46)(1,blackWhiteMessage,nullptr,e);eng<void(__cdecl*)(int)>(48)(t.grey);eng<void(__cdecl*)()>(47)();}   // once a map: the client clears it at VidInit
}
void downpour_director(float now,float dt,bool struggle,bool calm){
 auto& d=downpour;const auto& t=downpourTuning;
 if(struggle){d.easeUntil=now+t.struggleRest;if(d.phase!=2){d.phase=2;d.phaseEnd=-1;}downpour_log("[STORYCOOP_RC4] DOWNPOUR eases off: a player is down or hurt\n");}   // struggle: a player newly down or hurt, this frame
 d.struggling=now<d.easeUntil;
 const float cap=d.struggling?(std::min)(d.cap,t.struggleCap):d.cap,floor=(std::min)(d.restFloor,cap);
 if(d.phase==0){if(!calm)d.tension+=t.build*dt;if(d.tension>=cap){d.tension=cap;d.phase=1;d.phaseEnd=now+t.peakHold;}}
 else if(d.phase==1){d.tension=(std::min)(d.tension,cap);if(now>=d.phaseEnd){d.phase=2;d.phaseEnd=-1;d.restFloor=(std::min)(t.restTop,d.restFloor+t.restStep);}}
 else if(d.tension>floor)d.tension=(std::max)(floor,d.tension-t.rest*dt);
 else{if(d.phaseEnd<0)d.phaseEnd=now+t.restHold;if(now>=d.phaseEnd&&now>=d.easeUntil){d.phase=0;d.phaseEnd=-1;}}
}
// The flash: each player slot's light up to 400 units above its player while he is outdoors, or above the column
// near him that sees the sky (by a window it lights the room from outside); hidden otherwise (EF_NODRAW). As each
// flash comes on, a short blue-white screen flash too: strong under the sky, faint by a window.
void downpour_screen_flash(Edict* e,int alpha){
 if(screenFadeMessage<=0||!engine[46]||alpha<=0||downpour_fade_busy(e,globals?load<float>(globals,0):0.f))return;const auto& t=downpourTuning;
 eng<void(__cdecl*)(int,int,const float*,Edict*)>(46)(1,screenFadeMessage,nullptr,e);
 for(int x:{static_cast<int>(t.fadeTime*4096.f),0,0})eng<void(__cdecl*)(int)>(50)(x);   // duration 4.12 fixed, no hold, FFADE_IN: from the colour to clear
 for(int c:{200,215,255,alpha})eng<void(__cdecl*)(int)>(48)(c);eng<void(__cdecl*)()>(47)();
}
void downpour_flash(bool on){
 const auto& t=downpourTuning;
 for(std::size_t i=0;i<downpour.light.size();++i){
  Edict* l=downpour.light[i];auto lv=l&&serial(l)==downpour.lightSerial[i]?vars(l):nullptr;if(!lv)continue;
  Edict* p=eng<Edict*(__cdecl*)(int)>(72)(static_cast<int>(i)+1);auto it=live(p)?downpour.players.find(p):downpour.players.end();
  const bool tracked=it!=downpour.players.end()&&it->second.serial==serial(p)&&view_alive(p)&&vars(p);
  const bool show=on&&tracked&&(it->second.outdoors||it->second.outside);
  if(show&&engine[28]){
   const auto& s=it->second;const auto from=s.outdoors?downpour_eye(vars(p)):s.outsideAt;const float sky=s.outdoors?s.skyBottom:s.outsideSky;
   const float at[3]={from[0],from[1],from[2]+(std::max)(0.f,(std::min)(t.lightAbove,sky-from[2]-16.f))};eng<void(__cdecl*)(Edict*,const float*)>(28)(l,at);
   downpour_screen_flash(p,s.outdoors?t.fadeOutdoors:t.fadeNear);
  }
  const unsigned effects=load<unsigned>(lv,0x118);store(lv,0x118,show?effects&~0x80u:effects|0x80u);
 }
}
void downpour_thunder(){
 const auto& t=downpourTuning;const char* sample=downpour.close?"ambience/loud_thunder.wav":DownpourThunder[downpour_random(0,3)&3];int heard=0;
 for(auto e:connected_players()){auto it=downpour.players.find(e);if(!client_ready(e)||it==downpour.players.end()||it->second.serial!=serial(e))continue;++heard;
  const float volume=!downpour.storm?t.thunderNoSky:it->second.outdoors?t.thunderOutdoors:t.thunderIndoors;
  eng<void(__cdecl*)(Edict*,int,const char*,float,float,int,int)>(29)(e,6,sample,volume,2.f,0,static_cast<int>(downpour_random(94,104)));}
 char line[140]{};std::snprintf(line,sizeof(line),"[STORYCOOP_RC4] DOWNPOUR %s strike: %s for %d player(s)\n",downpour.close?"close":"far",sample,heard);downpour_log(line);
}
// A real monster within 1200 units of this point, or any monster hunting a living player: no fake threat now.
bool downpour_threat(const std::array<float,3>& at){
 if(!globals||!engine[72])return false;const float range=downpourTuning.threatRange*downpourTuning.threatRange;
 const int clients=load<int>(globals,0x90),max=load<int>(globals,0x94);
 for(int i=clients+1;i<max;++i){Edict* e=eng<Edict*(__cdecl*)(int)>(72)(i);const void* v=live(e)?vars(e):nullptr;if(!v||!lag_monster(v))continue;
  float d2=0;for(int k=0;k<3;++k){const float dk=load<float>(v,8+k*4)-at[k];d2+=dk*dk;}
  if(d2<range||(engine[64]&&drowned_enemy(e)))return true;}
 return false;
}
void downpour_ambient(const std::array<float,3>& at,const char* sample,float volume,int pitch=0){
 float p[3]={at[0],at[1],at[2]};
 eng<void(__cdecl*)(Edict*,float*,const char*,float,float,int,int)>(30)(eng<Edict*(__cdecl*)(int)>(72)(0),p,sample,volume,0.8f,0,pitch>0?pitch:static_cast<int>(downpour_random(94,104)));   // ATTN_NORM; pitch under 100 plays slower and lower
}
// A haunt behind a player: footsteps start 420 units behind (less before a wall; under 220 an enemy voice instead), an
// enemy voice 600 units behind, a phone 260 units behind (both may be beyond a wall: the next room).
void downpour_haunt_begin(int kind,Edict* e,float now){
 auto& h=downpour.haunt;const auto& t=downpourTuning;auto v=vars(e);if(!v)return;
 const float yaw=load<float>(v,0x78)*0.0174533f;h=DownpourHaunt{};h.target=e;h.serial=serial(e);h.dirX=-std::cos(yaw);h.dirY=-std::sin(yaw);
 const auto o=downpour_origin(v);
 if(kind==1){const std::array<float,3> to{o[0]+h.dirX*t.stepFrom,o[1]+h.dirY*t.stepFrom,o[2]};Trace tr{};eng<void(__cdecl*)(const float*,const float*,int,Edict*,Trace*)>(31)(o.data(),to.data(),1,e,&tr);
  h.distance=tr.fraction>=1.f?t.stepFrom:tr.fraction*t.stepFrom-16.f;if(h.distance<t.stepClear)kind=2;}
 if(kind!=1)h.distance=kind==2?t.voiceDistance:t.phoneDistance;
 h.spot={o[0]+h.dirX*h.distance,o[1]+h.dirY*h.distance,o[2]};h.kind=kind;h.next=now;
 char line[140]{};std::snprintf(line,sizeof(line),"[STORYCOOP_RC4] DOWNPOUR haunt: %s behind player %d (%d units)\n",DownpourHaunts[kind],eng<int(__cdecl*)(Edict*)>(71)(e),static_cast<int>(h.distance));downpour_log(line);
}
void downpour_haunt_step(float now){
 auto& h=downpour.haunt;const auto& t=downpourTuning;auto v=vars(h.target);
 if(h.kind==1){   // closer each step, behind where the player is now
  const auto o=downpour_origin(v);const float distance=h.distance-t.stepCloser*static_cast<float>(h.step);auto it=downpour.players.find(h.target);
  const int ground=downpour.storm&&it!=downpour.players.end()&&it->second.outdoors?1:0;
  downpour_ambient({o[0]+h.dirX*distance,o[1]+h.dirY*distance,o[2]-30.f},DownpourSteps[ground][h.step&3],t.stepVolume);
  if(++h.step>=t.steps)h.kind=0;else h.next=now+t.stepGap;
 }
 else if(h.kind==2){   // a monster call, slowed and deepened; a lower, quieter echo of it a moment later, further back
  if(h.step==0){h.voice=downpour_random(0,11)%12;h.pitch=downpour_random(t.voicePitchLow,t.voicePitchHigh);downpour_ambient(h.spot,DownpourVoices[h.voice],t.voiceVolume,h.pitch);h.step=1;h.next=now+t.voiceEcho;}
  else{downpour_ambient({h.spot[0]+h.dirX*t.voiceEchoBack,h.spot[1]+h.dirY*t.voiceEchoBack,h.spot[2]},DownpourVoices[h.voice],t.voiceEchoVolume,h.pitch-t.voiceEchoLower);h.kind=0;}
 }
 else{downpour_ambient(h.spot,DownpourPhone,t.phoneVolume);if(++h.step>=2)h.kind=0;else h.next=now+t.phoneGap;}
}
void downpour_haunt(float now,bool calm){
 auto& d=downpour;auto& h=d.haunt;const auto& t=downpourTuning;if(!engine[30]||!engine[31]||d.nextHaunt<0)return;
 const bool quiet=calm||d.struggling||now<d.easeUntil||d.phase==2;
 if(h.kind){
  if(now<h.next)return;
  auto v=live(h.target)&&serial(h.target)==h.serial&&client_ready(h.target)&&view_alive(h.target)?vars(h.target):nullptr;
  if(!v||quiet||downpour_threat(downpour_origin(v))){h.kind=0;downpour_log("[STORYCOOP_RC4] DOWNPOUR haunt stopped\n");return;}   // a monster came, a scene began, the player went down
  downpour_haunt_step(now);return;
 }
 if(now<d.nextHaunt)return;
 if(quiet){d.nextHaunt=now+t.hauntRetry;return;}
 std::vector<Edict*> ready;for(auto e:connected_players())if(client_ready(e)&&view_alive(e)&&vars(e))ready.push_back(e);
 if(ready.empty()){d.nextHaunt=now+t.hauntRetry;return;}
 Edict* e=ready[static_cast<std::size_t>(downpour_random(0,static_cast<std::int32_t>(ready.size())-1))%ready.size()];
 if(downpour_threat(downpour_origin(vars(e)))){d.nextHaunt=now+t.hauntRetry;return;}
 d.nextHaunt=now+downpour_mix(t.hauntGapCalm,t.hauntGapPeak)*static_cast<float>(downpour_random(80,120))/100.f;
 const std::int32_t r=downpour_random(0,99);downpour_haunt_begin(r<45?1:r<75?2:3,e,now);
 if(h.kind)downpour_haunt_step(now);   // the first sound at once
}
// The shape: in front of an outdoor player (his view +-20 degrees), in clear sight, on the ground; shown until the
// strike's last flash goes out.
void downpour_shape(float now,float until){
 auto& d=downpour;const auto& t=downpourTuning;auto sv=d.shape&&live(d.shape)&&serial(d.shape)==d.shapeSerial?vars(d.shape):nullptr;
 if(!sv||!engine[28]||!engine[31]||now<d.nextShape||d.tension<t.shapeTension||downpour_random(0,1)!=0)return;
 using LineFn=void(__cdecl*)(const float*,const float*,int,Edict*,Trace*);
 for(std::size_t i=0;i<d.light.size();++i){
  Edict* p=eng<Edict*(__cdecl*)(int)>(72)(static_cast<int>(i)+1);auto it=live(p)?d.players.find(p):d.players.end();
  if(it==d.players.end()||it->second.serial!=serial(p)||!it->second.outdoors||!view_alive(p)||!vars(p))continue;
  auto v=vars(p);const auto eye=downpour_eye(v);
  const float yaw=(load<float>(v,0x78)+static_cast<float>(downpour_random(-20,20)))*0.0174533f,distance=static_cast<float>(downpour_random(static_cast<std::int32_t>(t.shapeNear),static_cast<std::int32_t>(t.shapeFar)));
  const std::array<float,3> ahead{eye[0]+std::cos(yaw)*distance,eye[1]+std::sin(yaw)*distance,eye[2]},below{ahead[0],ahead[1],ahead[2]-t.shapeDrop};
  Trace sight{};eng<LineFn>(31)(eye.data(),ahead.data(),1,p,&sight);if(sight.fraction<1.f)continue;
  Trace ground{};eng<LineFn>(31)(ahead.data(),below.data(),1,p,&ground);if(ground.fraction>=1.f)continue;
  if(downpour_threat(eye))return;
  const float at[3]={ground.end[0],ground.end[1],ground.end[2]};eng<void(__cdecl*)(Edict*,const float*)>(28)(d.shape,at);
  store(sv,0x54,std::atan2(eye[1]-at[1],eye[0]-at[0])*57.29578f);store(sv,0x118,load<unsigned>(sv,0x118)&~0x80u);   // facing the player
  d.shapeUntil=until;d.nextShape=now+t.shapeGap;
  char line[120]{};std::snprintf(line,sizeof(line),"[STORYCOOP_RC4] DOWNPOUR a shape in the flash, %d units from player %d\n",static_cast<int>(distance),static_cast<int>(i)+1);downpour_log(line);
  return;
 }
}
void downpour_shape_hide(){auto sv=downpour.shape&&live(downpour.shape)&&serial(downpour.shape)==downpour.shapeSerial?vars(downpour.shape):nullptr;if(sv)store(sv,0x118,load<unsigned>(sv,0x118)|0x80u);downpour.shapeUntil=-1;}
// A close strike: a small shake for players outdoors; the Maglite flickers for each player with no monster near.
void downpour_close_strike(float now){
 auto& d=downpour;const auto& t=downpourTuning;int flickers=0;
 for(auto e:connected_players()){
  auto it=d.players.find(e);auto v=vars(e);if(it==d.players.end()||it->second.serial!=serial(e)||!client_ready(e)||!view_alive(e)||!v)continue;
  if(it->second.outdoors&&shakeMessage>0&&engine[46]){eng<void(__cdecl*)(int,int,const float*,Edict*)>(46)(1,shakeMessage,nullptr,e);
   for(float x:{t.shakeAmplitude*4096.f,t.shakeDuration*4096.f,t.shakeFrequency*256.f})eng<void(__cdecl*)(int)>(50)(static_cast<int>(x));eng<void(__cdecl*)()>(47)();}   // 4.12, 4.12, 8.8 fixed
  void* p=engine[64]?eng<void*(__cdecl*)(Edict*)>(64)(e):nullptr;
  if(!p||!load<int>(p,0x1ea8)||!(load<unsigned>(p,0x5d0)&8u)||downpour_threat(downpour_origin(v)))continue;
  for(const auto& c:DownpourCuts)d.cuts.push_back({e,serial(e),now+c.first,c.second});++flickers;
 }
 if(flickers){char line[100]{};std::snprintf(line,sizeof(line),"[STORYCOOP_RC4] DOWNPOUR the Maglite flickers for %d player(s)\n",flickers);downpour_log(line);}
}
void downpour_cuts(float now){
 for(auto it=downpour.cuts.begin();it!=downpour.cuts.end();)if(it->at<=now){if(live(it->e)&&serial(it->e)==it->serial)downpour_cut(it->e,it->off);it=downpour.cuts.erase(it);}else ++it;
}
void downpour_strikes(float now,bool calm){
 auto& d=downpour;const auto& t=downpourTuning;if(!engine[29])return;   // thunder on every map; the lights only exist where there is sky
 for(auto it=d.flashes.begin();it!=d.flashes.end();)if(it->at<=now){downpour_flash(it->on);it=d.flashes.erase(it);}else ++it;
 if(d.shapeUntil>=0&&now>=d.shapeUntil)downpour_shape_hide();
 if(d.thunderAt>=0&&now>=d.thunderAt){d.thunderAt=-1;downpour_thunder();}
 const float gap=downpour_mix(t.gapCalm,t.gapPeak);
 if(d.nextStrike<0)d.nextStrike=now+gap*0.5f;
 if(now<d.nextStrike||!d.flashes.empty()||d.thunderAt>=0)return;
 if(calm){d.nextStrike=now+5.f;return;}
 d.close=d.tension>=t.closeTension&&downpour_random(0,2)==0;
 // A flicker: on, off, on again, off; a close strike flickers once more.
 d.flashes.clear();float at=now;for(int k=0;k<(d.close?3:2);++k){if(k)d.flashes.push_back({at,true});at+=k?t.flashAgain:t.flashOn;d.flashes.push_back({at,false});at+=t.flashGap;}
 downpour_flash(true);downpour_shape(now,d.flashes.back().at);if(d.close)downpour_close_strike(now);
 d.thunderAt=now+(d.close?0.15f:static_cast<float>(downpour_random(8,25))/10.f);
 d.nextStrike=now+gap*static_cast<float>(downpour_random(80,120))/100.f;
}
// Phase 3. A monster a map state or a save brings back already has its health: it is not given the buff again.
void downpour_restored(Edict* e){if(!downpour.on||!live(e))return;auto& m=downpour.monsters[e];m=DownpourMonster{};m.serial=serial(e);m.buffed=true;}
float downpour_health_factor(){
 const auto& t=downpourTuning;const int players=party_size();const float f=players>1?t.health:t.healthSolo;
 return (std::min)(f,(std::max)(1.f,t.healthCap/monster_health_factor(players)));   // with the +10% and sc_scale: x2.3 at most together
}
// A kill: a syringe or a box of the nearest living player's ammo, where the monster fell.
void downpour_drop(Edict* monster,const void* v,bool eased){
 auto& d=downpour;const auto& t=downpourTuning;if(!engine[23]||!engine[67]||!engine[71]||!original[1]||!original[6])return;
 const std::array<float,3> at{load<float>(v,8),load<float>(v,12),load<float>(v,16)+16.f};
 Edict* to=nullptr;float best=t.dropReach*t.dropReach;
 for(auto e:connected_players()){auto pv=vars(e);if(!pv||!client_ready(e)||!view_alive(e))continue;float d2=0;for(int k=0;k<3;++k){const float dk=load<float>(pv,8+k*4)-at[k];d2+=dk*dk;}if(d2<best){best=d2;to=e;}}
 if(!to)return;
 const char* cls=nullptr;const bool hurt=load<float>(vars(to),0x164)<t.syringeHealth;
 if(d.syringes<t.syringesPerMap&&(eased||hurt)&&downpour_random(0,t.syringeChance-1)==0){cls="weapon_syringe";}
 else if(d.drops<t.dropsPerMap&&downpour_random(0,(eased?t.dropChanceEased:t.dropChance)-1)==0){
  void* p=nullptr;std::size_t n=0;Edict* held=nullptr;void* weapon=nullptr;
  if(player_memory(to,p,n))if(const auto bits=load<std::uint32_t>(p,0x252c);bits&&item_object(bits,held,weapon))
   for(const auto& b:AmmoBoxes)if(!std::strcmp(classname(held),b.weapon)&&ammo_box_ready(b))cls=b.box;
 }
 if(!cls)return;
 const int maxEdicts=load<int>(globals,0x94);int used=0;for(int i=0;i<maxEdicts;++i)if(live(eng<Edict*(__cdecl*)(int)>(72)(i)))++used;
 if(used>=maxEdicts-96)return;   // never close to the edict limit (as the Q drop)
 Edict* c=eng<Edict*(__cdecl*)(int)>(23)(eng<int(__cdecl*)(const char*)>(67)(cls));if(!live(c))return;
 char origin[64]{};std::snprintf(origin,sizeof(origin),"%.1f %.1f %.1f",at[0],at[1],at[2]);
 KeyValue data{const_cast<char*>(cls),const_cast<char*>("origin"),origin,0};native<void(__cdecl*)(Edict*,KeyValue*)>(6)(c,&data);
 if(native<int(__cdecl*)(Edict*)>(1)(c)!=0){if(live(c)){assist_unlink(c);eng<void(__cdecl*)(Edict*)>(22)(c);}return;}
 if(!std::strcmp(cls,"weapon_syringe"))++d.syringes;else ++d.drops;
 char line[160]{};std::snprintf(line,sizeof(line),"[STORYCOOP_RC4] DOWNPOUR %s dropped by %s for player %d%s\n",cls,classname(monster),eng<int(__cdecl*)(Edict*)>(71)(to),eased?" (eased)":"");downpour_log(line);
}
void downpour_monsters(float now,bool calm){
 auto& d=downpour;const auto& t=downpourTuning;if(now<d.nextMonsters||!engine[72])return;d.nextMonsters=now+t.monsterLook;
 const bool eased=d.struggling||now<d.easeUntil;float factor=0;
 const int clients=load<int>(globals,0x90),max=load<int>(globals,0x94);
 for(int i=clients+1;i<max;++i){
  Edict* e=eng<Edict*(__cdecl*)(int)>(72)(i);void* v=live(e)?vars(e):nullptr;if(!v)continue;const unsigned flags=load<unsigned>(v,0x1a8);if(!(flags&0x20u)||(flags&8u))continue;   // FL_MONSTER, not FL_CLIENT
  auto& m=d.monsters[e];if(m.serial!=serial(e)){m=DownpourMonster{};m.serial=serial(e);}
  if(m.dead)continue;
  const bool alive=load<float>(v,0x164)>0&&load<int>(v,0x174)==0;
  if(!m.seen){
   if(alive&&load<float>(v,0x170)==0.f)continue;   // not in play yet (staged, frozen, an actor): looked at again later
   m.seen=true;m.kept=!alive||scale_kept(e);if(m.kept)continue;   // a corpse placed dead keeps its look
   if(load<int>(v,0x160)==0)store(v,0x160,t.darkFx);
   if(!m.buffed){m.buffed=true;if(!eased){if(!factor)factor=downpour_health_factor();store(v,0x164,load<float>(v,0x164)*factor);if(load<float>(v,0x1b4)>0)store(v,0x1b4,load<float>(v,0x1b4)*factor);
    if(d.buffed++==0){char line[140]{};std::snprintf(line,sizeof(line),"[STORYCOOP_RC4] DOWNPOUR monsters: health x%.2f, darker (render effect %d), faster while hunting\n",factor,t.darkFx);downpour_log(line);}}}
  }
  if(m.kept)continue;
  if(!alive){m.dead=true;downpour_drop(e,v,eased);continue;}
  const bool hunting=!eased&&!calm&&engine[64]&&drowned_enemy(e)!=nullptr;const float rate=load<float>(v,0x13c);
  if(hunting&&rate==1.f){store(v,0x13c,t.speed);m.fast=true;}   // a new sequence sets 1.0 again: set at the next look
  else if(!hunting&&m.fast){if(rate==t.speed)store(v,0x13c,1.f);m.fast=false;}
 }
}
void downpour_frame(){
 if(!downpour.on||!globals||!engine[72])return;const float now=load<float>(globals,0);
 if(downpour.last<0)downpour_first_frame(now);
 const float dt=std::clamp(now-downpour.last,0.f,0.5f);downpour.last=now;
 const auto players=connected_players();bool struggle=false,calm=boss_fight();
 for(auto e:players){auto v=vars(e);if(!v||!client_ready(e))continue;auto& s=downpour.players[e];if(s.serial!=serial(e)){s=DownpourPlayer{};s.serial=serial(e);}
  const bool hurt=!view_alive(e)||load<float>(v,0x164)<downpourTuning.struggleHealth;if(hurt&&!s.hurt)struggle=true;s.hurt=hurt;if(in_scene(e)||busy_code(e))calm=true;}
 downpour_director(now,dt,struggle,calm);downpour_strikes(now,calm);downpour_cuts(now);downpour_haunt(now,calm);downpour_monsters(now,calm);
 for(auto e:players)downpour_player(e,now);
 if(now>=downpour.nextLog){downpour.nextLog=now+60.f;static const char* const phases[3]={"build-up","peak","rest"};char line[140]{};
  std::snprintf(line,sizeof(line),"[STORYCOOP_RC4] DOWNPOUR tension=%.2f %s cap=%.2f%s monsters=%d boxes=%d syringes=%d\n",downpour.tension,phases[downpour.phase],downpour.cap,now<downpour.easeUntil?" eased":"",downpour.buffed,downpour.drops,downpour.syringes);log(line);}   // once a minute: outside the 60-line limit
}
