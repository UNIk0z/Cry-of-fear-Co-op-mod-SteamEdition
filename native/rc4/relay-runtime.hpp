// Included in adapter.cpp after downpour-runtime.hpp. The Steam relay in the game (v0.12.0): relay.hpp is the core
// (adapted from CoFLink by Mhdshehri, MIT; the credits are there). This file binds it to the Steam client the game
// already runs, runs it on its own thread, opens the host's lobby when he hosts and connects a friend's game when his
// link is up.
//
// The Steam client: Cry of Fear's steam_api.dll is from 2013 (SteamClient012, no networking messages), but it is only
// the doorway: its SteamClient() is the running Steam client's ISteamClient012, whose GetISteamGenericInterface
// (slot 12) hands out the client's current interfaces by version. The classes below declare those interfaces' slots
// in the order of the Steamworks SDK 1.57 headers (isteamclient.h, isteamuser.h, isteamfriends.h, isteammatchmaking.h,
// isteamutils.h, isteamnetworkingmessages.h, isteamnetworkingutils.h); the slots the relay never calls are pads.
// SteamId has a constructor like CSteamID, so MSVC passes and returns it the way the client's own build does.
// Struct layouts are Windows' (VALVE_CALLBACK_PACK_LARGE, pack 8; SteamNetworkingIdentity pack 1, 136 bytes): a
// message's data at +0, size +4, sender identity +12 (CoFLink found +12 between two real accounts), m_pfnRelease +180.
namespace steamabi {
struct SteamId {std::uint64_t value;SteamId():value(0){}SteamId(std::uint64_t v):value(v){}};
#pragma pack(push,1)
struct Identity {int type=16,size=8;std::uint64_t id=0;std::uint32_t reserved[30]{};};   // k_ESteamNetworkingIdentityType_SteamID
#pragma pack(pop)
static_assert(sizeof(Identity)==136,"SteamNetworkingIdentity");
struct FriendGameInfo {std::uint64_t game;std::uint32_t ip;std::uint16_t port,queryPort;std::uint64_t lobby;};
static_assert(sizeof(FriendGameInfo)==24&&offsetof(FriendGameInfo,lobby)==16,"FriendGameInfo_t");
struct LobbyCreated {int result;std::uint64_t lobby;};   // callback 513
static_assert(sizeof(LobbyCreated)==16&&offsetof(LobbyCreated,lobby)==8,"LobbyCreated_t");
struct LobbyEnter {std::uint64_t lobby;std::uint32_t permissions;bool locked;std::uint32_t response;};   // callback 504; response 1 = success
struct RelayStatus {int avail=0,pinging=0,config=0,anyRelay=0;char debug[256]{};};   // SteamRelayNetworkStatus_t (isteamnetworkingutils.h)
static_assert(sizeof(RelayStatus)==272&&offsetof(RelayStatus,anyRelay)==12,"SteamRelayNetworkStatus_t");
static_assert(sizeof(LobbyEnter)==24&&offsetof(LobbyEnter,response)==16,"LobbyEnter_t");
#define SC_PAD(n) virtual void pad##n()=0;
class Client012 {public:
 SC_PAD(0)SC_PAD(1)SC_PAD(2)SC_PAD(3)SC_PAD(4)
 virtual void* GetISteamUser(int user,int pipe,const char* version)=0;                       // 5
 SC_PAD(6)SC_PAD(7)
 virtual void* GetISteamFriends(int user,int pipe,const char* version)=0;                    // 8
 virtual void* GetISteamUtils(int pipe,const char* version)=0;                               // 9
 virtual void* GetISteamMatchmaking(int user,int pipe,const char* version)=0;                // 10
 SC_PAD(11)
 virtual void* GetISteamGenericInterface(int user,int pipe,const char* version)=0;           // 12
};
class User023 {public: SC_PAD(0)SC_PAD(1) virtual SteamId GetSteamID()=0;};                     // 2
class Friends017 {public:
 SC_PAD(0)SC_PAD(1)SC_PAD(2)
 virtual int GetFriendCount(int flags)=0;                                                    // 3
 virtual SteamId GetFriendByIndex(int index,int flags)=0;                                    // 4
 SC_PAD(5)SC_PAD(6)
 virtual const char* GetFriendPersonaName(SteamId id)=0;                                     // 7
 virtual bool GetFriendGamePlayed(SteamId id,FriendGameInfo* info)=0;                        // 8
 SC_PAD(9)SC_PAD(10)SC_PAD(11)SC_PAD(12)SC_PAD(13)SC_PAD(14)SC_PAD(15)SC_PAD(16)
 virtual bool HasFriend(SteamId id,int flags)=0;                                             // 17
};
class Matchmaking009 {public:
 SC_PAD(0)SC_PAD(1)SC_PAD(2)SC_PAD(3)SC_PAD(4)SC_PAD(5)SC_PAD(6)SC_PAD(7)SC_PAD(8)SC_PAD(9)SC_PAD(10)SC_PAD(11)SC_PAD(12)
 virtual std::uint64_t CreateLobby(int type,int maxMembers)=0;                               // 13
 virtual std::uint64_t JoinLobby(SteamId lobby)=0;                                           // 14
 virtual void LeaveLobby(SteamId lobby)=0;                                                   // 15
 SC_PAD(16)
 virtual int GetNumLobbyMembers(SteamId lobby)=0;                                            // 17
 virtual SteamId GetLobbyMemberByIndex(SteamId lobby,int index)=0;                           // 18
 virtual const char* GetLobbyData(SteamId lobby,const char* key)=0;                          // 19
 virtual bool SetLobbyData(SteamId lobby,const char* key,const char* value)=0;               // 20
 SC_PAD(21)SC_PAD(22)SC_PAD(23)SC_PAD(24)SC_PAD(25)SC_PAD(26)SC_PAD(27)
 virtual bool RequestLobbyData(SteamId lobby)=0;                                             // 28
 SC_PAD(29)SC_PAD(30)SC_PAD(31)SC_PAD(32)SC_PAD(33)SC_PAD(34)
 virtual SteamId GetLobbyOwner(SteamId lobby)=0;                                             // 35
};
class Utils010 {public:
 SC_PAD(0)SC_PAD(1)SC_PAD(2)SC_PAD(3)SC_PAD(4)SC_PAD(5)SC_PAD(6)SC_PAD(7)SC_PAD(8)SC_PAD(9)SC_PAD(10)
 virtual bool IsAPICallCompleted(std::uint64_t call,bool* failed)=0;                         // 11
 SC_PAD(12)
 virtual bool GetAPICallResult(std::uint64_t call,void* out,int size,int callback,bool* failed)=0;   // 13
 virtual void RunFrame()=0;                                                                  // 14 (STEAM_PRIVATE_API; what SteamAPI_RunCallbacks calls)
};
class NetMessages002 {public:
 virtual int SendMessageToUser(const Identity& to,const void* data,std::uint32_t size,int flags,int channel)=0;   // 0
 virtual int ReceiveMessagesOnChannel(int channel,void** out,int max)=0;                     // 1
 virtual bool AcceptSessionWithUser(const Identity& from)=0;                                 // 2
 virtual bool CloseSessionWithUser(const Identity& peer)=0;                                  // 3
 virtual bool CloseChannelWithUser(const Identity& peer,int channel)=0;                      // 4
 virtual int GetSessionConnectionInfo(const Identity& peer,void* info,void* status)=0;        // 5 (ESteamNetworkingConnectionState)
};
class NetUtils004 {public:
 SC_PAD(0)
 virtual int GetRelayNetworkStatus(RelayStatus* details)=0;                                   // 1 (ESteamNetworkingAvailability)
 SC_PAD(2)SC_PAD(3)SC_PAD(4)SC_PAD(5)SC_PAD(6)
 virtual bool CheckPingDataUpToDate(float maxAge)=0;                                        // 7 (InitRelayNetworkAccess calls it with 1e10)
 SC_PAD(8)SC_PAD(9)SC_PAD(10)SC_PAD(11)SC_PAD(12)SC_PAD(13)SC_PAD(14)SC_PAD(15)
 virtual bool SetConfigValue(int value,int scope,std::intptr_t object,int type,const void* argument)=0;   // 16
};
#undef SC_PAD
}  // namespace steamabi

