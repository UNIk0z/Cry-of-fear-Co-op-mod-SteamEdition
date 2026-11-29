// Owned SDK fixture for qol2-runtime.hpp (v0.10): host options, hardcore (no saves, no respawn),
// monster scaling, dodge kept, ping, scare removed (v0.10.8), run timer, black and white, teammate outline, hunted mode.
// No game code is loaded and no game is launched.
#define _CRT_SECURE_NO_WARNINGS
#include "adapter.cpp"
#include <cassert>
#include <map>
namespace rc4 {struct Edict {std::array<unsigned char,0x400> data{};};}
using namespace rc4;
namespace {
std::array<Edict,48> entities{};
std::unordered_map<Edict*,std::vector<unsigned char>> mem;
std::array<unsigned char,0xa0> globalData{};
std::vector<std::string> strings{"","s4_start","player","monster_zombie","monster_bosschainsaw"};
std::unordered_map<Edict*,std::map<std::string,std::string>> helpers;
std::vector<std::string> lines,serverCommands,argv,precached,models,sounds;std::string gameDir;int nextFree=40;
std::map<std::string,float> cvars;
struct Sent {int dest=0,type=0;Edict* to=nullptr;std::vector<int> bytes;std::vector<float> coords;std::vector<std::string> texts;};
std::vector<Sent> sent;Sent building;
bool logged(const char* part){for(const auto& l:lines)if(l.find(part)!=std::string::npos)return true;return false;}
int intern(const char* s){for(std::size_t i=0;i<strings.size();++i)if(strings[i]==s)return static_cast<int>(i);strings.emplace_back(s);return static_cast<int>(strings.size()-1);}
const char* str(int n){return n>=0&&n<static_cast<int>(strings.size())?strings[n].c_str():"";}
int index(Edict* e){for(int i=0;i<48;++i)if(e==&entities[i])return i;return -1;}
Edict* byindex(int i){return i>=0&&i<48?&entities[i]:nullptr;}
void* ev(Edict* e){return e->data.data()+0x80;}
void* pd(Edict* e){auto it=mem.find(e);return it==mem.end()?nullptr:it->second.data();}
void* alloc(Edict* e,int n){mem[e]=std::vector<unsigned char>(n);return mem[e].data();}
void free_(Edict* e){mem.erase(e);}
void print(const char* s){lines.emplace_back(s);}
void client_print(Edict* e,int,const char* s){lines.emplace_back("CLIENT"+std::to_string(index(e))+":"+s);}
void server_command(const char* s){serverCommands.emplace_back(s);}
void __cdecl stuff_(Edict*,const char*,...){}
const char* arg(int i){return i>=0&&i<static_cast<int>(argv.size())?argv[i].c_str():"";}
void dir_(char* out){std::strcpy(out,gameDir.c_str());}
int listen(){return 0;}
float cvar_get(const char* n){auto it=cvars.find(n);return it==cvars.end()?0.f:it->second;}
void cvar_register(cvar_t* c){cvars.emplace(c->name,c->value);}
int precache_model_(const char* s){models.emplace_back(s);return 70+static_cast<int>(models.size());}
int precache_(const char* s){precached.emplace_back(s);return static_cast<int>(precached.size());}
void sound_(Edict* e,int channel,const char* s,float,float,int,int){sounds.push_back(std::to_string(index(e))+":"+std::to_string(channel)+":"+s);}
std::int32_t random_(std::int32_t low,std::int32_t){return low;}
char* info_buffer(Edict* e){return reinterpret_cast<char*>(e);}
char* info_value(char* buffer,char* key){static std::string out;out=std::strcmp(key,"name")?"":index(reinterpret_cast<Edict*>(buffer))==1?"Katz":"Bob";return const_cast<char*>(out.c_str());}
void begin_(int dest,int type,const float*,Edict* e){building={};building.dest=dest;building.type=type;building.to=e;}
void byte_(int v){building.bytes.push_back(v);}
void coord_(float v){building.coords.push_back(v);}
void string_(const char* s){building.texts.emplace_back(s?s:"");}
void end_(){sent.push_back(building);building={};}
// World: floor z=0 (a standing origin is z>=36), a wall at x=600..640 (x 600-640 blocks sight and walking).
bool solid(const float* p){return p[2]<36||(p[0]>600&&p[0]<640);}
void hull(const float* a,const float* b,int,int,Edict*,Trace* t){
 *t={};if(solid(a)){t->startSolid=1;t->allSolid=solid(b);return;}t->fraction=1;
 if(b[2]<a[2]){if(b[2]<36)t->fraction=(a[2]-36)/(a[2]-b[2]);return;}
 for(float s=0.f;s<=1.f;s+=0.02f){const float p[3]={a[0]+(b[0]-a[0])*s,a[1]+(b[1]-a[1])*s,a[2]};if(solid(p)){t->fraction=s;return;}}
}
// Line traces: the wall at x 600..640 and a back wall at x=2000.
void line_(const float* a,const float* b,int,Edict*,Trace* t){
 *t={};t->fraction=1;for(int k=0;k<3;++k)t->end[k]=b[k];
 for(float s=0.f;s<=1.f;s+=0.001f){const float p[3]={a[0]+(b[0]-a[0])*s,a[1]+(b[1]-a[1])*s,a[2]+(b[2]-a[2])*s};if((p[0]>600&&p[0]<640)||p[0]>=2000||p[2]<0){t->fraction=s;for(int k=0;k<3;++k)t->end[k]=p[k];return;}}
}
int contents(const float*){return -1;}
Edict* find_(Edict* start,const char* key,const char* value){
 const int field=std::strcmp(key,"classname")==0?0:std::strcmp(key,"model")==0?0x370:0x1d0;   // "model": a fixture slot (v0.10.9 spawn rooms)
 for(int i=start?index(start)+1:1;i<48;++i)if(load<int>(&entities[i],0)==0&&std::strcmp(str(load<int>(ev(&entities[i]),field)),value)==0)return &entities[i];
 return &entities[0];
}
Edict* created(int type){auto e=&entities[nextFree++];assert(nextFree<48);*e={};store(e,0,0);store(e,4,500+nextFree);store(ev(e),0,type);return e;}
void remove_(Edict* e){release(e);store(e,0,1);helpers.erase(e);}
int spawns=0;std::string lastAngles;
int spawn_(Edict* e){++spawns;if(!std::strcmp(classname(e),"monster_booksimonsledgehammer")){store(ev(e),0x164,static_cast<float>(std::atof(helpers[e]["health"].c_str())));store(ev(e),0x1a8,0x20u);}return 0;}
void key_(Edict* e,KeyValue* kv){
 helpers[e][kv->key]=kv->value;kv->handled=1;
 if(!std::strcmp(kv->key,"targetname"))store(ev(e),0x1d0,intern(kv->value));
 if(!std::strcmp(kv->key,"angles"))lastAngles=kv->value;
 if(!std::strcmp(kv->key,"origin")){float x=0,y=0,z=0;assert(std::sscanf(kv->value,"%f %f %f",&x,&y,&z)==3);store(ev(e),8,x);store(ev(e),12,y);store(ev(e),16,z);}
}
std::vector<std::string> used;
void use_(Edict* h,Edict*){
 used.push_back(classname(h));
 // cof_phonedisable (decomp effects.cpp 8595): the phone of FindEntityByClassname(NULL,"player").
 if(!std::strcmp(classname(h),"cof_phonedisable")){Edict* who=rc4::find(nullptr,"classname","player");if(who&&pd(who))store(pd(who),0x1f14,1);}
 if(!std::strcmp(classname(h),"trigger_relay")){auto victim=find_next(nullptr,"targetname",helpers[h]["killtarget"].c_str());if(victim)store(victim,0,1);}
}
void player(int i,float x,float y){
 auto e=&entities[i];*e={};store(e,0,0);store(e,4,100+i);store(ev(e),0,intern("player"));store(ev(e),8,x);store(ev(e),12,y);store(ev(e),16,36.f);store(ev(e),0x164,100.f);store(ev(e),0x1a8,0x200u);
 allocate(e,PlayerBytes);auto& a=allocations.at(e);a.commands=true;a.hudDue=0;
}
Edict* monster(int i,const char* cls,float health){auto e=&entities[i];*e={};store(e,0,0);store(e,4,300+i);store(ev(e),0,intern(cls));store(ev(e),0x164,health);store(ev(e),0x1b4,health);store(ev(e),0x170,1.f);store(ev(e),0x1a8,0x20u);return e;}
void now(float t){store(globals,0,t);}
void changelevel_(char*,char*){}
std::string read(const std::filesystem::path& p){std::ifstream f(p,std::ios::binary);return std::string((std::istreambuf_iterator<char>(f)),std::istreambuf_iterator<char>());}
const Sent* last_type(int type){for(auto it=sent.rbegin();it!=sent.rend();++it)if(it->type==type)return &*it;return nullptr;}
int count_type(int type){int n=0;for(const auto& s:sent)if(s.type==type)++n;return n;}
}
int main(int argc,char** argv_){
 assert(argc==2);gameDir=argv_[1];
 globals=globalData.data();verified=true;store(globals,0x0c,1);store(globals,0x90,4);store(globals,0x94,48);now(5.f);
 engine[0]=reinterpret_cast<void*>(&precache_model_);engine[1]=reinterpret_cast<void*>(&precache_);engine[14]=reinterpret_cast<void*>(&find_);engine[22]=reinterpret_cast<void*>(&remove_);engine[23]=reinterpret_cast<void*>(&created);
 engine[29]=reinterpret_cast<void*>(&sound_);engine[31]=reinterpret_cast<void*>(&line_);engine[34]=reinterpret_cast<void*>(&hull);engine[39]=reinterpret_cast<void*>(&server_command);engine[41]=reinterpret_cast<void*>(&stuff_);engine[45]=reinterpret_cast<void*>(&contents);
 engine[46]=reinterpret_cast<void*>(&begin_);engine[47]=reinterpret_cast<void*>(&end_);engine[48]=reinterpret_cast<void*>(&byte_);engine[50]=reinterpret_cast<void*>(&byte_);engine[53]=reinterpret_cast<void*>(&coord_);engine[54]=reinterpret_cast<void*>(&string_);
 engine[56]=reinterpret_cast<void*>(&cvar_register);engine[57]=reinterpret_cast<void*>(&cvar_get);
 engine[63]=reinterpret_cast<void*>(&alloc);engine[64]=reinterpret_cast<void*>(&pd);engine[65]=reinterpret_cast<void*>(&free_);engine[66]=reinterpret_cast<void*>(&str);engine[67]=reinterpret_cast<void*>(&intern);engine[68]=reinterpret_cast<void*>(&ev);
 engine[71]=reinterpret_cast<void*>(&index);engine[72]=reinterpret_cast<void*>(&byindex);engine[80]=reinterpret_cast<void*>(&client_print);engine[81]=reinterpret_cast<void*>(&print);engine[83]=reinterpret_cast<void*>(&arg);
 engine[90]=reinterpret_cast<void*>(&random_);engine[99]=reinterpret_cast<void*>(&dir_);engine[106]=reinterpret_cast<void*>(&info_buffer);engine[107]=reinterpret_cast<void*>(&info_value);engine[115]=reinterpret_cast<void*>(&listen);
 original[1]=reinterpret_cast<void*>(&spawn_);original[3]=reinterpret_cast<void*>(&use_);original[6]=reinterpret_cast<void*>(&key_);
 for(auto& e:entities)store(&e,0,1);store(&entities[0],0,0);store(ev(&entities[0]),0,intern("worldspawn"));
 proFontMessage=77;blackWhiteMessage=81;chapterMessage=82;creditsMessage=83;
 const std::filesystem::path dir=gameDir;auto p1=&entities[1],p2=&entities[2];
 player(1,0,0);player(2,200,0);

 // --- Options: registered in every game, read twice a second, all off by default.
 qol2_register();for(const char* c:{"sc_hunted","sc_scale","sc_outline","sc_timer","sc_norespawn","sc_noteleports","sc_noir","sc_color"})assert(cvars.count(c)&&cvars[c]==0.f);
 assert(cvars.count("sc_doorwait")&&cvars["sc_doorwait"]==1.f&&door_wait_on());   // v0.10.3: the one host option on by default
 host_options_frame();assert(!hostOptions.hunted&&!hostOptions.scale&&!hostOptions.outline&&!hostOptions.timer&&!hostOptions.norespawn&&!hints_off());
 cvars["sv_disablehints"]=1;now(5.6f);host_options_frame();assert(hints_off());cvars["sv_disablehints"]=0;now(6.2f);host_options_frame();

 // --- Each player's colour and black-and-white choice from sc_mdl (older games send neither).
 argv={"sc_mdl","simon","auto","1","3","1"};assert(model_report_command(p2,"sc_mdl")&&playerPrefs[2].colour==3&&playerPrefs[2].noir);
 argv={"sc_mdl","simon","auto"};assert(model_report_command(p2,"sc_mdl")&&playerPrefs[2].colour==3);
 assert((player_colour(2)==std::array<unsigned char,3>{235,220,50})&&(player_colour(1)==std::array<unsigned char,3>{230,40,40})&&(player_colour(4)==std::array<unsigned char,3>{235,220,50}));

 // --- #19 No saves: the co-op save is refused. No respawn: the native waits are pushed ahead.
 cvars["sv_coop_nosave"]=1;lines.clear();checkpoint_save(p1);assert(logged("saving is off on this server")&&logged("CLIENT1:Could not save:"));
 // v0.10.1: the host's recorder does not open the save window ("Saving... Saved") when saving is off.
 saveLoadMessage=90;lines.clear();sent.clear();assert(recorder_begin(1,90,nullptr,p1));recorder_write(48,0,0,nullptr);recorder_write(54,0,0,"Storage Tunnel");assert(recorder_end());
 assert(logged("CLIENT1:Could not save:")&&count_type(90)==0&&!saveWindow.actor);saveLoadMessage=0;cvars["sv_coop_nosave"]=0;
 cvars["sc_norespawn"]=1;now(6.8f);host_options_frame();store(ev(p2),0x174,2);store(ev(p2),0x164,0.f);
 store(pd(p2),PlayerRespawnDelay,10.f);store(pd(p2),PlayerDeadNotify,10.f);store(pd(p2),PlayerAutoRevive,30.f);norespawn_frame(p2);
 assert(load<float>(pd(p2),PlayerRespawnDelay)>60.f&&load<float>(pd(p2),PlayerDeadNotify)>60.f&&load<float>(pd(p2),PlayerAutoRevive)>600.f);
 fallBacks[p2].serial=serial(p2);store(pd(p2),PlayerAutoRevive,8.f);norespawn_frame(p2);assert(load<float>(pd(p2),PlayerAutoRevive)==8.f);fallBacks.clear();   // a fall respawn keeps its 2 s
 store(p1,0,1);store(pd(p2),PlayerAutoRevive,8.f);norespawn_frame(p2);assert(load<float>(pd(p2),PlayerAutoRevive)==8.f);store(p1,0,0);   // nobody left to revive him: the game's own respawn
 store(ev(p2),0x174,0);store(ev(p2),0x164,100.f);cvars["sc_norespawn"]=0;now(7.4f);host_options_frame();

 // --- #9 Monster health by party size: off, one player, two players, bosses, once each.
 auto z=monster(10,"monster_zombie",100.f);auto boss=monster(11,"monster_bosschainsaw",1000.f);
 scale_frame();assert(load<float>(ev(z),0x164)==100.f);
 cvars["sc_scale"]=1;now(8.f);host_options_frame();store(p2,0,1);scale_frame();assert(load<float>(ev(z),0x164)==100.f);   // alone: x1.0
 store(p2,0,0);now(8.6f);scale_frame();assert(std::fabs(load<float>(ev(z),0x164)-135.f)<0.01f&&std::fabs(load<float>(ev(z),0x1b4)-135.f)<0.01f&&load<float>(ev(boss),0x164)==1000.f&&logged("SCALE monster health x1.35 for 2 players"));
 now(9.2f);scale_frame();assert(std::fabs(load<float>(ev(z),0x164)-135.f)<0.01f);                                    // once
 qol2_map_changed();host_options_frame();scale_restored(z);now(9.5f);scale_frame();assert(std::fabs(load<float>(ev(z),0x164)-135.f)<0.01f);   // a revisit or a load restores it scaled: not again
 assert(std::fabs(scale_factor(4)-2.05f)<0.001f&&scale_factor(9)==scale_factor(4));
 cvars["sc_scale"]=0;now(9.8f);host_options_frame();store(z,0,1);store(boss,0,1);

 // --- #21 Dodge kept per player across maps.
 store<unsigned char>(pd(p1),PlayerDodgeDisabled,1);qol2_after_command(p1,"dodgetoggle");assert(dodgeChoice["slot1"]==1);
 qol2_map_changed();player(1,0,0);assert(load<unsigned char>(pd(p1),PlayerDodgeDisabled)==0);dodge_frame(p1);assert(load<unsigned char>(pd(p1),PlayerDodgeDisabled)==1&&logged("DODGE player=1 kept off"));

 // --- #8 Ping: glow at the wall the player looks at, text to everyone with the distance, 2 s cooldown.
 ping_precache();assert(pingSprite==71&&models.back()=="sprites/glow01.spr");sent.clear();now(20.f);
 store(ev(p1),0x178,0.f);store(ev(p1),0x17c,0.f);store(ev(p1),0x180,28.f);store(ev(p1),0x74,0.f);store(ev(p1),0x78,0.f);   // eye 28 up, looking along +x
 assert(qol2_client_command(p1,"sc_ping"));
 {const Sent* g=nullptr;for(const auto& m:sent)if(m.type==23&&m.dest==2)g=&m;assert(g&&g->dest==2&&(g->bytes==std::vector<int>{23,71,30,30,220})&&g->coords.size()==3&&g->coords[0]>590.f&&g->coords[0]<601.f&&std::fabs(g->coords[2]-64.f)<0.5f);}   // 3 s
 {int texts=0;for(const auto& s:sent)if(s.type==23&&!s.texts.empty()){++texts;assert(s.texts[0].rfind("Katz: here (",0)==0);}assert(texts==2);}
 sent.clear();now(21.f);qol2_client_command(p1,"sc_ping");assert(sent.empty());   // cooldown
 now(23.f);store(ev(p1),0x174,2);qol2_client_command(p1,"sc_ping");assert(sent.empty());store(ev(p1),0x174,0);  // not while down
 sent.clear();now(25.f);store(&entities[5],0,0);store(&entities[5],4,9);view_seen(&entities[5],p2);assert(qol2_client_command(p1,"sc_ping"));   // a teammate in a scene gets no text
 {int texts=0;for(const auto& s:sent)if(s.type==23&&!s.texts.empty())++texts;assert(texts==1);}clientViews.erase(p2);store(&entities[5],0,1);

 // --- #18 Scare: removed in v0.10.8; an old J bind is taken and does nothing (no sound, no text).
 sounds.clear();lines.clear();now(30.f);assert(qol2_client_command(p1,"sc_scare")&&sounds.empty()&&lines.empty());

 // --- #17 Run timer: counts story map time, splits at chapter cards, kept in a save.
 run_timer_set(0);now(100.f);run_timer_frame();now(100.5f);run_timer_frame();now(101.f);run_timer_frame();assert(std::fabs(runTimer.seconds-1.0)<0.01);
 now(1.f);run_timer_frame();assert(std::fabs(runTimer.seconds-1.0)<0.01);   // a new map starts its clock again: nothing lost or added
 runTimer.seconds=3725;cvars["sc_timer"]=1;host_options_frame();sent.clear();
 message_begin(1,82,nullptr,p1);write_string("Chapter 2");write_string("Who is that doctor?");message_end();
 message_begin(1,82,nullptr,p2);write_string("Chapter 2");write_string("Who is that doctor?");message_end();assert(runTimer.shown=="Chapter 2: run 1:02:05 (last chapter 1:02:05)");
 now(5.f);run_timer_frame();now(8.5f);run_timer_frame();{int shown=0;for(const auto& s:sent)if(s.type==23&&!s.texts.empty()&&s.texts[0]==runTimer.shown)++shown;assert(shown==2);}
 message_begin(1,82,nullptr,p1);write_string("Game over");message_end();assert(runTimer.title=="Chapter 2");
 now(70.f);message_begin(1,82,nullptr,p1);write_string("Chapter 2");message_end();assert(runTimer.splitDue<0&&runTimer.chapterStart==3725);   // the same card after a game over restart: no new split
 std::filesystem::create_directories(dir/"storycoop_saves");run_timer_save(2);assert(read(dir/"storycoop_saves"/"slot2.cofrun")=="3725"&&run_timer_saved(2)==3725&&run_timer_saved(3)==0);
 cvars["sc_timer"]=2;now(9.f);host_options_frame();sent.clear();now(9.5f);run_timer_frame();{const Sent* t=last_type(23);assert(t&&t->texts.size()==1&&t->texts[0]=="1:02:05");}
 cvars["sc_timer"]=0;now(10.f);host_options_frame();

 // --- #35 Black and white for the player who chose it: sent once per map, and kept on.
 sent.clear();noir_frame(p2);noir_frame(p2);noir_frame(p1);assert(count_type(81)==1&&last_type(81)->to==p2&&last_type(81)->bytes==std::vector<int>{255});   // full strength
 message_begin(1,81,nullptr,p2);write_byte(0);message_end();assert(last_type(81)->bytes==std::vector<int>{255});   // a scene's "off" stays on for him
 message_begin(1,81,nullptr,p1);write_byte(0);message_end();assert(last_type(81)->bytes==std::vector<int>{0});   // the others as the game says

 // --- #10/#30 Outline: far teammates only, in their colour, not in scenes.
 std::array<unsigned char,0x100> state{};assert(!outline_state(state.data(),p2,p1));
 cvars["sc_outline"]=1;now(11.f);host_options_frame();assert(!outline_state(state.data(),p2,p1));   // 200 units: too near
 store(ev(p2),8,900.f);assert(outline_state(state.data(),p2,p1)&&load<int>(state.data(),0x54)==19&&state[0x50]==235&&state[0x51]==220&&state[0x52]==50);
 store(&entities[5],0,0);store(&entities[5],4,9);view_seen(&entities[5],p1);state={};assert(!outline_state(state.data(),p2,p1));clientViews.erase(p1);store(&entities[5],0,1);
 store(ev(p2),8,200.f);cvars["sc_outline"]=0;now(11.6f);host_options_frame();

 // --- #16 Hunted: off by default; with the model, he comes from a walked spot out of sight, once.
 qol2_map_changed();qol2_world_spawned();assert(!hunt.precached);
 cvars["sc_hunted"]=1;now(12.f);host_options_frame();qol2_world_spawned();assert(!hunt.precached&&logged("models/booksimon.mdl is missing"));
 std::filesystem::create_directories(dir/"models");{std::ofstream(dir/"models"/"booksimon.mdl")<<"m";}
 qol2_world_spawned();assert(hunt.precached&&models.back()=="models/booksimon.mdl");
 // The team walked from x=-300 eastwards; a crumb behind the wall (x 1200) is out of sight.
 hunt.crumbs={{10.f,{1200.f,0.f,36.f}},{12.f,{-1200.f,0.f,36.f}}};now(100.f);hunt_frame();assert(!hunt.who);   // first visit: waits 150 s
 now(260.f);hunt_frame();assert(hunt.who&&live(hunt.who)&&std::fabs(load<float>(ev(hunt.who),8)-1200.f)<0.1f&&logged("HUNTED Book Simon appears at 1200 0 36"));
 {const Sent* t=last_type(77);assert(t&&t->texts==std::vector<std::string>{"Something is following you."});}
 assert(hunt_entity(hunt.who)&&!hunt_entity(z)&&!hunt_entity(p1));   // never kept in a map state or a save (state_capture)
 // A scene: he goes, and comes back no sooner than 4 min later.
 store(&entities[5],0,0);store(&entities[5],4,9);view_seen(&entities[5],p2);now(270.f);hunt_frame();assert(!hunt.who&&logged("HUNTED Book Simon gone (a scene started)"));clientViews.erase(p2);store(&entities[5],0,1);
 now(300.f);hunt_frame();assert(!hunt.who);
 // Killed: he comes back later.
 now(520.f);hunt.crumbs.push_back({400.f,{1300.f,40.f,36.f}});hunt_frame();assert(hunt.who);store(ev(hunt.who),0x164,0.f);now(530.f);hunt_frame();assert(!hunt.who&&logged("HUNTED Book Simon is down"));
 // Never seen near: he goes after 3 min.
 now(775.f);hunt_frame();assert(hunt.who);now(960.f);hunt_frame();assert(!hunt.who&&logged("he never caught up"));
 cvars["sc_hunted"]=0;

 // v0.10.1: a player who leaves takes his slot's records along, so the next one in that slot is asked again (sc_report).
 netTuned.insert(2);modelReports[2]={"simon_camo","auto"};playerLanguage[2]=3;playerPrefs[2].colour=5;qol2_disconnect(p2);
 assert(!netTuned.count(2)&&!modelReports.count(2)&&!playerLanguage.count(2)&&!playerPrefs.count(2));

 // --- v0.10.1 boss review (docs/BOSS_REVIEW.md): the fight starts with its bar.
 {nextFree=40;qol2_map_changed();coop_map_changed();engine[6]=reinterpret_cast<void*>(&changelevel_);player(1,0,0);player(2,200,0);
  auto saw=monster(20,"monster_bosschainsaw",1000.f);store(ev(saw),0x1d0,intern("theboss"));
  auto holder=monster(22,"monster_generic",100.f);store(ev(holder),0x1d0,intern("fagnerd"));
  auto bar=&entities[21];*bar={};store(bar,0,0);store(bar,4,421);store(ev(bar),0,intern("cof_bosshealthbar"));store(ev(bar),0x1d0,intern("bossbar"));store(ev(bar),0x1d8,intern("theboss"));
  // Monster health by party size: the bar's target and a monster_generic keep theirs.
  cvars["sc_scale"]=1;hostOptions.next=-1;host_options_frame();auto z2=monster(23,"monster_zombie",100.f);scale_frame();
  assert(load<float>(ev(holder),0x164)==100.f&&load<float>(ev(saw),0x164)==1000.f&&std::fabs(load<float>(ev(z2),0x164)-135.f)<0.01f);cvars["sc_scale"]=0;host_options_frame();
  // A death before the fight is not a game over; neither does a fall wait out the boss.
  store(ev(p2),0x174,2);store(ev(p2),0x164,0.f);boss_frame();assert(!bossOver&&!boss_fight());
  boss_bar_lookup(nullptr,"targetname","bossbar",bar);assert(bossBarSeen&&boss_fight()&&logged("BOSS fight starts")&&bossDownBefore.size()==1);
  boss_frame();assert(!bossOver);   // down before the bar: the fight goes on
  store(ev(p2),0x174,0);store(ev(p2),0x164,50.f);boss_frame();assert(!bossOver&&bossDownBefore.empty());   // revived
  // A player who comes in during the fight is shown the bar (its own Use, which sends it to everyone).
  used.clear();player(3,300,0);boss_frame();assert(std::count(used.begin(),used.end(),std::string("cof_bosshealthbar"))==1&&logged("BOSS health bar shown to player=3"));
  boss_frame();assert(std::count(used.begin(),used.end(),std::string("cof_bosshealthbar"))==1);store(&entities[3],0,1);
  store(ev(p2),0x174,2);store(ev(p2),0x164,0.f);boss_frame();assert(bossOver&&logged("BOSS player died"));
  // After a load inside the fight (autosave, game over) the used bar (iuser1 1) carries the fight on.
  coop_map_changed();store(ev(p2),0x174,0);store(ev(p2),0x164,100.f);store(ev(bar),0x248,1);boss_frame();assert(bossBarSeen&&logged("BOSS fight goes on after the load"));
  coop_map_changed();store(ev(saw),0x174,2);boss_frame();assert(!bossBarSeen);store(ev(saw),0x174,0);   // a dead boss: no fight
  // Hunted: never on a boss map.
  qol2_map_changed();cvars["sc_hunted"]=1;now(12.f);hostOptions.next=-1;host_options_frame();qol2_world_spawned();assert(hunt.precached);
  now(500.f);hunt.crumbs={{10.f,{1200.f,0.f,36.f}}};hunt_frame();now(800.f);hunt_frame();assert(!hunt.who&&hunt.bossMap&&logged("a boss fight is here"));cvars["sc_hunted"]=0;
  store(saw,0,1);store(holder,0,1);store(bar,0,1);store(z2,0,1);}

 // --- v0.10.2 (docs/V0102_RELEASE.md).
 {nextFree=40;qol2_map_changed();coop_map_changed();player(1,0,0);player(2,200,0);
  // 1. A co-op level-change door: with sc_doorwait 0 its zone is ready for whoever uses the door.
  auto zone=&entities[20];*zone={};store(zone,0,0);store(zone,4,420);store(ev(zone),0,intern("trigger_coop_changelevel"));
  cvars["sc_doorwait"]=0;hostOptions.next=-1;host_options_frame();
  lines.clear();door_ready_after_think(zone);assert(load<int>(ev(zone),0x248)==1&&logged("DOORS a co-op level-change door opens"));
  cvars["sc_doorwait"]=1;hostOptions.next=-1;host_options_frame();store(ev(zone),0x248,0);
  auto relay=&entities[21];*relay={};store(relay,0,0);store(relay,4,421);store(ev(relay),0,intern("trigger_relay"));door_ready_after_think(relay);assert(load<int>(ev(relay),0x248)==0);
  // 2. A Carcass head whose owner is gone touches a player: the world is its owner, so the damage has an attacker.
  auto carcass=monster(22,"monster_roofboss",100.f);allocate(carcass,0x400);auto head=&entities[23];*head={};store(head,0,0);store(head,4,423);store(ev(head),0,intern("roofboss_head"));store(ev(head),0x19c,carcass);
  orphan_owner_touch(head,p1);assert(load<Edict*>(ev(head),0x19c)==carcass);   // the Carcass is there: untouched
  orphan_owner_touch(head,head);assert(load<Edict*>(ev(head),0x19c)==carcass);   // not a player
  release(carcass);store(carcass,0,1);lines.clear();orphan_owner_touch(head,p1);assert(load<Edict*>(ev(head),0x19c)==&entities[0]&&logged("TOUCH roofboss_head hit a player after its owner was gone"));
  // 3. A grouped pickup copy is not solid in anyone's game; others are untouched.
  auto tape=&entities[24];*tape={};store(tape,0,0);store(tape,4,424);store(ev(tape),0,intern("item_key"));store(ev(tape),0x10c,2);
  std::array<unsigned char,0x100> st{};store<short>(st.data(),0x3a,2);pickup_unblocking(st.data(),tape);assert(load<short>(st.data(),0x3a)==2);
  pickup_group(tape,1);assert(load<int>(ev(tape),0x244)==2);pickup_unblocking(st.data(),tape);assert(load<short>(st.data(),0x3a)==0);
  pickup_group(tape,-1);assert(load<int>(ev(tape),0x244)==0);
  // 6. Fuse sockets: a use keeps the others' fuses while another locked socket for that card is on the map.
  std::filesystem::create_directories(dir/"inventoryitems");{std::ofstream(dir/"inventoryitems"/"fuse.txt")<<"\"map_name\"\n{\n\tdata\t\"fuse\"\n}\n";}
  auto s1=&entities[25],s2=&entities[26];for(auto s:{s1,s2}){*s={};store(s,0,0);store(s,4,400+index(s));store(ev(s),0,intern("func_button"));allocate(s,0x400);store<unsigned char>(pd(s),0x180,1);
   KeyValue kv{const_cast<char*>("func_button"),const_cast<char*>("lockedby"),const_cast<char*>("fuse"),0};evidence_keyvalue(s,&kv);}
  assert(card_lock_name("inventoryitems/fuse.txt")=="fuse"&&card_locks_left("inventoryitems/fuse.txt")==2);
  store<unsigned char>(pd(s1),0x180,0);assert(card_locks_left("inventoryitems/fuse.txt")==1);   // UnlockDoor cleared m_isLocked
  store(s2,0,1);assert(card_locks_left("inventoryitems/fuse.txt")==0&&card_locks_left("inventoryitems/rope.txt")==0);   // the second socket removed by the map
  // v0.10.5 (review): a door the key opened is no lock left any more (inter_door m_sLockedBy +0x190, inter_door_coop +0x114).
  {std::ofstream(dir/"inventoryitems"/"key1.txt")<<"\"map_name\"\n{\n\tdata\t\"key1\"\n}\n";}
  auto d1=&entities[29],d2=&entities[30];for(auto [d,type,at]:{std::tuple{d1,"inter_door",0x190},std::tuple{d2,"inter_door_coop",0x114}}){*d={};store(d,0,0);store(d,4,400+index(d));store(ev(d),0,intern(type));allocate(d,0x400);store<int>(pd(d),at,intern("key1"));
   KeyValue kv{const_cast<char*>(type),const_cast<char*>("lockedby"),const_cast<char*>("key1"),0};evidence_keyvalue(d,&kv);}
  assert(card_locks_left("inventoryitems/key1.txt")==2);store<int>(pd(d1),0x190,0);assert(card_locks_left("inventoryitems/key1.txt")==1);store<int>(pd(d2),0x114,0);assert(card_locks_left("inventoryitems/key1.txt")==0);
  store(d1,0,1);store(d2,0,1);
  // 4. E on a key inside a door: the door the trace hit gives way to the key.
  auto door=&entities[27];*door={};store(door,0,0);store(door,4,427);store(ev(door),0,intern("func_door"));
  for(int k=0;k<3;++k){store(ev(door),0xc4+k*4,k==0?40.f:-40.f);store(ev(door),0xd0+k*4,k==0?48.f:80.f);}
  auto fuse=&entities[28];*fuse={};store(fuse,0,0);store(fuse,4,428);store(ev(fuse),0,intern("item_key"));store(ev(fuse),0x10c,2);store(ev(fuse),0x1d8,intern("inventoryitems/fuse.txt"));
  for(int k=0;k<3;++k){store(ev(fuse),0xc4+k*4,k==0?42.f:k==1?-4.f:58.f);store(ev(fuse),0xd0+k*4,k==0?46.f:k==1?4.f:66.f);}
  Trace t{};t.fraction=0.6f;t.hit=door;const float eye[3]{0,0,62},end[3]{64,0,62};
  pickupActor=p1;useTracePhase=true;use_trace_redirect(eye,end,p1,&t);assert(t.hit==fuse&&t.fraction>0.6f&&t.fraction<0.8f&&logged("USE player=1 takes inventoryitems/fuse.txt from inside func_door"));
  Trace w{};w.fraction=0.6f;w.hit=&entities[0];use_trace_redirect(eye,end,p1,&w);assert(w.hit==&entities[0]);   // the world: PlayerUse already looks around
  store(ev(fuse),0x118,0x80u);Trace hidden{};hidden.fraction=0.6f;hidden.hit=door;use_trace_redirect(eye,end,p1,&hidden);assert(hidden.hit==door);   // a carried key (no draw) is not taken
  useTracePhase=false;pickupActor=nullptr;
  // 5. The phone dies for everyone: the game's own cof_phonedisable again, with "the player" as each other player.
  carryDone[p1]=serial(p1);carryDone[p2]=serial(p2);store(pd(p1),0x1f14,0);store(pd(p2),0x1f14,0);used.clear();
  now(40.f);phone_frame();assert(used.empty());store(pd(p1),0x1f14,1);now(41.f);lines.clear();phone_frame();
  assert(std::count(used.begin(),used.end(),std::string("cof_phonedisable"))==1&&load<int>(pd(p2),0x1f14)==1&&logged("PHONE died for player=1: also for player=2"));
  store(pd(p1),0x1f14,0);now(42.f);phone_frame();now(43.f);phone_frame();assert(load<int>(pd(p2),0x1f14)==1&&std::count(used.begin(),used.end(),std::string("cof_phonedisable"))==1);   // a battery fixes one phone, nobody else's
  // Facing after a story teleport: the destination's yaw, not the moved player's old view.
  store(ev(p1),0x54,10.f);store(ev(p2),8,1500.f);lastAngles.clear();int failed=0;assert(story_gather(p1,160.f,failed,90.f)==1&&lastAngles=="0 90.00 0");
  store(ev(p2),8,1500.f);lastAngles.clear();assert(story_gather(p1,160.f,failed)==1&&lastAngles=="0 10.00 0");   // no destination (a scene's end): the leader's
  // sc_noteleports 1: nobody is gathered.
  cvars["sc_noteleports"]=1;hostOptions.next=-1;host_options_frame();assert(teleports_off());store(ev(p2),8,1500.f);assert(story_gather(p1,160.f,failed,90.f)==0&&load<float>(ev(p2),8)==1500.f);
  cvars["sc_noteleports"]=0;hostOptions.next=-1;host_options_frame();assert(!teleports_off());
  // Clip 5's loop: a player who arrives standing in the way back is not sent back until he has left it.
  auto back=&entities[29];*back={};store(back,0,0);store(back,4,429);store(ev(back),0,intern("trigger_changelevel"));
  now(50.f);loadWait.armed=true;assert(arrival_touch_blocked(back,p1));loadWait.armed=false;arrivalGrace[p1]=49.f;arrivalGrace[p2]=49.f;
  now(50.5f);assert(arrival_touch_blocked(back,p1));now(51.2f);assert(arrival_touch_blocked(back,p1));   // still standing in it
  assert(!arrival_touch_blocked(back,p2));                                                                     // he walked in later: it works
  now(53.f);lines.clear();assert(!arrival_touch_blocked(back,p1)&&logged("ARRIVAL player=1 left the exit he arrived in"));   // left and came back
  loadWait.armed=true;assert(arrival_touch_blocked(relay,p1));loadWait.armed=false;assert(!arrival_touch_blocked(relay,p1));   // any trigger waits for the load wait; a relay is no exit afterwards
  exitsArrivedIn.clear();arrivalGrace.clear();
  carryDone.clear();for(auto x:{zone,relay,head,tape,s1,door,fuse,back})store(x,0,1);}

 // --- v0.10.3 (docs/V0103_RELEASE.md): a door that changes the map waits for every living player (sc_doorwait 1).
 {nextFree=40;qol2_map_changed();coop_map_changed();player(1,60,0);player(2,1500,0);now(60.f);
  auto box=[&](Edict* e,float x0,float y0,float z0,float x1,float y1,float z1){store(ev(e),0xc4,x0);store(ev(e),0xc8,y0);store(ev(e),0xcc,z0);store(ev(e),0xd0,x1);store(ev(e),0xd4,y1);store(ev(e),0xd8,z1);};
  auto stand=[&](Edict* e,float x){store(ev(e),8,x);box(e,x-16,-16,0,x+16,16,72);};
  auto make=[&](int i,const char* type,const char* name,const char* target){auto e=&entities[i];*e={};store(e,0,0);store(e,4,600+i);store(ev(e),0,intern(type));if(*name)store(ev(e),0x1d0,intern(name));if(*target)store(ev(e),0x1cc,intern(target));return e;};
  stand(p1,60);stand(p2,1500);
  // The native co-op door's zone: the game waits while two players live; one alone (p2 down) is not kept waiting.
  auto zone=make(20,"trigger_coop_changelevel","","");door_ready_after_think(zone);assert(load<int>(ev(zone),0x248)==0);
  store(ev(p2),0x174,2);door_ready_after_think(zone);assert(load<int>(ev(zone),0x248)==1);store(ev(p2),0x174,0);store(ev(zone),0x248,0);
  store(ev(p2),0x264,1.f);assert(door_wait_players().size()==1);store(ev(p2),0x264,0.f);   // fuser4 set: not counted, as CountConnectedLivePlayers
  // A plain door whose exit lies in a trigger that changes the map.
  auto door=make(30,"inter_door","","exit_a");allocate(door,0x1b0);box(door,100,-24,0,101,24,96);
  auto exitA=make(31,"inter_door_exit","exit_a","");store(ev(exitA),8,300.f);store(ev(exitA),12,500.f);store(ev(exitA),16,0.f);
  auto zoneOut=make(32,"trigger_once","","go");box(zoneOut,260,460,0,340,540,130);make(33,"cof_changelevel","go","");
  auto other=make(34,"inter_door","","exit_b");allocate(other,0x1b0);box(other,100,-24,0,101,24,96);auto exitB=make(35,"inter_door_exit","exit_b","");store(ev(exitB),8,900.f);store(ev(exitB),12,900.f);
  auto ending=make(36,"inter_door","","endingcheck");allocate(ending,0x1b0);auto e3=make(37,"inter_door_exit","ending_exit3","");store(ev(e3),8,300.f);store(ev(e3),12,500.f);
  assert(door_leads_out(door)&&!door_leads_out(other)&&door_leads_out(ending));
  pickupActor=p1;useTracePhase=true;store(ev(p1),0x184,32);sent.clear();lines.clear();
  const float eye[3]{60,0,62},end[3]{124,0,62};
  Trace t{};t.fraction=0.6f;t.hit=door;door_wait_trace(eye,end,p1,&t);assert(t.hit==&entities[0]);   // E finds nothing there
  {const Sent* m=last_type(77);assert(m&&m->to==p1&&m->bytes.size()==1&&m->bytes[0]==2&&m->texts.size()==1&&m->texts[0]=="Please wait until everyone is ready!");}
  assert(logged("DOORS player=1 waits at the door to exit_a: 1 of 2 living player(s) there"));
  assert(door_wait_blocked(door,p1,false)&&count_type(77)==1);   // FindEntityInSphere skips it too, without a second message
  Trace o{};o.hit=other;door_wait_trace(eye,end,p1,&o);assert(o.hit==other);   // a door within the map: as before
  stand(p2,150);Trace ok{};ok.hit=door;door_wait_trace(eye,end,p1,&ok);assert(ok.hit==door&&!door_wait_blocked(door,p1,false));   // everyone at the door: it opens
  stand(p2,1500);assert(door_wait_blocked(door,p1,false));
  store(ev(p2),0x174,2);assert(!door_wait_blocked(door,p1,false));store(ev(p2),0x174,0);   // a downed player is not waited for
  store(pd(door),0x190,intern("key"));assert(!door_wait_blocked(door,p1,false));store(pd(door),0x190,0);   // locked: the game's message and key
  store<unsigned char>(pd(door),0x180,1);assert(!door_wait_blocked(door,p1,false));store<unsigned char>(pd(door),0x180,0);   // disabled
  store(pd(door),0x1a0,intern("door2"));assert(!door_wait_blocked(door,p1,false));store(pd(door),0x1a0,0);   // it unlocks another door
  store(ev(door),0x19c,p2);assert(!door_wait_blocked(door,p1,false));store(ev(door),0x19c,static_cast<Edict*>(nullptr));   // someone else is using it
  store(ev(p1),0x184,0);assert(!door_wait_blocked(door,p1,false));store(ev(p1),0x184,32);   // E not held
  useTracePhase=false;assert(!door_wait_blocked(door,p1,false));useTracePhase=true;   // not PlayerUse
  cvars["sc_doorwait"]=0;hostOptions.next=-1;lines.clear();host_options_frame();assert(!door_wait_blocked(door,p1,false)&&logged("DOORS sc_doorwait 0"));
  door_ready_after_think(zone);assert(load<int>(ev(zone),0x248)==1);   // v0.10.2: the co-op door opens for anyone
  cvars["sc_doorwait"]=1;hostOptions.next=-1;host_options_frame();
  useTracePhase=false;pickupActor=nullptr;store(ev(p1),0x184,0);
  for(int i:{20,30,31,32,33,34,35,36,37}){release(&entities[i]);store(&entities[i],0,1);}}

 // --- v0.10.4 (docs/V0104_RELEASE.md): Q drops one box of the held gun's ammo for a teammate.
 {nextFree=40;qol2_map_changed();coop_map_changed();player(1,0,0);player(2,200,0);now(70.f);store(globals,0x14,1.f);store(globals,0x94,200);
  auto gun=&entities[30];*gun={};store(gun,0,0);store(gun,4,630);store(ev(gun),0,intern("weapon_glock"));allocate(gun,0x200);store(pd(gun),0x1dc,2);
  store(pd(p1),0x252c,static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pd(gun))));store(pd(p1),0x2548,40);
  lines.clear();sent.clear();assert(qol2_client_command(p1,"sc_dropammo"));
  auto box=&entities[40];assert(nextFree==41&&!std::strcmp(classname(box),"ammo_glock")&&helpers[box]["origin"]=="28.0 0.0 36.0"&&helpers[box]["angles"]=="0 0 0");
  assert(load<int>(pd(p1),0x2548)==25&&logged("CLIENT1:You dropped 15 rounds.")&&logged("AMMO player=1 dropped 15 rounds (ammo_glock) at 28 0 36, 25 left"));
  {const Sent* m=last_type(23);assert(m&&m->to==p2&&!m->texts.empty()&&m->texts.back()=="Katz dropped ammo for you");}
  now(70.5f);qol2_client_command(p1,"sc_dropammo");assert(nextFree==41&&load<int>(pd(p1),0x2548)==25);   // once a second
  now(72.f);qol2_client_command(p1,"sc_dropammo");assert(nextFree==42&&load<int>(pd(p1),0x2548)==10);
  now(74.f);lines.clear();qol2_client_command(p1,"sc_dropammo");assert(nextFree==42&&load<int>(pd(p1),0x2548)==10&&logged("CLIENT1:Not enough spare ammo: a box is 15."));
  store(pd(p1),0x2548,40);store(ev(gun),0,intern("weapon_dualweapon"));now(76.f);lines.clear();qol2_client_command(p1,"sc_dropammo");assert(nextFree==42&&logged("CLIENT1:Hold one gun to drop its ammo."));
  store(ev(gun),0,intern("weapon_tmp"));now(78.f);lines.clear();qol2_client_command(p1,"sc_dropammo");assert(nextFree==42&&logged("CLIENT1:This ammo can't be dropped on this map."));   // no TMP box here: its model is not precached
  store(ev(gun),0,intern("weapon_glock"));store(globals,0x14,0.f);now(80.f);lines.clear();qol2_client_command(p1,"sc_dropammo");assert(nextFree==42&&logged("CLIENT1:This ammo can't be dropped on this map."));store(globals,0x14,1.f);
  store(ev(p2),0x174,2);store(ev(p2),0x164,0.f);store(p2,0,1);now(82.f);lines.clear();qol2_client_command(p1,"sc_dropammo");assert(nextFree==42&&logged("CLIENT1:Nobody to drop ammo for."));store(p2,0,0);
  store(pd(p1),0x252c,0u);now(84.f);lines.clear();qol2_client_command(p1,"sc_dropammo");assert(logged("CLIENT1:Hold a gun to drop its ammo."));
  store(globals,0x94,48);store(globals,0x14,0.f);for(int i:{30,40,41}){release(&entities[i]);store(&entities[i],0,1);}}

 // --- v0.10.6 (docs/V0106_RELEASE.md): the s4_stad <-> s4_subway1st1 bounce (tester log 2026-11-10).
 {nextFree=40;qol2_map_changed();coop_map_changed();player(1,0,0);player(2,200,0);now(90.f);
  // 1. A plain door moved player 2 into the old map's exit: CARRY reads both, the old map runs one more
  //    frame (StartFrame after SV_ReadPackets) with everyone in. The wait must still hold on the new map.
  lines.clear();load_wait_level_change(2);load_wait_frame();
  assert(!logged("LOADWAIT released"));   // v0.10.5: "LOADWAIT released (everyone is in), 0 player(s) were held"
  coop_map_changed();                      // ServerDeactivate of the old map
  allocations.at(p2).commands=false;now(1.f);lines.clear();load_wait_frame();
  assert(loadWait.armed&&logged("LOADWAIT s4_start: waiting for 2 player(s)")&&(load<unsigned>(ev(p1),0x1a8)&FlFrozen));   // the host is held on the new map
  allocations.at(p2).commands=true;lines.clear();load_wait_frame();assert(!loadWait.armed&&logged("LOADWAIT released (everyone is in), 1 player(s) were held")&&!(load<unsigned>(ev(p1),0x1a8)&FlFrozen));
  // 2. The transit room: both spawned in subway *79 (trigger_multiple, wait 2 -> cof_teleport teleportst11_2).
  //    The first touch carries its toucher; the trigger then sleeps 2 s, so the other stayed in the dark room
  //    facing *80, the way back. Now he goes through the same teleport with the first.
  auto box=[&](Edict* e,float x0,float y0,float z0,float x1,float y1,float z1){store(ev(e),0xc4,x0);store(ev(e),0xc8,y0);store(ev(e),0xcc,z0);store(ev(e),0xd0,x1);store(ev(e),0xd4,y1);store(ev(e),0xd8,z1);};
  auto stand=[&](Edict* e,float x,float y,float z){store(ev(e),8,x);store(ev(e),12,y);store(ev(e),16,z);box(e,x-16,y-16,z-36,x+16,y+16,z+36);};
  auto make=[&](int i,const char* type,const char* name,const char* target){auto e=&entities[i];*e={};store(e,0,0);store(e,4,650+i);store(ev(e),0,intern(type));if(*name)store(ev(e),0x1d0,intern(name));if(*target)store(ev(e),0x1cc,intern(target));return e;};
  auto t79=make(30,"trigger_multiple","","teleportst11_2");box(t79,-585,-574,-536,-503,-480,-403);
  auto tp=make(31,"cof_teleport","teleportst11_2","teleportst11_2ld");assert(find_next(nullptr,"targetname","teleportst11_2")==tp);
  auto dest=make(32,"info_teleport_destination","teleportst11_2ld","");store(ev(dest),8,-410.f);store(ev(dest),12,-152.f);store(ev(dest),16,-344.f);
  auto t80=make(33,"trigger_once","","sc_level_368");box(t80,-477,-574,-536,-395,-480,-403);make(34,"cof_changelevel","sc_level_368","");
  stand(p1,-552,-529,-491);stand(p2,-516,-529,-491);store(ev(dest),0x54,90.f);
  // v0.10.7 (F1): an exit beside the destination, as at the stad (the door and its trigger next to the arrival).
  auto t81=make(35,"trigger_once","","sc_level_368");box(t81,-470,-140,-400,-350,-40,-250);
  // CTriggerMultiple::MultiTouch (wait 2, then sleeps) and CCofTeleport::Use (puts its activator exactly on
  // its target, copies the target's yaw). The world for this block: floor under z -307 (standing on the
  // destination), and the players are solid to a hull trace that does not ignore monsters.
  static float wakeAt=0;wakeAt=0;
  struct Native {static void touch(Edict* t,Edict* o){if(std::strcmp(classname(t),"trigger_multiple")||load<float>(globals,0)<wakeAt)return;wakeAt=load<float>(globals,0)+2.f;Edict* x=find_next(nullptr,"targetname",str(load<int>(ev(t),0x1cc)));if(x)use(x,o);}
                 static void use(Edict* h,Edict* a){if(std::strcmp(classname(h),"cof_teleport")){use_(h,a);return;}
                  auto k=helpers.find(h);const std::string to=k!=helpers.end()&&k->second.count("target")?k->second["target"]:str(load<int>(ev(h),0x1cc));
                  Edict* d=find_next(nullptr,"targetname",to.c_str());if(!d)return;const float x=load<float>(ev(d),8),y=load<float>(ev(d),12),z=load<float>(ev(d),16)+37.f;
                  store(ev(a),8,x);store(ev(a),12,y);store(ev(a),16,z);store(ev(a),0x54,load<float>(ev(d),0x54));
                  store(ev(a),0xc4,x-16);store(ev(a),0xc8,y-16);store(ev(a),0xcc,z-36);store(ev(a),0xd0,x+16);store(ev(a),0xd4,y+16);store(ev(a),0xd8,z+36);}
                 static bool solid_at(const float* p,Edict* skip,bool players){if(p[2]<-307.5f)return true;if(!players)return false;
                  for(int i:{1,2}){Edict* e=&entities[i];if(e==skip)continue;bool in=true;for(int k=0;k<3;++k)if(std::fabs(p[k]-load<float>(ev(e),8+k*4))>=(k==2?72.f:32.f))in=false;if(in)return true;}return false;}
                 static void trace(const float* a,const float* b,int ignore,int,Edict* skip,Trace* t){*t={};const bool pl=ignore==0;if(solid_at(a,skip,pl)){t->startSolid=1;t->allSolid=solid_at(b,skip,pl);return;}t->fraction=1;
                  if(b[2]<a[2]){if(b[2]<-307.5f)t->fraction=(a[2]+307.5f)/(a[2]-b[2]);return;}
                  for(float s=0.f;s<=1.f;s+=0.02f){const float p[3]={a[0]+(b[0]-a[0])*s,a[1]+(b[1]-a[1])*s,a[2]};if(solid_at(p,skip,pl)){t->fraction=s;return;}}}};
  void* touchBefore=original[4];void* useBefore=original[3];void* hullBefore=engine[34];original[4]=reinterpret_cast<void*>(&Native::touch);original[3]=reinterpret_cast<void*>(&Native::use);engine[34]=reinterpret_cast<void*>(&Native::trace);
  now(5.f);lines.clear();dispatch_touch(t79,p1);
  assert(std::fabs(load<float>(ev(p1),8)+410.f)<1.f&&std::fabs(load<float>(ev(p1),12)+152.f)<1.f);   // the first player is carried into the subway
  // v0.10.5: player 2 stays at -516 in the dark room; v0.10.6: player 2 lands inside player 1 at -410 -152.
  {const float dx=load<float>(ev(p2),8)+410.f,dy=load<float>(ev(p2),12)+152.f,y=load<float>(ev(p2),12);
   assert(dx*dx+dy*dy>=32.f*32.f&&dx*dx+dy*dy<100.f*100.f);                 // beside him, not in him
   assert(y+24.f<-140.f);                                                      // not inside the exit beside the destination
   assert(lastAngles=="0 90.00 0");                                            // the teleport's yaw is kept
   assert(logged("TRANSIT player=2 carried by teleportst11_2 with player=1 (he stood in the same trigger), beside him"));}
  // Collision off (host option): no overlap to undo, both stand on the destination as the teleport puts them.
  sessionOptions.have=true;sessionOptions.collision=0;stand(p1,-552,-529,-491);stand(p2,-516,-529,-491);now(13.f);lines.clear();dispatch_touch(t79,p1);
  assert(std::fabs(load<float>(ev(p2),8)+410.f)<1.f&&std::fabs(load<float>(ev(p2),12)+152.f)<1.f&&!logged("beside him"));sessionOptions=SessionOptions{};
  // Not for a trigger that leads out, nor for a player outside the trigger.
  stand(p1,-552,-529,-491);stand(p2,-200,-529,-491);now(17.f);dispatch_touch(t79,p1);assert(std::fabs(load<float>(ev(p2),8)+200.f)<1.f);
  original[4]=touchBefore;original[3]=useBefore;engine[34]=hullBefore;exitsArrivedIn.clear();arrivalGrace.clear();
  for(int i:{30,31,32,33,34,35}){release(&entities[i]);store(&entities[i],0,1);}}

 // --- v0.10.7 (F4): a second ChangeLevel in the same frame. The engine runs only the first on a map
 //     (decomp pr_cmds.c PF_changelevel_I, last_spawncount); the adapter's bookkeeping must do the same.
 {nextFree=40;qol2_map_changed();coop_map_changed();engine[6]=reinterpret_cast<void*>(&changelevel_);player(1,0,0);player(2,200,0);
  const int mapBefore=load<int>(globals,0x0c);store(globals,0x0c,intern("s4_buscity_e0"));now(30.f);
  auto make=[&](int i,const char* type,const char* name,const char* target){auto e=&entities[i];*e={};store(e,0,0);store(e,4,700+i);store(ev(e),0,intern(type));if(*name)store(ev(e),0x1d0,intern(name));if(*target)store(ev(e),0x1cc,intern(target));
   store(ev(e),0xc4,-100.f);store(ev(e),0xc8,-100.f);store(ev(e),0xcc,0.f);store(ev(e),0xd0,400.f);store(ev(e),0xd4,100.f);store(ev(e),0xd8,100.f);return e;};
  auto story=make(36,"trigger_once","","storything");make(37,"multi_manager","storything","");
  static int storyTouches=0;storyTouches=0;struct Native {static void touch(Edict* t,Edict*){if(!std::strcmp(classname(t),"trigger_once"))++storyTouches;}};
  void* touchBefore=original[4];original[4]=reinterpret_cast<void*>(&Native::touch);
  arrivalGrace[p1]=1.f;arrivalGrace[p2]=1.f;checkpointMapTime=0.f;
  lines.clear();change_level(const_cast<char*>("s4_city_e1"),const_cast<char*>("landbc"));   // player 1's exit
  change_level(const_cast<char*>("s4_park_e0"),const_cast<char*>("lm"));                    // player 2's move, same frame
  assert(logged("CARRY level change to s4_city_e1")&&!logged("CARRY level change to s4_park_e0:")&&logged("CARRY level change to s4_park_e0 ignored"));
  assert(pendingArrival.a&&!std::strcmp(pendingArrival.a->to,"s4_city_e1"));   // v0.10.6: reset for s4_park_e0, a map the engine never loads
  dispatch_touch(story,p2);assert(storyTouches==0);                            // v0.10.6: the story trigger fires on a map that is about to end
  now(31.5f);dispatch_touch(story,p2);assert(storyTouches==1);                 // a change the engine never ran does not shut the triggers for good
  coop_map_changed();store(globals,0x0c,intern("s4_city_e1"));now(1.f);lines.clear();
  change_level(const_cast<char*>("s4_buscity_e1"),const_cast<char*>("landbc"));assert(logged("CARRY level change to s4_buscity_e1:"));   // the next map counts its own first change
  original[4]=touchBefore;pendingArrival={};loadWait={};arrivalGrace.clear();exitsArrivedIn.clear();coop_map_changed();store(globals,0x0c,mapBefore);
  for(int i:{36,37}){release(&entities[i]);store(&entities[i],0,1);}}

 // --- v0.10.8 (Katz): respawn 30 s after going down, the native "(lose weapons)" notice held off, our notice instead,
 //     cleared once the player is up; the respawn gets his items back (FallBack down entry, coop-runtime.hpp).
 {nextFree=40;qol2_map_changed();player(1,0,0);player(2,200,0);fallBacks.clear();now(100.f);sent.clear();lines.clear();
  auto last=[&](Edict* to){for(auto it=sent.rbegin();it!=sent.rend();++it)if(it->type==77&&it->to==to)return it->texts.empty()?std::string("?"):it->texts[0];return std::string("none");};
  auto p=pd(p2);store(ev(p2),0x174,2);store(ev(p2),0x164,0.f);store(p,PlayerRespawnDelay,160.f);store(p,PlayerDeadNotify,160.f);
  qol2_player_frame(p2);
  assert(load<float>(p,PlayerRespawnDelay)==130.f&&load<float>(p,PlayerDeadNotify)>=160.f&&logged("DOWN player=2: respawn unlocks in 30 s, items kept"));
  assert(last(p2)=="You can respawn in 30 s, or wait to be revived."&&fallBacks.count(p2)&&fallBacks[p2].down);   // v0.10.7: 60 s, "(lose weapons)"
  now(101.f);sent.clear();qol2_player_frame(p2);assert(last(p2)=="none");                                         // not every frame
  now(125.f);qol2_player_frame(p2);assert(last(p2)=="You can respawn in 5 s, or wait to be revived.");
  now(131.f);qol2_player_frame(p2);assert(last(p2)=="Press jump to respawn (you keep your items), or wait to be revived.");
  store(p,PlayerDeadNotify,100.f);now(132.f);qol2_player_frame(p2);assert(load<float>(p,PlayerDeadNotify)>=180.f);   // the native notice stays off
  // Hardcore with a teammate alive: no countdown, no respawn.
  hostOptions.norespawn=true;now(150.f);qol2_player_frame(p2);assert(last(p2)=="Wait for a teammate to revive you (hardcore: no respawn)."&&load<float>(p,PlayerRespawnDelay)>=200.f);hostOptions.norespawn=false;
  // Up again: the notice goes.
  store(ev(p2),0x174,0);store(ev(p2),0x164,100.f);sent.clear();lines.clear();now(151.f);qol2_player_frame(p2);
  assert(last(p2)==""&&logged("DOWN player=2 up again (respawned): notice cleared"));
  now(152.f);sent.clear();qol2_player_frame(p2);assert(last(p2)=="none");                                         // once
  fallBacks.clear();qol2_map_changed();}

 // --- v0.10.8 (Katz): monster hitboxes. A living monster's abs box covers its sequence box (turned with its yaw), so
 //     parts outside its move hull can be hit; each hitbox of its model grows 12% (at least 2 units), once.
 {static std::vector<unsigned char> mdl;mdl.assign(0x400,0);std::memcpy(mdl.data(),"IDST",4);std::strcpy(reinterpret_cast<char*>(mdl.data()+8),"models/crawler.mdl");
  store(mdl.data(),0x9c,1);store(mdl.data(),0xa0,0x100);store(mdl.data(),0xa4,1);store(mdl.data(),0xa8,0x200);
  for(int k=0;k<3;++k){store(mdl.data(),0x108+k*4,k==2?0.f:-10.f);store(mdl.data(),0x114+k*4,k==2?20.f:10.f);}   // hitbox -10 -10 0 .. 10 10 20
  const float smin[3]={-40,-12,0},smax[3]={40,12,24};for(int k=0;k<3;++k){store(mdl.data(),0x260+k*4,smin[k]);store(mdl.data(),0x26c+k*4,smax[k]);}
  struct M{static void* get(Edict*){return mdl.data();}};void* before=engine[74];engine[74]=reinterpret_cast<void*>(&M::get);
  auto m=monster(21,"monster_crawler",50.f);store(ev(m),8,100.f);store(ev(m),12,0.f);store(ev(m),16,36.f);store(ev(m),0x54,90.f);store(ev(m),0x10c,3);store(ev(m),0x12c,0);
  auto hull=[&](){for(int k=0;k<3;++k){store(ev(m),0xc4+k*4,load<float>(ev(m),8+k*4)-17.f);store(ev(m),0xd0+k*4,load<float>(ev(m),8+k*4)+17.f);}};
  hull();lines.clear();monster_abs_box(m);
  assert(std::fabs(load<float>(mdl.data(),0x108)+12.4f)<0.01f&&std::fabs(load<float>(mdl.data(),0x11c)-22.4f)<0.01f&&logged("HITBOX 1 hitbox(es) of models/crawler.mdl grown"));
  // Yaw 90: the sequence's 80 units along x lie along y. Hull 17 each way; covered: y -40..40 (+9.6 +1), x -12..12 kept at the hull's 17.
  assert(std::fabs(load<float>(ev(m),0xc8)+50.6f)<0.01f&&std::fabs(load<float>(ev(m),0xd4)-50.6f)<0.01f);
  assert(std::fabs(load<float>(ev(m),0xc4)-83.f)<0.01f&&std::fabs(load<float>(ev(m),0xd0)-117.f)<0.01f);   // never smaller than the game's box
  hull();lines.clear();monster_abs_box(m);assert(std::fabs(load<float>(mdl.data(),0x108)+12.4f)<0.01f&&!logged("HITBOX"));   // once per model
  hull();store(ev(m),0x174,2);monster_abs_box(m);assert(std::fabs(load<float>(ev(m),0xc8)+17.f)<0.01f);store(ev(m),0x174,0);   // a dead one: as the game makes it
  hull();store(ev(m),0x1a8,0x28u);monster_abs_box(m);assert(std::fabs(load<float>(ev(m),0xc8)+17.f)<0.01f);                   // a player: never
  engine[74]=before;store(m,0,1);}

 // --- v0.10.9 (Katz): sc_loseitems (off by default): respawn unlocks after 60 s and the items are lost; off, 30 s and kept.
 //     A respawned player goes beside the nearest free partner, a revived one stays where he got up. A player in a
 //     spawn room whose one-shot trigger is gone goes beside a free partner after 2 s, else through the room's teleport.
 {nextFree=40;qol2_map_changed();coop_map_changed();const int mapBefore=load<int>(globals,0x0c);store(globals,0x0c,intern("s4_city_e1"));
  player(1,0,0);player(2,200,0);fallBacks.clear();now(200.f);sent.clear();lines.clear();
  auto last=[&](Edict* to){for(auto it=sent.rbegin();it!=sent.rend();++it)if(it->type==77&&it->to==to)return it->texts.empty()?std::string("?"):it->texts[0];return std::string("none");};
  assert(cvars.count("sc_loseitems")&&cvars["sc_loseitems"]==0.f);hostOptions.next=-1;host_options_frame();assert(!lose_items_on());   // off by default
  cvars["sc_loseitems"]=1;hostOptions.next=-1;host_options_frame();assert(lose_items_on());
  auto p=pd(p2);store(ev(p2),0x174,2);store(ev(p2),0x164,0.f);store(p,PlayerRespawnDelay,260.f);store(p,PlayerDeadNotify,260.f);
  qol2_player_frame(p2);
  assert(load<float>(p,PlayerRespawnDelay)==260.f&&logged("DOWN player=2: respawn unlocks in 60 s, items lost (sc_loseitems 1)")&&last(p2)=="You can respawn in 60 s, or wait to be revived.");
  now(261.f);qol2_player_frame(p2);assert(last(p2)=="Press jump to respawn (you lose your items), or wait to be revived.");
  // He respawns at the map's spawn, far away, with nothing (the fixture player carries nothing): nothing is put back, and
  // half a second later he is moved beside player 1 (the fixture records the teleport, it does not move him).
  store(ev(p2),0x174,0);store(ev(p2),0x164,100.f);store(ev(p2),8,-1500.f);store(ev(p2),12,0.f);lines.clear();used.clear();
  now(262.f);qol2_player_frame(p2);fall_frame(p2);assert(!logged("RESPAWN player=2"));
  now(262.6f);fall_frame(p2);assert(logged("RESPAWN player=2 back: items lost (sc_loseitems 1)")&&logged("RESPAWN player=2 moved beside a partner")&&used==std::vector<std::string>{"cof_teleport"}&&!fallBacks.count(p2));
  // Revived (the get-up mode seen while down): he stays where he got up.
  cvars["sc_loseitems"]=0;hostOptions.next=-1;host_options_frame();
  store(ev(p2),0x174,2);store(ev(p2),0x164,0.f);store(ev(p2),8,-1500.f);store(p,PlayerRespawnDelay,330.f);now(300.f);qol2_player_frame(p2);
  assert(logged("respawn unlocks in 30 s, items kept")&&load<float>(p,PlayerRespawnDelay)==330.f);
  store(ev(p2),PlayerMode,3.f);now(301.f);qol2_player_frame(p2);assert(fallBacks[p2].revived);
  store(ev(p2),0x174,0);store(ev(p2),0x164,100.f);lines.clear();used.clear();now(302.f);fall_frame(p2);qol2_player_frame(p2);now(308.f);fall_frame(p2);
  assert(logged("RESPAWN player=2 back:")&&!logged("RESPAWN player=2 moved")&&used.empty()&&!fallBacks.count(p2)&&logged("up again (revived)"));
  // Nobody free (player 1 held by a scene: FL_FROZEN): he waits up to 30 s, then is left.
  store(ev(p2),0x174,2);store(ev(p2),0x164,0.f);now(400.f);qol2_player_frame(p2);store(ev(p2),0x174,0);store(ev(p2),0x164,100.f);
  store(ev(p1),0x1a8,load<unsigned>(ev(p1),0x1a8)|0x1000u);assert(!free_partner(p1));lines.clear();
  now(401.f);fall_frame(p2);now(407.f);fall_frame(p2);assert(fallBacks.count(p2)&&!logged("RESPAWN player=2 moved"));
  now(432.f);fall_frame(p2);assert(logged("RESPAWN player=2 left at the map's spawn: no free partner within 30 s")&&!fallBacks.count(p2));
  store(ev(p1),0x1a8,load<unsigned>(ev(p1),0x1a8)&~0x1000u);assert(free_partner(p1));

  // Spawn room: s4_subway2st1_e2 trigger *40. Present: nothing; gone: a mark, then beside player 1 after 2 s.
  store(globals,0x0c,intern("s4_subway2st1_e2"));coop_map_changed();carryDone[p2]=serial(p2);
  auto room=[&](Edict* e){const float at[3]={-461.f,1135.f,-1064.f};for(int k=0;k<3;++k){store(ev(e),8+k*4,at[k]);store(ev(e),0xc4+k*4,at[k]-(k==2?36.f:16.f));store(ev(e),0xd0+k*4,at[k]+(k==2?36.f:16.f));}};
  auto trigger=created(intern("trigger_once"));store(ev(trigger),0x370,intern("*40"));
  room(p2);lines.clear();used.clear();now(500.f);spawn_box_frame(p2);now(503.f);spawn_box_frame(p2);assert(!logged("BOX")&&!spawn_boxed(p2));
  store(trigger,0,1);assert(spawn_boxed(p2));now(504.f);spawn_box_frame(p2);now(505.f);spawn_box_frame(p2);assert(!logged("BOX"));
  now(506.1f);spawn_box_frame(p2);assert(logged("BOX player=2 in the spawn room of s4_subway2st1_e2 (trigger *40 used): moved beside a partner")&&used==std::vector<std::string>{"cof_teleport"});
  // Both in it: neither is a free partner for the other; the room's own teleport sends him on.
  auto tele=created(intern("cof_teleport"));store(ev(tele),0x1d0,intern("2teleportion"));
  room(p1);room(p2);store(ev(p2),8,-470.f);store(ev(p2),0xc4,-486.f);store(ev(p2),0xd0,-454.f);assert(!free_partner(p1));used.clear();lines.clear();
  now(600.f);spawn_box_frame(p2);now(602.1f);spawn_box_frame(p2);assert(logged("sent on by the room's teleport")&&!used.empty()&&used.back()=="cof_teleport");
  // K and stuck never pick a partner in a spawn room or a scene.
  assert(rescue_partner(p2)==nullptr);
  // Missing co-op spawn (Katz 2026-11-29, a third player): s4_start has spawns 1 and 2 only; the game puts player 3 on
  // its info_player_start (the dark room). Once his game is in, he goes beside spawn 1; player 2 on the same spot stays.
  {store(tele,0,1);nextFree=40;store(globals,0x0c,intern("s4_start"));coop_map_changed();camera_reset();
   auto start=created(intern("info_player_start"));store(ev(start),8,639.f);store(ev(start),12,-2953.f);store(ev(start),16,35.f);
   auto s1=created(intern("cof_coop_spawn1"));store(ev(s1),8,0.f);store(ev(s1),12,300.f);store(ev(s1),16,35.f);
   auto s2=created(intern("cof_coop_spawn2"));store(ev(s2),8,40.f);store(ev(s2),12,300.f);store(ev(s2),16,35.f);
   player(3,639.f,-2953.f);auto p3=&entities[3];store(ev(p2),8,639.f);store(ev(p2),12,-2953.f);store(ev(p2),16,36.f);
   used.clear();lines.clear();now(700.f);spawn_slot_frame(p3);assert(used.empty());                  // still loading: nothing
   command_seen(p3);command_seen(p2);spawn_slot_frame(p2);assert(used.empty());                         // spawn 2 exists: his own
   spawn_slot_frame(p3);assert(used==std::vector<std::string>{"cof_teleport"}&&logged("SPAWN player=3: s4_start has no cof_coop_spawn3; moved beside cof_coop_spawn1"));
   spawn_slot_frame(p3);assert(used.size()==1);                                                         // once a second at most
   for(auto x:{start,s1,s2,p3})store(x,0,1);camera_reset();}
  store(tele,0,1);store(globals,0x0c,mapBefore);coop_map_changed();fallBacks.clear();qol2_map_changed();cvars["sc_loseitems"]=0;hostOptions.next=-1;host_options_frame();}

 std::puts("PASS v0.10 fixture: options, hardcore, scaling, dodge, ping, scare removed (v0.10.8), run timer, black and white, outline, hunted, bosses");
 std::puts("PASS v0.10.2 fixture: co-op doors without the wait (sc_doorwait 0), ownerless touches, unblocking pickup copies, key inside a door, fuse sockets, phone for everyone, story facing, no teleports, arrival loop");
 std::puts("PASS v0.10.3 fixture: doors that change the map wait for every living player (co-op zones and plain doors, the ending door), sc_doorwait 0 as v0.10.2");
 std::puts("PASS v0.10.4 fixture: Q drops one box of the held gun's ammo (from the reserve, in front, precached boxes only, once a second, not alone or dual wielding)");
 std::puts("PASS v0.10.6 fixture: the load wait holds on the new map only (not released by the old map's last frame); every player in a transit trigger_multiple goes through its cof_teleport with the first");
 std::puts("PASS v0.10.7 fixture: transit-carried players land beside the first one, outside exits (not on him); a second ChangeLevel in one frame keeps the first change and shuts player triggers for 1 s");
 std::puts("PASS v0.10.8 fixture: respawn unlocks 30 s after going down (countdown, the native lose-weapons notice held off, hardcore unchanged, cleared once up); monster abs boxes cover their sequence box and hitboxes grow once per model");
 std::puts("PASS v0.10.9 fixture: sc_loseitems (off: 30 s and items kept; on: 60 s and lost); a respawned player goes beside a free partner, a revived one stays; a player in a used spawn room goes beside a free partner or through the room teleport; a player whose slot has no co-op spawn on the map goes beside spawn 1-3 once his game is in");
 return 0;
}