// v0.12.8 (Katz 2026-12-20: "steam friends in the join simons game doesnt appear on linux"). Under Proton the Steam client
// is its lsteamclient, which hands out only the versions it was built with and nothing for any other: Proton 8 and later
// have SteamUser023, Proton 7.0 ends at SteamUser021 (lsteamclient/win_constructors_table.dat of each branch). There the
// relay was off without a word, and Join opened the IP box instead of the friends page. GetSteamID, the one method used,
// is slot 2 in all three. The other interfaces asked for are in every Proton from 7.0 on, with the same slots.
inline steamabi::User023* steam_user_interface(steamabi::Client012* c,int user,int pipe){
 for(const char* v:{"SteamUser023","SteamUser022","SteamUser021"})if(void* u=c->GetISteamUser(user,pipe,v))return static_cast<steamabi::User023*>(u);
 return nullptr;
}
// Wine's own version (Proton), or "" on Windows.
std::string wine_version(){
 HMODULE nt=GetModuleHandleW(L"ntdll.dll");auto f=nt?reinterpret_cast<const char*(__cdecl*)()>(GetProcAddress(nt,"wine_get_version")):nullptr;
 const char* v=f?f():nullptr;return v?std::string(v).substr(0,32):std::string{};
}

constexpr const char* CoopVersion="v0.14.2";
constexpr std::uint32_t CofAppId=223710;
constexpr int FriendFlagImmediate=4,LobbyFriendsOnly=1,SendUnreliableNoNagle=1,SendReliable=8,SendAutoRestart=32;
cvar_t friendsCvar{const_cast<char*>("sc_friends"),const_cast<char*>("1"),0,1.f,nullptr};   // host option: Steam friends join through the relay (sv_lan 1)

class SteamClientRelay : public steamrelay::RelaySteam {
public:
 bool bind(std::string& why){
  HMODULE api=GetModuleHandleW(L"steam_api.dll");if(!api||!module_pinned(api,SteamApiPin)){why="steam_api.dll missing or a different build";return false;}
  auto client=reinterpret_cast<steamabi::Client012*(__cdecl*)()>(GetProcAddress(api,"SteamClient"));
  auto userHandle=reinterpret_cast<int(__cdecl*)()>(GetProcAddress(api,"SteamAPI_GetHSteamUser"));auto pipeHandle=reinterpret_cast<int(__cdecl*)()>(GetProcAddress(api,"SteamAPI_GetHSteamPipe"));
  if(!client||!userHandle||!pipeHandle){why="steam_api.dll has no SteamClient";return false;}
  auto c=client();const int user=userHandle(),pipe=pipeHandle();if(!c||!user||!pipe){why="Steam is not running for this game";return false;}
  pipe_=pipeHandle;
  user_=steam_user_interface(c,user,pipe);friends_=static_cast<steamabi::Friends017*>(c->GetISteamFriends(user,pipe,"SteamFriends017"));
  utils_=static_cast<steamabi::Utils010*>(c->GetISteamUtils(pipe,"SteamUtils010"));mm_=static_cast<steamabi::Matchmaking009*>(c->GetISteamMatchmaking(user,pipe,"SteamMatchMaking009"));
  net_=static_cast<steamabi::NetMessages002*>(c->GetISteamGenericInterface(user,pipe,"SteamNetworkingMessages002"));netUtils_=static_cast<steamabi::NetUtils004*>(c->GetISteamGenericInterface(user,pipe,"SteamNetworkingUtils004"));
  if(!user_||!friends_||!utils_||!mm_||!net_||!netUtils_){
   why=std::string("the Steam client has no ")+(!user_?"SteamUser021-023":!friends_?"SteamFriends017":!utils_?"SteamUtils010":!mm_?"SteamMatchMaking009":!net_?"SteamNetworkingMessages002":"SteamNetworkingUtils004");
   const auto wine=wine_version();if(!wine.empty())why+=" (Wine "+wine+": use Proton 7 or newer)";return false;}
  const int zero=0;iceOff=netUtils_->SetConfigValue(104,1,0,1,&zero);   // k_ESteamNetworkingConfig_P2P_Transport_ICE_Enable, global, int32 0: relay only, no IP shared
  // v0.12.3: as CoFLink: a 16 MB send buffer and 256 KB/s to 2 MB/s send rates (SendBufferSize 9, SendRateMin 10,
  // SendRateMax 11), so a burst of game packets is not dropped.
  const int buffer=16*1024*1024,rateMin=256*1024,rateMax=2*1024*1024;netUtils_->SetConfigValue(9,1,0,1,&buffer);netUtils_->SetConfigValue(10,1,0,1,&rateMin);netUtils_->SetConfigValue(11,1,0,1,&rateMax);
  netUtils_->CheckPingDataUpToDate(1e10f);                      // InitRelayNetworkAccess
  me_=user_->GetSteamID().value;if(!me_){why="not logged on to Steam";return false;}
  return true;
 }
 // False once the game has shut Steam down (SteamAPI_Shutdown clears the pipe): the relay thread stops calling it.
 bool alive() const {return pipe_&&pipe_()!=0;}
 std::uint64_t me() override {return me_;}
 bool send(std::uint64_t to,const void* data,int size,bool reliable,int channel) override {
  steamabi::Identity id;id.id=to;const int r=net_->SendMessageToUser(id,data,static_cast<std::uint32_t>(size),(reliable?SendReliable:SendUnreliableNoNagle)|SendAutoRestart,channel);
  if(r!=1)lastSendError_=r;return r==1;
 }
 // v0.12.1 (Katz 2026-12-08, "stuck on joining"): the relay network's availability (100 = online), the session's state
 // (3 = connected), Steam's end reason when it closed, and the last EResult a send got: numbers, no address.
 // SteamNetConnectionInfo_t (steamnetworkingtypes.h, pack 8): m_eState +176, m_eEndReason +180, 696 bytes.
 std::string link_status(std::uint64_t peer) override {
  steamabi::Identity id;id.id=peer;alignas(8) unsigned char info[1024]{};
  const std::string relay=relay_network();const int state=net_->GetSessionConnectionInfo(id,info,nullptr);
  const int reason=load<int>(info,176)==state?load<int>(info,180):0;
  return "relay network "+relay+", session "+std::to_string(state)+", end reason "+std::to_string(reason)+", last send error "+(lastSendError_?std::to_string(lastSendError_):std::string("none"));
 }
 void receive(int channel,std::vector<steamrelay::Message>& out) override {
  void* got[64]{};const int n=net_->ReceiveMessagesOnChannel(channel,got,64);
  for(int i=0;i<n&&i<64;++i){auto m=static_cast<unsigned char*>(got[i]);if(!m)continue;const char* data=*reinterpret_cast<char**>(m);const int size=*reinterpret_cast<int*>(m+4);
   const auto* from=reinterpret_cast<const steamabi::Identity*>(m+12);
   if(data&&size>0&&size<=steamrelay::MaxGamePacket+1&&from->type==16){steamrelay::Message msg;msg.from=from->id;msg.data.assign(data,data+size);out.push_back(std::move(msg));}
   release(m);}
 }
 void accept(std::uint64_t from) override {steamabi::Identity id;id.id=from;net_->AcceptSessionWithUser(id);}
 void close(std::uint64_t peer) override {steamabi::Identity id;id.id=peer;net_->CloseSessionWithUser(id);}
 bool is_friend(std::uint64_t id) override {return friends_->HasFriend(id,FriendFlagImmediate);}
 std::string name(std::uint64_t id) override {const char* n=friends_->GetFriendPersonaName(id);return n?std::string(n).substr(0,32):std::string{};}
 std::vector<steamrelay::FriendGame> friends_in_game() override {
  std::vector<steamrelay::FriendGame> out;const int n=friends_->GetFriendCount(FriendFlagImmediate);
  for(int i=0;i<n;++i){const auto id=friends_->GetFriendByIndex(i,FriendFlagImmediate).value;steamabi::FriendGameInfo info{};
   if(id&&friends_->GetFriendGamePlayed(id,&info)&&(info.game&0xffffffull)==CofAppId)out.push_back({id,info.lobby,info.ip,info.port});}
  return out;
 }
 std::uint64_t create_lobby(int maxMembers) override {return mm_->CreateLobby(LobbyFriendsOnly,maxMembers);}
 std::uint64_t join_lobby(std::uint64_t lobby) override {return mm_->JoinLobby(lobby);}
 int created(std::uint64_t call,std::uint64_t& lobby) override {steamabi::LobbyCreated r{};const int s=result(call,&r,sizeof(r),513);if(s>0){if(r.result!=1)return -1;lobby=r.lobby;}return s;}
 int entered(std::uint64_t call,std::uint64_t& lobby) override {steamabi::LobbyEnter r{};const int s=result(call,&r,sizeof(r),504);if(s>0){if(r.response!=1)return -1;lobby=r.lobby;}return s;}
 void leave_lobby(std::uint64_t lobby) override {mm_->LeaveLobby(lobby);}
 void set_lobby(std::uint64_t lobby,const char* key,const char* value) override {mm_->SetLobbyData(lobby,key,value);}
 std::string lobby_data(std::uint64_t lobby,const char* key) override {const char* v=mm_->GetLobbyData(lobby,key);return v?std::string(v).substr(0,64):std::string{};}
 void request_lobby(std::uint64_t lobby) override {mm_->RequestLobbyData(lobby);}
 std::vector<std::uint64_t> lobby_members(std::uint64_t lobby) override {std::vector<std::uint64_t> out;const int n=mm_->GetNumLobbyMembers(lobby);for(int i=0;i<n&&i<16;++i)out.push_back(mm_->GetLobbyMemberByIndex(lobby,i).value);return out;}
 std::uint64_t lobby_owner(std::uint64_t lobby) override {return mm_->GetLobbyOwner(lobby).value;}
 bool releaseBroken=false,iceOff=false;
 // v0.12.4: the relay network's state, then (in brackets) its network config and its best relay: 100 = ready, 2 = waiting,
 // 3 = trying, negative = failed (ESteamNetworkingAvailability). Numbers only; Steam's debug text can hold addresses.
 std::string relay_network(){if(!netUtils_)return "0";steamabi::RelayStatus s{};const int a=netUtils_->GetRelayNetworkStatus(&s);
  return std::to_string(a)+" (config "+std::to_string(s.config)+", relay "+std::to_string(s.anyRelay)+")";}
 // v0.12.5 (Katz 2026-12-16 on v0.12.4: still "the host stopped answering"; his log: "relay network 2 (config 3,
 // relay 2)" for minutes, the network config fetch never ending). A probe outside the game with the game's own
 // steam_api.dll and app ID (scratch, 2026-12-16) brought the relay network up in 8 s while something read the client
 // pipe's callback queue (Steam_BGetCallback), and stalled exactly as in the game, "config 3" for ever, when nothing read
 // it, with or without ISteamUtils::RunFrame (v0.12.4's guess, kept: SteamAPI_RunCallbacks calls it too). Steam hands the
 // in-game relay its network config, its relay tickets and the link signals through that queue. GoldSrc reads it only
 // in CSteam3Client::RunFrame (decomp sv_steam3.cpp), whose pipe is set by Steam_InitClient; in Cry of Fear nothing
 // reads it (the relay never came up on any PC). So the adapter reads it, on the game's main thread every 50 ms
 // (client-menu.hpp menu_hold_timer) while the relay is up, as the engine would: every callback is freed after it is
 // looked at, and the one the engine acts on in a co-op game, Steam's Join Game (GameServerChangeRequested 332), is
 // passed on as its "connect" (it goes through the relay for a friend's co-op game). A finished API call's result stays
 // readable after its completion callback is freed (the probe made a lobby and read its result after the drain), so the
 // relay's lobbies keep using IsAPICallCompleted / GetAPICallResult. The probe also saw the queue carry the relay's HTTP
 // completions (callback 2101 inside 703): what "config 3" waited for.
 struct CallbackMsg {int user=0,callback=0;unsigned char* param=nullptr;int size=0;};   // CallbackMsg_t
 void run_frame(std::string& connect){
  if(!utils_||!alive())return;utils_->RunFrame();
  if(!pumpTried_){pumpTried_=true;HMODULE client=GetModuleHandleW(L"steamclient.dll");
   if(client){next_=reinterpret_cast<bool(__cdecl*)(int,CallbackMsg*,int*)>(GetProcAddress(client,"Steam_BGetCallback"));free_=reinterpret_cast<bool(__cdecl*)(int)>(GetProcAddress(client,"Steam_FreeLastCallback"));}
   if(!next_||!free_){next_=nullptr;free_=nullptr;}}
  if(!next_)return;const int pipe=pipe_();CallbackMsg m;int call=0;
  for(int n=0;n<64&&next_(pipe,&m,&call);++n){
   if(m.callback==332&&m.param&&m.size>=128)connect=steam_join_connect(reinterpret_cast<const char*>(m.param),reinterpret_cast<const char*>(m.param)+64);
   free_(pipe);}
 }
 bool pumping() const {return next_!=nullptr;}
 // Steam's Join Game names the server and its password (GameServerChangeRequested_t, 64 bytes each). They come from
 // another player's Steam presence, so only an address or a host name and a plain password become commands.
 static std::string steam_join_connect(const char* server,const char* password){
  const std::string s(server,strnlen(server,64)),p(password,strnlen(password,64));
  if(s.empty()||!std::all_of(s.begin(),s.end(),[](char c){return (c>='0'&&c<='9')||(c>='a'&&c<='z')||(c>='A'&&c<='Z')||c=='.'||c==':'||c=='-';}))return {};
  const bool plain=std::all_of(p.begin(),p.end(),[](char c){return c>' '&&c<0x7f&&c!='"'&&c!=';';});
  return (plain&&!p.empty()?"password \""+p+"\"\n":std::string())+"connect "+s+"\n";
 }
private:
 steamabi::User023* user_=nullptr;steamabi::Friends017* friends_=nullptr;steamabi::Utils010* utils_=nullptr;steamabi::Matchmaking009* mm_=nullptr;
 steamabi::NetMessages002* net_=nullptr;steamabi::NetUtils004* netUtils_=nullptr;std::uint64_t me_=0;int(__cdecl* pipe_)()=nullptr;void* releaseChecked_=nullptr;int lastSendError_=0;
 bool pumpTried_=false;bool(__cdecl* next_)(int,CallbackMsg*,int*)=nullptr;bool(__cdecl* free_)(int)=nullptr;
 int result(std::uint64_t call,void* out,int size,int callback){bool failed=false;if(!call)return -1;if(!utils_->IsAPICallCompleted(call,&failed))return failed?-1:0;if(failed)return -1;return utils_->GetAPICallResult(call,out,size,callback,&failed)&&!failed?1:-1;}
 // m_pfnRelease (+180): only called when it points into a loaded module, so a wrong layout leaks instead of crashing.
 // The check runs once per release function (it is always the same one), not once per message.
 void release(unsigned char* m){
  auto fn=*reinterpret_cast<void(__cdecl**)(void*)>(m+180);HMODULE owner=nullptr;
  if(fn&&reinterpret_cast<void*>(fn)!=releaseChecked_&&GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(fn),&owner)&&owner)releaseChecked_=reinterpret_cast<void*>(fn);
  if(fn&&reinterpret_cast<void*>(fn)==releaseChecked_)fn(m);else releaseBroken=true;
 }
};

// The relay thread steps the core every millisecond; the game thread talks to it under the lock. The core is never
// deleted: at the end of the process its destructor would call a Steam that is already shut down (and DllMain parks
// the thread first, steamrelay::Worker).
struct RelayRuntime {
 std::mutex lock;SteamClientRelay steam;steamrelay::Relay* core=nullptr;steamrelay::Worker worker;bool closed=false,ready=false,connectSent=false,shownProblem=false;std::string why;
 float nextInfo=0;steamrelay::JoinState lastState=steamrelay::JoinState::Off;
 std::set<unsigned short> portsSeen;             // v0.14.0: every one this host has had
 std::map<unsigned short,std::uint64_t> ports;   // copied each frame from the core while hosting (relay_peer_for_port)
};
RelayRuntime relayRuntime;
// v0.12.3: the relay thread writes the core's lines to the session log itself (session_log is locked). On a friend's
// PC the game's own server stops when it connects through the relay, and with it this adapter's frame: before, the
// lines after "linking through Steam" (the link, the timeout, the link status) never reached the log.
void relay_step(void*){
 std::vector<std::string> lines;
// v0.12.6 (Katz's logs 2026-12-06..18: every "CRASH ... at ?" is the last line, after the game's own shutdown
// began: the relay thread was inside a Steam call while the game shut Steam down). It now calls Steam only while there
// is something to do (hosting, a join, the Join list), and "quit"/"exit" park it first (relay_quit_command).
 if(relayRuntime.steam.alive()){std::lock_guard<std::mutex> guard(relayRuntime.lock);if(!relayRuntime.core->idle())relayRuntime.core->step(GetTickCount64());lines.swap(relayRuntime.core->lines);}
 for(const auto& l:lines)session_log(l.c_str());
 Sleep(1);
}
// v0.12.6 second build: the host's map load for the relay's level-change gate (relay.hpp Gate), from deactivate() and the
// end of activate(). No lock: the relay thread may be in a Steam call, and the flag is atomic.
void relay_level(bool loading){if(relayRuntime.ready&&relayRuntime.core)relayRuntime.core->level(loading);}
// v0.12.4/v0.12.5: Steam's periodic work and its callback queue for the relay network, on the game's main thread (see
// SteamClientRelay::run_frame). The log says once that the queue is read, and when the relay network changes state.
struct RelayPump {bool said=false;std::string last;std::uint64_t next=0;};RelayPump relayPump;
void relay_run_frame(){
 if(!relayRuntime.ready)return;std::string connect;relayRuntime.steam.run_frame(connect);
 if(!relayPump.said){relayPump.said=true;log(relayRuntime.steam.pumping()?"[STORYCOOP_RC4] RELAY reading Steam's callback queue for the relay network\n":"[STORYCOOP_RC4] RELAY warning: steamclient.dll has no Steam_BGetCallback; the relay network may not start\n");}
 const auto now=GetTickCount64();if(now>=relayPump.next){relayPump.next=now+1000;const auto st=relayRuntime.steam.relay_network();
  if(st!=relayPump.last){relayPump.last=st;log(("[STORYCOOP_RC4] RELAY Steam relay network "+st+"\n").c_str());}}
 if(!connect.empty()&&engine[39]){log("[STORYCOOP_RC4] JOIN Steam's Join Game: connecting\n");eng<void(__cdecl*)(const char*)>(39)(connect.c_str());}
}
void relay_steam_shutdown_hook();void relay_steam_shutdown_unhook();   // below
// Made on first use (hosting with sc_friends, the Join list, a join). False without Steam: the relay stays off.
bool relay_ready(){
 // A try that fails is made again at the next use (the next map of a host, the next click on Join): one at a moment
 // when Steam was not logged on kept the relay off, and the host off every Join list, until the game was restarted.
 auto& r=relayRuntime;if(r.ready||r.closed)return r.ready;
 WSADATA w{};if(WSAStartup(MAKEWORD(2,2),&w)!=0){r.why="Windows sockets unavailable";log("[STORYCOOP_RC4] RELAY off: Windows sockets unavailable\n");return false;}
 if(!r.steam.bind(r.why)){log(("[STORYCOOP_RC4] RELAY off: "+r.why+"\n").c_str());return false;}
 r.core=new steamrelay::Relay(r.steam);timeBeginPeriod(1);relay_steam_shutdown_hook();
 if(!r.worker.start(&relay_step,nullptr)){r.why="no thread for the relay";log("[STORYCOOP_RC4] RELAY off: no thread\n");return false;}
 r.ready=true;log(("[STORYCOOP_RC4] RELAY ready (Steam relay network "+r.steam.relay_network()+(r.steam.iceOff?", no direct connections)\n":", direct connections could not be turned off)\n")).c_str());
 const auto wine=wine_version();if(!wine.empty())log(("[STORYCOOP_RC4] RELAY running under Wine "+wine+" (Proton)\n").c_str());return true;
}
// DllMain, DLL_PROCESS_DETACH: when the engine unloads this DLL (it quits, or restarts its video) the relay thread
// must not run on in it. At process end (reserved set) Windows has already stopped the thread.
// The engine's "connect" command (pinned hw.dll): its handler, its name and the head of the engine's command list,
// whose nodes are {next +0, name +4, function +8} (test-gamebytes.cpp). relay_connect_hook swaps the handler.
constexpr std::uint32_t ConnectCommandHandler=0x01D31CDD,ConnectCommandName=0x01EAE450,ConnectCommandList=0x0206B290;
struct ConnectHook {void(__cdecl** slot)()=nullptr;void(__cdecl* original)()=nullptr;};ConnectHook connectHook;
// An unloaded DLL must not stay in the engine's command list: the handler goes back first.
struct QuitHook {void(__cdecl** slot)()=nullptr;void(__cdecl* original)()=nullptr;};QuitHook quitHooks[2];
void relay_shutdown(bool unloading){
 if(unloading&&connectHook.slot){*connectHook.slot=connectHook.original;connectHook={};}
 if(unloading)for(auto& q:quitHooks)if(q.slot){*q.slot=q.original;q={};}
 if(unloading)relay_steam_shutdown_unhook();
 if(unloading&&relayRuntime.worker.running())relayRuntime.worker.park();
}
// World spawn of a campaign map on the listen host: friends can join through Steam while sc_friends is on.
// The menu map: hosting ends, and a friend whose game went back to the menu after a relay join leaves the host's
// lobby (otherwise his link stays up, keeps a place in the lobby and counts toward "full").
void relay_world_spawned(){
 if(relayRuntime.ready)relay_steam_shutdown_hook();
 if(!globals)return;const char* map=map_name();
 if(map&&!std::strcmp(map,"c_game_menu1")){if(relayRuntime.ready){std::lock_guard<std::mutex> guard(relayRuntime.lock);relayRuntime.core->stop_host();if(relayRuntime.connectSent){relayRuntime.connectSent=false;relayRuntime.core->stop_join();}}return;}
 if(!scoped()||!campaign_map()||!engine[115]||eng<int(__cdecl*)()>(115)()!=0||load<int>(globals,0x90)<2)return;
 if(cvar_value("sc_friends")==0){if(relayRuntime.ready){std::lock_guard<std::mutex> guard(relayRuntime.lock);relayRuntime.core->stop_host();}return;}
 if(!relay_ready())return;const float port=cvar_value("port");
 std::lock_guard<std::mutex> guard(relayRuntime.lock);relayRuntime.core->start_host(static_cast<unsigned short>(port>0&&port<65536?port:27015),load<int>(globals,0x90),CoopVersion);relayRuntime.nextInfo=0;
}
// The Steam account of the friend whose game reaches this server from 127.0.0.1:<port> through the relay; 0 if none.
std::uint64_t relay_peer_for_port(unsigned short port){auto it=relayRuntime.ports.find(port);return it!=relayRuntime.ports.end()?it->second:0;}
// v0.12.0 saves: this game's own Steam account, read from the running Steam client (no relay started), set once as
// the hidden userinfo key "_sid" (checkpoint-runtime.hpp SteamKey). At GameInit, and again on the next frames of the
// menu map while Steam is not ready yet. A Steam ID is the account's, whatever app ID the game runs under.
std::uint64_t steam_own_id(){
 HMODULE api=GetModuleHandleW(L"steam_api.dll");if(!api||!module_pinned(api,SteamApiPin))return 0;
 auto client=reinterpret_cast<steamabi::Client012*(__cdecl*)()>(GetProcAddress(api,"SteamClient"));
 auto userHandle=reinterpret_cast<int(__cdecl*)()>(GetProcAddress(api,"SteamAPI_GetHSteamUser"));auto pipeHandle=reinterpret_cast<int(__cdecl*)()>(GetProcAddress(api,"SteamAPI_GetHSteamPipe"));
 if(!client||!userHandle||!pipeHandle)return 0;auto c=client();const int user=userHandle(),pipe=pipeHandle();if(!c||!user||!pipe)return 0;
 auto u=steam_user_interface(c,user,pipe);return u?u->GetSteamID().value:0;
}
struct SteamAnnounce {bool done=false;int tries=0;};SteamAnnounce steamAnnounce;
void steam_id_announce(){
 if(steamAnnounce.done||steamAnnounce.tries>=600||!engine[39])return;++steamAnnounce.tries;
 const auto id=steam_own_id();if(steam_text(id).empty()){if(steamAnnounce.tries==600)log("[STORYCOOP_RC4] STEAM ID none: Steam did not give this game's account; saves use the install ID\n");return;}
 steamAnnounce.done=true;eng<void(__cdecl*)(const char*)>(39)((std::string("setinfo ")+SteamKey+" "+std::to_string(id)+"\n").c_str());log("[STORYCOOP_RC4] STEAM ID set for this game\n");
}
void relay_notice(const std::string& text){if(engine[80]){auto e=eng<Edict*(__cdecl*)(int)>(72)(1);if(live(e))eng<void(__cdecl*)(Edict*,int,const char*)>(80)(e,1,text.c_str());}}
// v0.12.0 (Katz 2026-12-06: "make buttons in the menu for steam friends instead of commands"): Join on the co-op main
// menu opens the Steam Friends page first. It is the game's computer panel in the Player Model box's state (no text
// fields, OK sends computercheck, the text box shows our text: client-menu.hpp model_box_text) with its own picture,
// sc_mbf.tga (make-modelbox.py --friends), whose OK reads "Join" and Cancel "Next". Join links to the marked friend's
// game through the relay; Next marks the next game, and after the last one opens the IP join box as before. Cancel and
// the power button close the panel in the client and send stopcomputer, so Next shows the page again (as the Hands
// page does). The relay scans the friends' games every 3 s while the page is open, and the page follows the list.
// Without Steam, the picture or the panel, Join opens the IP join box at once. The console commands stay.
void relay_print(const std::string& text);
struct FriendsBox {Edict* who=nullptr;int serial=-1;std::size_t marked=0;std::uint64_t markedLobby=0;std::vector<steamrelay::HostRow> rows;std::string shown,note,linking;};
FriendsBox friendsBox;
constexpr const char* FriendsPicture="gfx/vgui/sc_mbf.tga";
void friends_box_show(bool force){
 auto& b=friendsBox;if(computerMessage<=0||!live(b.who))return;
 if(!b.rows.empty()){std::size_t at=0;while(at<b.rows.size()&&b.rows[at].lobby!=b.markedLobby)++at;b.marked=at<b.rows.size()?at:(std::min)(b.marked,b.rows.size()-1);b.markedLobby=b.rows[b.marked].lobby;}else b.marked=0;
 const std::string text=steamrelay::friends_page_text(b.rows,b.marked,b.note,b.linking);if(!force&&text==b.shown)return;b.shown=text;
 eng<void(__cdecl*)(int,int,const float*,Edict*)>(46)(1,computerMessage,nullptr,b.who);
 for(int v:{1,0,0,1})eng<void(__cdecl*)(int)>(48)(v);   // logged on, wrong user, wrong password, silent
 eng<void(__cdecl*)(const char*)>(54)(text.c_str());eng<void(__cdecl*)()>(47)();
}
void friends_box_close(const char* line){
 auto& b=friendsBox;if(!b.who)return;model_box_set_picture("");model_box_text(false);b={};
 if(relayRuntime.ready){std::lock_guard<std::mutex> guard(relayRuntime.lock);relayRuntime.core->listing(false,CoopVersion);}
 if(line)log(line);
}
bool friends_picture_ready(){const auto dir=game_dir_path();std::error_code error;return !dir.empty()&&std::filesystem::is_regular_file(dir/L"gfx"/L"vgui"/L"sc_mbf.tga",error);}
bool friends_box_command(Edict* e,const char* command){
 if(!command||!globals||std::strcmp(map_name(),"c_game_menu1"))return false;
 auto& b=friendsBox;
 if(!std::strcmp(command,"sc_modelbox")){friends_box_close(nullptr);return false;}
 if(!std::strcmp(command,"sc_joinbox")){
  friends_box_close(nullptr);
  if(computerMessage<=0||!live(e))return false;   // the IP join box (client-menu.hpp)
  // v0.12.8: why the friends page does not open is said, not only logged.
  if(!friends_picture_ready()){log("[STORYCOOP_RC4] FRIENDS page off: gfx/vgui/sc_mbf.tga is missing\n");relay_notice("Steam friends list off:\ninstall the co-op mod again.");return false;}
  if(!relay_ready()){relay_notice("Steam friends list off.\nThe reason is in the co-op log.");relay_print("Steam friends list off: "+relayRuntime.why+"\n");return false;}
  model_box_close(nullptr);if(joinBox.who)join_box_close(nullptr);
  if(!model_box_text(true))return false;
  if(!model_box_set_picture(FriendsPicture)){model_box_text(false);return false;}
  b.who=e;b.serial=serial(e);
  {std::lock_guard<std::mutex> guard(relayRuntime.lock);relayRuntime.core->stop_join();relayRuntime.connectSent=false;relayRuntime.core->listing(true,CoopVersion);b.rows=relayRuntime.core->rows();}
  friends_box_show(true);char line[120]{};std::snprintf(line,sizeof(line),"[STORYCOOP_RC4] FRIENDS page open: %u game(s) listed\n",static_cast<unsigned>(b.rows.size()));log(line);return true;
 }
 if(!b.who||e!=b.who||serial(e)!=b.serial)return false;
 if(!std::strcmp(command,"stopcomputer")){   // Next
  if(!b.linking.empty()){b.linking.clear();b.note.clear();{std::lock_guard<std::mutex> guard(relayRuntime.lock);relayRuntime.core->stop_join();relayRuntime.connectSent=false;relayRuntime.core->listing(true,CoopVersion);}
   log("[STORYCOOP_RC4] FRIENDS join stopped\n");friends_box_show(true);return true;}
  b.note.clear();
  if(b.rows.empty()||b.marked+1>=b.rows.size()){friends_box_close("[STORYCOOP_RC4] FRIENDS page: Next opens the IP join box\n");join_box_command(e,"sc_joinbox");return true;}
  ++b.marked;b.markedLobby=b.rows[b.marked].lobby;friends_box_show(true);return true;
 }
 if(std::strcmp(command,"computercheck"))return false;   // Join
 if(!b.linking.empty()||b.rows.empty()){friends_box_show(true);return true;}
 const auto row=b.rows[b.marked];
 if(!row.sameVersion){b.note="That host has co-op "+row.version.substr(0,10)+", you have "+CoopVersion+".";friends_box_show(true);return true;}
 if(row.full){b.note="That game is full.";friends_box_show(true);return true;}
 b.note.clear();b.linking=row.name.empty()?std::string("your friend"):row.name;
 {std::lock_guard<std::mutex> guard(relayRuntime.lock);relayRuntime.connectSent=false;relayRuntime.core->join(row.lobby,CoopVersion);}
 log("[STORYCOOP_RC4] FRIENDS page: joining a friend's game through Steam\n");friends_box_show(true);return true;
}
// v0.14.0: a friend whose link is gone (his game crashed or was closed: he left the lobby, or 30 s of silence) can never
// send from that port again, but the engine kept his player for 60 s without a packet: in a game for two "Server is
// full" when he came back, in a bigger one a second player with the same ID. His slot is freed at once. By address, not by
// player: after a level change or a game-over restart his slot is still taken but has no player in it (SV_InactivateClients).
void relay_ghosts(){
 auto& r=relayRuntime;if(r.portsSeen.size()==r.ports.size())return;
 for(const auto& [e,address]:clientAddresses){if(address.rfind("127.0.0.1:",0)!=0)continue;
  const int port=std::atoi(address.c_str()+10);if(port>0&&port<65536&&r.portsSeen.count(static_cast<unsigned short>(port))&&!r.ports.count(static_cast<unsigned short>(port)))ghost_drop(e,"his link through Steam is gone");}
}
// Every frame of this game's own server (the host's game, or the menu map): the log, the lobby's data, the connect.
// The frame never waits for the relay thread (a Join list scan asks Steam about every friend): busy, next frame.
void relay_frame(){
 relay_run_frame();   // v0.12.5: also on this game's server frames, beside the 50 ms timer
 auto& r=relayRuntime;if(!r.ready||!globals)return;steamrelay::JoinState state;unsigned short port=0;std::string problem;
 std::vector<steamrelay::HostRow> rows;const bool page=friendsBox.who&&friendsBox.linking.empty();
 {std::unique_lock<std::mutex> guard(r.lock,std::try_to_lock);if(!guard.owns_lock())return;state=r.core->join_state();if(page)rows=r.core->rows();port=r.core->local_port();problem=r.core->join_problem();
  const float now=load<float>(globals,0);
  if(r.core->hosting()){r.ports=r.core->peer_ports();for(const auto& p:r.ports)r.portsSeen.insert(p.first);}else {r.ports.clear();r.portsSeen.clear();}
  if(r.core->hosting()&&(now>=r.nextInfo||now<r.nextInfo-5.f)){r.nextInfo=now+2.f;const char* map=map_name();
   r.core->set_info({{"sc","1"},{"version",CoopVersion},{"map",map?map:""},{"players",std::to_string(connected_players().size())},{"max",std::to_string(load<int>(globals,0x90))}});}}
 relay_ghosts();
 if(r.steam.releaseBroken&&!r.shownProblem){r.shownProblem=true;log("[STORYCOOP_RC4] RELAY warning: Steam messages are not released (layout differs); leaking instead of crashing\n");}
 if(state!=r.lastState){r.lastState=state;
  if(state==steamrelay::JoinState::Ready&&!r.connectSent&&port){r.connectSent=true;pendingJoin={"127.0.0.1:"+std::to_string(port),GetTickCount64()+300};}
  if(state==steamrelay::JoinState::Refused||state==steamrelay::JoinState::Lost){
   if(friendsBox.who&&!friendsBox.linking.empty()){friendsBox.linking.clear();friendsBox.note=problem;{std::lock_guard<std::mutex> guard(r.lock);r.core->listing(true,CoopVersion);}friends_box_show(true);}
   else relay_notice(problem);}}
 if(page){friendsBox.rows=rows;friends_box_show(false);}
}
// The console's Join list (the Steam Friends page above does the same with buttons): sc_friends_list, sc_friends_join <n>, sc_friends_stop.
void relay_print(const std::string& text){if(engine[81])eng<void(__cdecl*)(const char*)>(81)(text.c_str());}
void __cdecl relay_list_command(){
 if(!relay_ready()){relay_print("Steam relay unavailable: "+relayRuntime.why+"\n");return;}
 std::vector<steamrelay::HostRow> rows;{std::lock_guard<std::mutex> guard(relayRuntime.lock);relayRuntime.core->listing(true,CoopVersion);rows=relayRuntime.core->rows();}
 if(rows.empty()){relay_print("No Steam friend is hosting a co-op game (the list refreshes every 3 seconds; type sc_friends_list again).\n");return;}
 for(std::size_t i=0;i<rows.size();++i){const auto& h=rows[i];relay_print(std::to_string(i+1)+". "+h.name+"  "+h.map+"  "+std::to_string(h.players)+"/"+std::to_string(h.maxPlayers)+"  "+h.version+(h.full?"  full":"")+(h.sameVersion?"":"  other version")+"\n");}
 relay_print("Type sc_friends_join <number> to join.\n");
}
void __cdecl relay_join_command(){
 const char* a=engine[83]?eng<const char*(__cdecl*)(int)>(83)(1):nullptr;const int n=a?std::atoi(a):0;
 if(!relay_ready()){relay_print("Steam relay unavailable: "+relayRuntime.why+"\n");return;}
 std::lock_guard<std::mutex> guard(relayRuntime.lock);const auto& rows=relayRuntime.core->rows();
 if(n<1||n>static_cast<int>(rows.size())){relay_print("No such row; type sc_friends_list first.\n");return;}
 const auto row=rows[n-1];if(!row.sameVersion){relay_print("That host has co-op "+row.version+"; you have "+CoopVersion+".\n");return;}
 if(row.full){relay_print("That game is full.\n");return;}
 relayRuntime.connectSent=false;relayRuntime.core->join(row.lobby,CoopVersion);relay_print("Linking to "+row.name+" through Steam...\n");
}
void __cdecl relay_stop_command(){if(!relayRuntime.ready)return;std::lock_guard<std::mutex> guard(relayRuntime.lock);relayRuntime.core->stop_join();relayRuntime.core->stop_host();}
// v0.12.1 (testers: "they could see the server in the browser but when trying to connect it was saying couldnt connect
// to lan"): the relay needs sv_lan 1, and with it the engine let in only the host's own /16 and private addresses
// (hw.dll 01DD8E02: "LAN servers are restricted to local clients (class C)"), so a join from the server browser,
// Steam's Join Game, Radmin VPN or a forwarded port was refused. Its sv_lan branch ("sub esp,14h" at 01DD8E47) becomes
// a jump to its own "mov eax,1": with sv_lan 1 every address may join, as with sv_lan 0 (they are not Steam-checked
// then, like the friends through the relay); sv_lan 0 keeps the game's checks. The pinned hw.dll only, in memory.
// The patch table counts from client.dll's base (patch_apply): hw.dll's RVA added to it.
std::vector<ClientPatch> engine_lan_patches(){return {{ClientPreferredBase+(0x01DD8E47-SprayHwBase),{0x83,0xec},{0xeb,0x45},false}};}
void engine_lan_patch(){
 HMODULE hw=GetModuleHandleW(L"hw.dll");wchar_t file[MAX_PATH]{};
 if(!hw||!GetModuleFileNameW(hw,file,MAX_PATH)||sha_file(file)!=SprayHwSha){log("[STORYCOOP_RC4] JOIN LAN check not changed: this hw.dll is not the pinned one\n");return;}
 auto base=reinterpret_cast<unsigned char*>(hw);auto nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(base+reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
 std::string why;const int r=patch_apply(engine_lan_patches(),base,nt->OptionalHeader.SizeOfImage,reinterpret_cast<std::uint32_t>(base),why);
 log(r?"[STORYCOOP_RC4] JOIN hosts accept players from any address (sv_lan 1 no longer LAN only)\n":("[STORYCOOP_RC4] JOIN LAN check not changed: "+why+"\n").c_str());
}
// v0.12.1 (Katz: "the server browser should join with steam"): the server browser and Steam's Join Game type
// "connect <IP>:<port>" (the address Steam shows for a friend's game). When that is the address of a Steam friend's
// game with a co-op lobby of this version, the join goes through the relay, as from the Steam Friends page: the link
// starts, its local port is open at once and the game connects to 127.0.0.1:<that port>; it repeats its first packets
// until the link is up (a second or two). Any other address, a name, or no Steam: the engine's own connect, as before.
// The address the command was given: "1.2.3.4", "1.2.3.4:27016" (quotes and spaces around are fine); the IP in host
// order, the port 27015 when none is given. False for a name or anything else.
bool connect_address(const std::string& raw,std::uint32_t& ip,std::uint16_t& port){
 std::size_t at=0;while(at<raw.size()&&(raw[at]==' '||raw[at]=='\t'||raw[at]=='"'))++at;
 std::size_t end=at;while(end<raw.size()&&raw[end]!=' '&&raw[end]!='\t'&&raw[end]!='"')++end;
 const std::string word=raw.substr(at,end-at);const auto colon=word.find(':');const std::string host=word.substr(0,colon);
 std::uint32_t value=0;int parts=0;std::size_t i=0;
 while(i<=host.size()&&parts<4){std::size_t j=i;while(j<host.size()&&host[j]>='0'&&host[j]<='9')++j;
  if(j==i||j-i>3)return false;const int n=std::atoi(host.substr(i,j-i).c_str());if(n>255)return false;
  value=(value<<8)|static_cast<std::uint32_t>(n);++parts;if(j==host.size()){i=j+1;break;}if(host[j]!='.')return false;i=j+1;}
 if(parts!=4||i!=host.size()+1)return false;
 int p=27015;if(colon!=std::string::npos){const std::string s=word.substr(colon+1);
  if(s.empty()||s.size()>5||!std::all_of(s.begin(),s.end(),[](char c){return c>='0'&&c<='9';}))return false;p=std::atoi(s.c_str());if(p<1||p>65535)return false;}
 ip=value;port=static_cast<std::uint16_t>(p);return true;
}
void __cdecl relay_connect_command(){
 const char* a=engine[82]?eng<const char*(__cdecl*)()>(82)():nullptr;std::uint32_t ip=0;std::uint16_t port=0;
 if(a&&connect_address(a,ip,port)&&(ip>>24)!=127&&engine[39]&&relay_ready()){
  std::uint64_t lobby=0;unsigned short local=0;
  {std::lock_guard<std::mutex> guard(relayRuntime.lock);lobby=relayRuntime.core->game_at(ip,port,CoopVersion);
   if(lobby){relayRuntime.core->join(lobby,CoopVersion);local=relayRuntime.core->local_port();relayRuntime.connectSent=local!=0;}}
  if(lobby&&local){
   if(friendsBox.who)friends_box_close(nullptr);if(joinBox.who)join_box_close(nullptr);pendingJoin={};
   log("[STORYCOOP_RC4] JOIN that address is a Steam friend's co-op game: joining through Steam\n");
   const std::string target="127.0.0.1:"+std::to_string(local);session_join_started(target);
   eng<void(__cdecl*)(const char*)>(39)(("connect "+target+"\n").c_str());return;}
  if(lobby)log("[STORYCOOP_RC4] JOIN through Steam failed to start; connecting by IP\n");
  else log("[STORYCOOP_RC4] JOIN by IP: no Steam friend's co-op game at that address\n");
 }
 if(connectHook.original)connectHook.original();
}
// At GameInit: the engine has registered "connect" by then (Host_Init, before the game DLL). The pinned hw.dll only.
void relay_connect_hook(){
 if(connectHook.slot)return;
 HMODULE hw=GetModuleHandleW(L"hw.dll");wchar_t file[MAX_PATH]{};
 if(!hw||!GetModuleFileNameW(hw,file,MAX_PATH)||sha_file(file)!=SprayHwSha){log("[STORYCOOP_RC4] JOIN server browser joins stay by IP: this hw.dll is not the pinned one\n");return;}
 auto base=reinterpret_cast<unsigned char*>(hw);const auto rebased=[&](std::uint32_t va){return base+(va-SprayHwBase);};
 auto node=*reinterpret_cast<unsigned char**>(rebased(ConnectCommandList));
 for(int n=0;node&&n<4096;++n,node=*reinterpret_cast<unsigned char**>(node)){
  const char* name=*reinterpret_cast<const char**>(node+4);auto slot=reinterpret_cast<void(__cdecl**)()>(node+8);
  if(!name||std::strcmp(name,"connect"))continue;
  if(reinterpret_cast<unsigned char*>(*slot)!=rebased(ConnectCommandHandler)){log("[STORYCOOP_RC4] JOIN server browser joins stay by IP: connect has another handler\n");return;}
  connectHook={slot,*slot};*slot=&relay_connect_command;log("[STORYCOOP_RC4] JOIN server browser and Steam Join Game go through Steam for friends hosting co-op\n");return;}
 log("[STORYCOOP_RC4] JOIN server browser joins stay by IP: connect not found\n");
}
// v0.12.6: "quit" and "exit" (the menu's Quit button runs "quit") stop the relay thread before the engine shuts Steam
// down, then run the engine's own command. Nothing restarts it: the game is closing. A disconnect or the menu map only
// ends the host's lobby or the join (relay_world_spawned); the thread then sits idle and a later host or join works.
// The host's friends and a joiner's host get the "bye" first (Steam may or may not send it before it closes).
void relay_quit_park(){
 if(relayRuntime.ready&&relayRuntime.core){std::lock_guard<std::mutex> guard(relayRuntime.lock);relayRuntime.core->stop_host();relayRuntime.core->stop_join();relayRuntime.core->listing(false,CoopVersion);}
 if(relayRuntime.worker.running()){relayRuntime.worker.park(1500);log("[STORYCOOP_RC4] RELAY stopped before the game closes Steam\n");}
 relayRuntime.ready=false;relayRuntime.closed=true;
}
// v0.13 (Katz's host log 2026-12-20 17:28, v0.12.6 adapter: "CRASH ... at ? (read 0xFFFFFFFF)" after "deactivate", no
// "RELAY stopped" line): the game closed without "quit"/"exit" (the window's X, Alt+F4, the engine's restart). Host_Shutdown
// (decomp host.c 1703) runs ClientDLL_Shutdown, and client.dll's VGui_Shutdown calls SteamAPI_Shutdown (cl_dll vgui_int.cpp
// 135), long before ReleaseEntityDlls frees this DLL (the DllMain park). The minidump has the relay thread inside
// ReceiveMessagesOnChannel (return address right after the call) with EIP in no module: Steam's code was already gone.
// client.dll's import of steam_api.dll!SteamAPI_Shutdown pointed here: the relay parks, then Steam shuts down.
// v0.13.1 (Katz's crash-20261222-015208.dmp and three older ones, all the same): client.dll is not the first. The engine
// closes its menus before it frees client.dll: GameUI shuts its modules down (GameUI.dll+43AAA) and ServerBrowser.dll
// calls SteamAPI_Shutdown (main thread in steam_api.dll+3EBC) while the relay thread is in a Steam call. hw.dll has its own,
// through steam_api_c.dll. Every loaded module's import of either one points here now.
struct SteamShutdownSlot {HMODULE module=nullptr;std::uintptr_t* slot=nullptr;std::uintptr_t original=0;};
struct SteamShutdownHook {std::vector<SteamShutdownSlot> slots;std::uintptr_t original[2]{};};SteamShutdownHook steamShutdownHook;
constexpr const char* SteamShutdownDlls[2]={"steam_api.dll","steam_api_c.dll"};
template<int N> void __cdecl relay_steam_shutdown(){relay_quit_park();if(steamShutdownHook.original[N])reinterpret_cast<void(__cdecl*)()>(steamShutdownHook.original[N])();}
// The import slot in a module's table that holds the real function; nullptr when there is none.
std::uintptr_t* import_slot(HMODULE module,const char* dll,std::uintptr_t real){
 if(!module||!real)return nullptr;auto base=reinterpret_cast<unsigned char*>(module);
 auto nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(base+reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
 const auto& dir=nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];if(!dir.VirtualAddress)return nullptr;
 for(auto d=reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(base+dir.VirtualAddress);d->Name;++d){
  if(_stricmp(reinterpret_cast<const char*>(base+d->Name),dll))continue;
  for(auto t=reinterpret_cast<std::uintptr_t*>(base+d->FirstThunk);*t;++t)if(*t==real)return t;}
 return nullptr;
}
bool import_write(std::uintptr_t* slot,std::uintptr_t value){DWORD old=0;if(!VirtualProtect(slot,sizeof(*slot),PAGE_READWRITE,&old))return false;*slot=value;VirtualProtect(slot,sizeof(*slot),old,&old);return true;}
// Points every loaded module's import of dll!real at mine; returns how many. Our own import table is left alone.
int import_hook_all(const char* dll,std::uintptr_t real,std::uintptr_t mine){
 HMODULE self=nullptr;GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&relayRuntime),&self);
 std::vector<HMODULE> modules(1024);DWORD bytes=0;if(!real||!EnumProcessModules(GetCurrentProcess(),modules.data(),static_cast<DWORD>(modules.size()*sizeof(HMODULE)),&bytes))return 0;
 modules.resize(std::min<std::size_t>(modules.size(),bytes/sizeof(HMODULE)));int n=0;
 for(HMODULE m:modules){if(m==self)continue;auto slot=import_slot(m,dll,real);if(slot&&import_write(slot,mine)){steamShutdownHook.slots.push_back({m,slot,real});++n;}}
 return n;
}
// Run again at every map start: only modules loaded since then still have the real address.
void relay_steam_shutdown_hook(){
 const std::size_t before=steamShutdownHook.slots.size();const std::uintptr_t mine[2]={reinterpret_cast<std::uintptr_t>(&relay_steam_shutdown<0>),reinterpret_cast<std::uintptr_t>(&relay_steam_shutdown<1>)};int n=0;
 for(int k=0;k<2;++k){HMODULE api=GetModuleHandleA(SteamShutdownDlls[k]);if(!api)continue;const auto real=reinterpret_cast<std::uintptr_t>(GetProcAddress(api,"SteamAPI_Shutdown"));steamShutdownHook.original[k]=real;n+=import_hook_all(SteamShutdownDlls[k],real,mine[k]);}
 if(before&&!n)return;std::string names;for(const auto& s:steamShutdownHook.slots){char file[MAX_PATH]{};GetModuleFileNameA(s.module,file,MAX_PATH);const char* base=std::strrchr(file,'\\');names+=(names.empty()?"":", ")+std::string(base?base+1:file);}
 log(n?("[STORYCOOP_RC4] RELAY the game's own Steam shutdown stops the relay first ("+names+")\n").c_str():"[STORYCOOP_RC4] RELAY warning: no module imports SteamAPI_Shutdown; only quit and exit stop the relay first\n");
}
// At unload a slot goes back only while its module is still loaded there (at a normal close client.dll was freed first).
void relay_steam_shutdown_unhook(){
 for(const auto& s:steamShutdownHook.slots){HMODULE now=nullptr;
  if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(s.slot),&now)||now!=s.module)continue;
  if(*s.slot==reinterpret_cast<std::uintptr_t>(&relay_steam_shutdown<0>)||*s.slot==reinterpret_cast<std::uintptr_t>(&relay_steam_shutdown<1>))import_write(s.slot,s.original);}
 steamShutdownHook={};
}
void __cdecl relay_quit_command(){relay_quit_park();if(quitHooks[0].original)quitHooks[0].original();}
void __cdecl relay_exit_command(){relay_quit_park();if(quitHooks[1].original)quitHooks[1].original();}
// Both are engine commands (Host_Quit_f); their handlers are swapped like "connect" when they point into hw.dll.
void relay_quit_hook(){
 HMODULE hw=GetModuleHandleW(L"hw.dll");wchar_t file[MAX_PATH]{};
 if(!hw||!GetModuleFileNameW(hw,file,MAX_PATH)||sha_file(file)!=SprayHwSha)return;
 auto base=reinterpret_cast<unsigned char*>(hw);auto nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(base+reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);const std::size_t size=nt->OptionalHeader.SizeOfImage;
 const auto rebased=[&](std::uint32_t va){return base+(va-SprayHwBase);};
 const char* names[2]={"quit","exit"};void(__cdecl* mine[2])()={&relay_quit_command,&relay_exit_command};int hooked=0;
 auto node=*reinterpret_cast<unsigned char**>(rebased(ConnectCommandList));
 for(int n=0;node&&n<4096;++n,node=*reinterpret_cast<unsigned char**>(node)){
  const char* name=*reinterpret_cast<const char**>(node+4);auto slot=reinterpret_cast<void(__cdecl**)()>(node+8);if(!name)continue;
  for(int k=0;k<2;++k){if(quitHooks[k].slot||std::strcmp(name,names[k]))continue;const auto at=reinterpret_cast<unsigned char*>(*slot);
   if(at<base||at>=base+size)continue;quitHooks[k]={slot,*slot};*slot=mine[k];++hooked;}}
 if(hooked)log("[STORYCOOP_RC4] RELAY quit and exit stop the relay first\n");
}
void relay_register(){
 engine_lan_patch();relay_connect_hook();relay_quit_hook();
 if(engine[56])eng<void(__cdecl*)(cvar_t*)>(56)(&friendsCvar);
 if(engine[140]){auto add=eng<void(__cdecl*)(const char*,void(__cdecl*)())>(140);add("sc_friends_list",&relay_list_command);add("sc_friends_join",&relay_join_command);add("sc_friends_stop",&relay_stop_command);}
}
