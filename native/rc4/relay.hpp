// Steam relay core (v0.12.0; Katz 2026-12-02: "take the code, give credits but also adapt it so that host and join
// game work inside of the game"). Adapted from CoFLink by Mhdshehri (MIT license, github.com/Mhdshehri/coflink), whose
// relay pattern comes from Co-op Anything (github.com/cranebeaker/coop-anything). Kept from CoFLink:
//  - the host's friends reach his co-op server through Valve's relay network (ISteamNetworkingMessages, direct
//    connections off), so nobody learns anybody's IP; nothing listens on anything but 127.0.0.1;
//  - the host takes packets only from his Steam friends who are in his friends-only lobby; a friend takes packets
//    only from the host he joined;
//  - a packet bigger than any GoldSrc packet (8192 bytes) or more than 3000 a second from one player is dropped;
//  - channel 0 carries the game's own UDP packets unchanged (a friend's packets from before a level change are left
//    out: Gate), channel 1 short control messages, a keepalive every
//    second, a peer silent for 30 s is dropped;
//  - host: one local UDP socket per friend, connected to his own server on 127.0.0.1 (the server sees each friend as
//    127.0.0.1:<that socket's port>); friend: one local UDP port (27115, or the next free one) his game connects to.
// Changed for the mod: no program of its own (this core runs on a thread of the co-op adapter inside the game, see
// relay-runtime.hpp), Cry of Fear's own app ID instead of Spacewar, one game per friend's PC (no slot byte), the
// version check is the co-op mod's, and the friend's game is connected by the Join window itself.
// This file has no game or Steam dependency: RelaySteam is the Steam side (relay-runtime.hpp binds it to the Steam
// client; test-relay.cpp to a fake network), so the whole relay runs in the fixture over real loopback sockets.
#pragma once
#include <winsock2.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>
#pragma comment(lib,"ws2_32.lib")

namespace steamrelay {

struct Message {std::uint64_t from=0;std::vector<char> data;};
struct FriendGame {std::uint64_t id=0,lobby=0;std::uint32_t ip=0;std::uint16_t port=0;};   // ip/port: the game server Steam shows (host order)
// The Steam side. Call results: 0 still pending, 1 done, -1 failed.
struct RelaySteam {
 virtual ~RelaySteam()=default;
 virtual std::uint64_t me()=0;
 virtual bool send(std::uint64_t to,const void* data,int size,bool reliable,int channel)=0;
 virtual void receive(int channel,std::vector<Message>& out)=0;
 virtual void accept(std::uint64_t from)=0;
 virtual void close(std::uint64_t peer)=0;
 virtual bool is_friend(std::uint64_t id)=0;
 virtual std::string name(std::uint64_t id)=0;
 virtual std::vector<FriendGame> friends_in_game()=0;
 virtual std::uint64_t create_lobby(int maxMembers)=0;
 virtual std::uint64_t join_lobby(std::uint64_t lobby)=0;
 virtual int created(std::uint64_t call,std::uint64_t& lobby)=0;
 virtual int entered(std::uint64_t call,std::uint64_t& lobby)=0;
 virtual void leave_lobby(std::uint64_t lobby)=0;
 virtual void set_lobby(std::uint64_t lobby,const char* key,const char* value)=0;
 virtual std::string lobby_data(std::uint64_t lobby,const char* key)=0;
 virtual void request_lobby(std::uint64_t lobby)=0;
 virtual std::vector<std::uint64_t> lobby_members(std::uint64_t lobby)=0;
 virtual std::uint64_t lobby_owner(std::uint64_t lobby)=0;
 // v0.12.1: what Steam knows of the link to a player, numbers only (relay-runtime.hpp); written when the link times out.
 virtual std::string link_status(std::uint64_t){return {};}
};

constexpr int MaxGamePacket=8192,MaxPacketsPerSecond=3000;
constexpr std::uint64_t KeepaliveMs=1000,PeerTimeoutMs=30000,MemberPollMs=500,ScanMs=3000,QuickScanMs=500,HelloMs=1000,StatusMs=5000;
constexpr std::uint64_t LobbyRetryMs=15000,LobbyLostMs=10000;   // the host's lobby: opened again (host_step)
constexpr int StatusLines=6;   // link-status lines per link attempt (v0.12.3)
constexpr std::uint64_t TraceGapMs=700,TraceMs=4000;constexpr int TraceLines=120,TraceRecent=6;   // the friend's packet-header trace (v0.12.6)
constexpr std::uint64_t GateLoadMs=45000,GateAwaitMs=10000,GateMs=3000;   // the level-change gate (v0.12.6 second build)
constexpr unsigned short FriendPortBase=27115;
constexpr const char* Proto="SCR1";

// One row of the friends' Join list.
struct HostRow {std::uint64_t lobby=0,host=0;std::string name,map,version;int players=0,maxPlayers=0;bool full=false,sameVersion=false;};
// v0.12.1 (Katz's crash 2026-12-08, vgui.dll+0x20CBC as soon as a friend hosted): Steam names are UTF-8, and the game's
// panel font (VGUI1) crashes on any byte above 127. What the page and the console list show is printable ASCII only;
// a name with nothing left is "Steam friend".
inline std::string friends_ascii(const std::string& s,bool lines=false){std::string o;for(const unsigned char c:s)if((c>=0x20&&c<0x7f)||(lines&&c=='\n'))o+=static_cast<char>(c);return o;}
inline std::string friends_name(const std::string& s){
 const std::string n=friends_ascii(s);const auto a=n.find_first_not_of(' ');if(a==std::string::npos)return "Steam friend";
 return n.substr(a,n.find_last_not_of(' ')-a+1);
}
enum class JoinState {Off,Entering,Linking,Ready,Refused,Lost};

struct Flood {std::uint64_t second=0;int count=0;bool allow(std::uint64_t now){const auto s=now/1000;if(s!=second){second=s;count=0;}return ++count<=MaxPacketsPerSecond;}};

inline SOCKET udp_local(unsigned short port){
 SOCKET s=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);if(s==INVALID_SOCKET)return s;
 sockaddr_in a{};a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(INADDR_LOOPBACK);a.sin_port=htons(port);
 u_long on=1;if(bind(s,reinterpret_cast<sockaddr*>(&a),sizeof(a))!=0||ioctlsocket(s,FIONBIO,&on)!=0){closesocket(s);return INVALID_SOCKET;}
 return s;
}
inline unsigned short udp_port(SOCKET s){sockaddr_in a{};int n=sizeof(a);return getsockname(s,reinterpret_cast<sockaddr*>(&a),&n)==0?ntohs(a.sin_port):0;}

// The relay's thread. It runs code of the adapter DLL, which the engine unloads (FreeLibrary) when the game quits or
// restarts its video: a thread still running then would jump into memory that is gone and crash the game. DllMain
// (DLL_PROCESS_DETACH by FreeLibrary) calls park(): the thread finishes its step and enters a Windows wait it never
// leaves (SignalObjectAndWait signals "parked" inside that call), so no code of the DLL runs on it again. DllMain
// may not wait for a thread to end (that needs the loader lock DllMain holds), hence a wait instead of an exit. At
// process end Windows has already stopped the thread: park() is not called then. Nothing here is ever freed.
class Worker {
public:
 bool start(void(*step)(void*),void* arg){
  if(thread_)return true;step_=step;arg_=arg;parked_=CreateEventW(nullptr,TRUE,FALSE,nullptr);never_=CreateEventW(nullptr,TRUE,FALSE,nullptr);
  if(!parked_||!never_)return false;thread_=CreateThread(nullptr,0,&Worker::main_,this,0,nullptr);return thread_!=nullptr;
 }
 bool running() const {return thread_!=nullptr;}
 // True when the thread is parked; after waitMs (a step stuck in a call) it is terminated instead.
 bool park(DWORD waitMs=3000){
  if(!thread_)return true;stop_=true;const bool parked=WaitForSingleObject(parked_,waitMs)==WAIT_OBJECT_0;
  if(!parked)TerminateThread(thread_,0);CloseHandle(thread_);thread_=nullptr;return parked;
 }
private:
 std::atomic<bool> stop_{false};HANDLE thread_=nullptr,parked_=nullptr,never_=nullptr;void(*step_)(void*)=nullptr;void* arg_=nullptr;
 static DWORD WINAPI main_(void* self){
  auto w=static_cast<Worker*>(self);while(!w->stop_.load())w->step_(w->arg_);
  SignalObjectAndWait(w->parked_,w->never_,INFINITE,FALSE);return 0;   // never returns
 }
};

class Relay {
public:
 explicit Relay(RelaySteam& steam):steam_(steam){}
 ~Relay(){stop_host();stop_join();}
 std::vector<std::string> lines;   // what happened, for the adapter's log (drained by its owner)
 // ---- host ----
 void start_host(unsigned short gamePort,int maxPlayers,const std::string& version){
  // v0.12.1: a server restarted with another player count gets a new lobby (Steam keeps a lobby's member limit).
  stop_join();listing_=false;if(hosting_&&gamePort_==gamePort&&maxPlayers_==maxPlayers)return;stop_host();
  hosting_=true;gamePort_=gamePort;maxPlayers_=maxPlayers;version_=version;lobbyTries_=0;open_lobby();
 }
 // The "bye" is not followed by CloseSessionWithUser: that frees the session at once, unsent messages with it, and
 // the friend would wait 30 s for "The host stopped answering". Unused sessions time out by themselves.
 void stop_host(){
  if(!hosting_)return;for(auto& [id,p]:peers_){send_control(id,"bye");closesocket(p.sock);}peers_.clear();pending_.clear();strangerHello_.clear();
  if(lobby_)steam_.leave_lobby(lobby_);lobby_=0;lobbyCall_=0;hosting_=false;info_.clear();say("RELAY hosting stopped");
 }
 // What the Join list shows of this host: written to the lobby when it changes.
 void set_info(const std::map<std::string,std::string>& info){wanted_=info;}
 bool hosting() const {return hosting_;}
 // The host's server starts (true, from ServerDeactivate) and has finished (false, the end of ServerActivate) a map load.
 // Called on the game's thread while the relay thread steps: see Gate.
 void level(bool loading){loading_.store(loading);}
 // 2027-01-01 (loading-runtime.hpp): while a friend's game loads the map, everything from the host's game to him goes
 // through Steam reliably, so complete and in order. By the host's player slot; port 0 ends it. No lock, as level().
 void ordered(int slot,unsigned short port){if(slot>=0&&slot<static_cast<int>(ordered_.size()))ordered_[static_cast<std::size_t>(slot)].store(port);}
 bool in_order(unsigned short port) const {if(port)for(const auto& o:ordered_)if(o.load()==port)return true;return false;}
 // v0.12.6: nothing to do (not hosting, no join running, no Join list): the relay thread then leaves Steam alone. A join
 // that ended (refused or lost) keeps its state and reason for the Join window but has nothing left to step.
 bool idle() const {return !hosting_&&(state_==JoinState::Off||state_==JoinState::Refused||state_==JoinState::Lost)&&!listing_;}
 std::uint64_t lobby() const {return lobby_;}
 int friends_linked() const {return static_cast<int>(peers_.size());}
 // v0.12.0 saves: the local port each linked friend's game reaches the server from (the server sees him as
 // 127.0.0.1:<port>), and the Steam account behind it, as Valve's relay names the sender.
 std::map<unsigned short,std::uint64_t> peer_ports() const {std::map<unsigned short,std::uint64_t> out;for(const auto& [id,p]:peers_){const auto port=udp_port(p.sock);if(port)out[port]=id;}return out;}
 // ---- friend ----
 void join(std::uint64_t lobby,const std::string& version){
  stop_host();stop_join();listing_=false;version_=version;joinLobby_=lobby;joinCall_=steam_.join_lobby(lobby);trace_={};
  if(!joinCall_){end_join(JoinState::Refused,"Steam would not join the lobby.","RELAY join refused: Steam would not join the lobby");return;}
  // v0.12.1: the local port opens at once, so a connect from the server browser can go to it right away (the game
  // repeats its first packets until the link is up; before that they go nowhere).
  for(unsigned short i=0;i<20&&local_==INVALID_SOCKET;++i){local_=udp_local(static_cast<unsigned short>(FriendPortBase+i));if(local_!=INVALID_SOCKET)localPort_=static_cast<unsigned short>(FriendPortBase+i);}
  if(local_==INVALID_SOCKET){end_join(JoinState::Refused,"No free local port near 27115.","RELAY no free local port near 27115");return;}
  state_=JoinState::Entering;why_.clear();say("RELAY joining a friend's lobby");
 }
 void stop_join(){
  if(state_==JoinState::Off)return;if(host_)send_control(host_,"bye");end_join(JoinState::Off,"",nullptr);
 }
 JoinState join_state() const {return state_;}
 const std::string& join_problem() const {return why_;}
 unsigned short local_port() const {return localPort_;}
 std::uint64_t joined_host() const {return host_;}
 // ---- the friends' Join list ----
 void listing(bool on,const std::string& version){if(on&&!listing_){nextScan_=0;quickScans_=4;listed_.clear();}listing_=on;version_=version;}
 const std::vector<HostRow>& rows() const {return rows_;}
 // v0.12.1 (Katz: "the server browser should join with steam"): the lobby of the Steam friend whose game Steam shows at
 // this address (the one the server browser and Steam's Join Game connect to), 0 if none. A lobby whose data says it is
 // not a co-op game or has another version is not used: that address is joined by IP as before.
 std::uint64_t game_at(std::uint32_t ip,std::uint16_t port,const std::string& version){
  if(!ip||!port)return 0;
  for(const auto& f:steam_.friends_in_game()){if(!f.lobby||f.ip!=ip||f.port!=port)continue;steam_.request_lobby(f.lobby);
   const auto sc=steam_.lobby_data(f.lobby,"sc"),v=steam_.lobby_data(f.lobby,"version");
   if((!sc.empty()&&sc!="1")||(!v.empty()&&v!=version))return 0;return f.lobby;}
  return 0;
 }

 void step(std::uint64_t now){
  now_=now;messages_.clear();steam_.receive(1,messages_);for(auto& m:messages_)control(m);
  messages_.clear();steam_.receive(0,messages_);for(auto& m:messages_)game_from_steam(m);
  if(hosting_){level_poll();host_step();}
  if(state_!=JoinState::Off)join_step();
  if(listing_&&now_>=nextScan_){nextScan_=now_+ScanMs;scan();}
 }

private:
 // v0.12.6 second build: the friend's "Lost/dropped fragment would cause stall, retrying connection" at 4 of 5 level
 // changes (Katz 2026-12-18: "2-3 retries for joiner to join"). Nothing was lost; the engine confuses itself (decomp
 // net_chan.c, sv_main.c). When the new map is up SV_ActivateServer clears each player's channel, sends "reconnect" and
 // queues the user messages behind it (2 fragments). Netchan_Clear flips the reliable bit as if the last reliable
 // message before the load had never arrived; it did, so the friend's packets that waited in the host's socket during
 // the load carry the very bit the "reconnect" needs, and Netchan_Process takes an acknowledgement of the packet just
 // before it ("incoming_acknowledged + 1"). The server then sends fragment 1 of 2 at once, it reaches the friend after
 // his "reconnect" emptied his list, and fragment 1 of the server info that his "new" starts is a second number 1 in
 // it: the stall, and a whole new connection. So the host's relay does not pass on what a friend's game sent before it
 // had the new map's first packet: everything during the load, then every packet that acknowledges less than that first
 // packet's sequence number (the plain header). To both games those are ordinary lost packets. Connectionless packets
 // always pass and end the gate (a new connection starts from zero). The gate opens by itself 3 s after the first
 // packet (10 s without one) and after 45 s of loading (the server drops a player it has not heard for 60 s).
 struct Gate {bool await=false;std::uint32_t first=0;std::uint64_t until=0;int dropped=0;};
 struct Peer {SOCKET sock=INVALID_SOCKET;std::uint64_t heard=0,pinged=0,lobby=0;Flood flood;Gate gate;unsigned short port=0;};   // lobby: the one he linked in
 std::array<std::atomic<unsigned short>,33> ordered_{};
 std::atomic<bool> loading_{false};bool wasLoading_=false;std::uint64_t loadSince_=0;
 RelaySteam& steam_;std::uint64_t now_=0;std::vector<Message> messages_;
 std::string version_;
 // host
 bool hosting_=false;unsigned short gamePort_=27015;int maxPlayers_=4;std::uint64_t lobbyCall_=0,lobby_=0,nextMembers_=0,nextLobby_=0,lobbyHeld_=0;int lobbyTries_=0;
 std::map<std::uint64_t,Peer> peers_;std::set<std::uint64_t> members_,refusedLogged_;std::map<std::string,std::string> wanted_,info_;
 // v0.12.3: friends in the lobby who are not linked yet: the host says "hi" to them every second and logs what Steam
 // knows of the link every 5 s (a few lines each).
 struct Pending {std::uint64_t hi=0,status=0;int lines=0;bool heard=false;};std::map<std::uint64_t,Pending> pending_;std::set<std::uint64_t> strangerHello_;
 // friend
 bool heardHi_=false;JoinState state_=JoinState::Off;std::uint64_t joinLobby_=0,joinCall_=0,host_=0,hostHeard_=0,nextHello_=0,nextPing_=0,nextStatus_=0;int statusLines_=0;
 SOCKET local_=INVALID_SOCKET;unsigned short localPort_=0;sockaddr_in gameAddr_{};Flood hostFlood_;std::string why_;
 // list
 bool listing_=false;std::uint64_t nextScan_=0;std::vector<HostRow> rows_;std::string listed_;
 char buffer_[MaxGamePacket+1]{};

 // v0.12.6 second build (the friend's console: "Lost/dropped fragment would cause stall, retrying connection" at 4 of 5
 // level changes through the relay, and no packet numbers to tell why): after each silence of the host's game of at
 // least 0.7 s (his map load, or a join from the menu) the friend's log gets the netchan headers of the next packets
 // both ways for up to 4 s (120 lines), led by the last packets his game sent during the silence. Only the 8 plain
 // header bytes of a GoldSrc packet (Netchan_Transmit: sequence, reliable bit r, fragment bit f; acknowledged sequence,
 // its reliable bit a) and the size; "oob" for a connectionless packet. No payload (the rest is munged and can hold
 // names) and no address. The packets themselves are forwarded unchanged.
 struct NetTrace {std::uint64_t heard=0,start=0,until=0;int lines=0;std::deque<std::pair<std::uint64_t,std::string>> recent;};NetTrace trace_;
 static std::string net_header(const char* data,int size){
  char b[96]{};const auto* d=reinterpret_cast<const unsigned char*>(data);
  if(size>=4&&d[0]==0xff&&d[1]==0xff&&d[2]==0xff&&d[3]==0xff)std::snprintf(b,sizeof(b),"oob size %d",size);
  else if(size<8)std::snprintf(b,sizeof(b),"short size %d",size);
  else {std::uint32_t w1=0,w2=0;std::memcpy(&w1,d,4);std::memcpy(&w2,d+4,4);
   std::snprintf(b,sizeof(b),"seq %u r%u f%u ack %u a%u size %d",static_cast<unsigned>(w1&0x3fffffffu),static_cast<unsigned>(w1>>31),static_cast<unsigned>((w1>>30)&1u),static_cast<unsigned>(w2&0x3fffffffu),static_cast<unsigned>(w2>>31),size);}
  return b;
 }
 void trace(bool fromHost,const char* data,int size){
  if(state_!=JoinState::Ready)return;
  if(trace_.until&&now_>trace_.until){trace_.until=0;say("RELAY NET end of headers ("+std::to_string(trace_.lines)+" packets)");}
  if(fromHost){
   if(trace_.heard&&now_-trace_.heard>=TraceGapMs&&!trace_.until){trace_.start=now_;trace_.until=now_+TraceMs;trace_.lines=0;
    say("RELAY NET the host's game was silent for "+std::to_string(now_-trace_.heard)+" ms; packet headers follow (ms from then; host = to this game, game = from it)");
    for(const auto& [t,h]:trace_.recent)say("RELAY NET -"+std::to_string(now_-t)+" game "+h);trace_.recent.clear();}
   trace_.heard=now_;}
  const auto header=net_header(data,size);
  if(trace_.until){if(trace_.lines<TraceLines){++trace_.lines;say("RELAY NET +"+std::to_string(now_-trace_.start)+(fromHost?" host ":" game ")+header);}return;}
  if(!fromHost){trace_.recent.emplace_back(now_,header);if(static_cast<int>(trace_.recent.size())>TraceRecent)trace_.recent.pop_front();}
 }
 static bool plain(const char* d,int n){std::uint32_t w=0;if(n<8)return false;std::memcpy(&w,d,4);return w<0xfffffffeu;}   // not connectionless (-1) or split (-2)
 static bool oob(const char* d,int n){std::uint32_t w=0;if(n<4)return false;std::memcpy(&w,d,4);return w==0xffffffffu;}
 static std::uint32_t number(const char* d,int at){std::uint32_t w=0;std::memcpy(&w,d+at,4);return w&0x3fffffffu;}
 void level_poll(){
  const bool l=loading_.load();if(l==wasLoading_)return;wasLoading_=l;
  if(!l&&!peers_.empty())say("RELAY the host's map loaded in "+std::to_string(now_-loadSince_)+" ms");
  loadSince_=now_;for(auto& [id,p]:peers_){const int dropped=l?0:p.gate.dropped;p.gate={};p.gate.await=!l;p.gate.until=now_+GateAwaitMs;p.gate.dropped=dropped;}
 }
 // A packet of the host's game to a friend: true for the new map's first one (it goes through Steam reliably).
 bool gate_first(Peer& p,const char* d,int n){
  level_poll();if(oob(d,n)){p.gate={};return false;}
  if(wasLoading_||!p.gate.await||!plain(d,n))return false;p.gate.await=false;p.gate.first=number(d,0);p.gate.until=now_+GateMs;return true;
 }
 // A packet of a friend's game: true when it is from before the new map's first packet.
 bool gate_old(Peer& p,const char* d,int n){
  level_poll();if(oob(d,n)){p.gate={};return false;}if(!plain(d,n))return false;auto& g=p.gate;
  if(wasLoading_){if(now_-loadSince_>GateLoadMs)return false;++g.dropped;return true;}
  if(!g.await&&!g.first)return false;const bool late=now_>g.until,answered=g.first&&number(d,4)>=g.first;
  if(!late&&!answered){++g.dropped;return true;}
  say(std::string("RELAY a friend ")+(answered?"has the new map's first packet ":"did not answer the new map's first packet in time, ")+std::to_string(now_-loadSince_)+" ms after the load ("+std::to_string(g.dropped)+" old packets dropped)");g={};return false;
 }
 void say(const std::string& line){if(lines.size()<200)lines.push_back("[STORYCOOP_RC4] "+line+"\n");}
 void send_control(std::uint64_t to,const std::string& text){const std::string m=std::string(Proto)+" "+text;steam_.send(to,m.data(),static_cast<int>(m.size()),true,1);}

 void control(const Message& m){
  const std::string text(m.data.begin(),m.data.end());if(text.rfind(std::string(Proto)+" ",0)!=0||text.size()>200)return;
  const std::string body=text.substr(5);const auto space=body.find(' ');const std::string word=body.substr(0,space),arg=space==std::string::npos?"":body.substr(space+1);
  if(hosting_){
   auto it=peers_.find(m.from);
   if(it==peers_.end()){
    if(word!="hello")return;
    if(!members_.count(m.from)){if(strangerHello_.insert(m.from).second)say("RELAY hello from someone not in the lobby list yet");return;}   // the member list is read every 0.5 s; the friend says hello again
    {auto& pd=pending_[m.from];if(!pd.heard){pd.heard=true;say("RELAY hello from a friend in the lobby");}}
    if(!steam_.is_friend(m.from)){if(refusedLogged_.insert(m.from).second)say("RELAY refused a player in the lobby who is not a Steam friend");return;}
    if(arg!=version_){send_control(m.from,"version "+version_);say("RELAY refused a friend with another co-op version ("+friends_ascii(arg).substr(0,20)+")");return;}
    if(static_cast<int>(peers_.size())>=maxPlayers_-1){send_control(m.from,"full");return;}
    Peer p;p.sock=udp_local(0);if(p.sock==INVALID_SOCKET){say("RELAY could not open a local port for a friend");return;}
    sockaddr_in server{};server.sin_family=AF_INET;server.sin_addr.s_addr=htonl(INADDR_LOOPBACK);server.sin_port=htons(gamePort_);
    if(connect(p.sock,reinterpret_cast<sockaddr*>(&server),sizeof(server))!=0){closesocket(p.sock);say("RELAY could not reach this game's server port");return;}
    p.heard=now_;p.lobby=lobby_;p.port=udp_port(p.sock);it=peers_.emplace(m.from,p).first;pending_.erase(m.from);send_control(m.from,"ok");say("RELAY a friend linked through Steam ("+std::to_string(peers_.size())+" linked)");return;
   }
   it->second.heard=now_;if(word=="hello")send_control(m.from,"ok");
   else if(word=="bye"){drop_peer(m.from,"left");}
   return;
  }
  if(state_==JoinState::Off||!host_||m.from!=host_)return;
  hostHeard_=now_;
  if(word=="ok"&&state_==JoinState::Linking){state_=JoinState::Ready;say("RELAY linked to the host; connecting the game");}
  else if(word=="hi"&&state_==JoinState::Linking){if(!heardHi_){heardHi_=true;say("RELAY the host reached us through Steam");}nextHello_=0;}   // v0.12.3: hello again at once
  else if(word=="version")end_join(JoinState::Refused,"The host has co-op "+friends_ascii(arg).substr(0,20)+", you have "+version_+".","RELAY the host runs another co-op version");
  else if(word=="full")end_join(JoinState::Refused,"The host's game is full.","RELAY the host's game is full");
  else if(word=="bye")end_join(JoinState::Lost,"The host stopped hosting.","RELAY the host stopped hosting");
 }
 // The friend's side ends (refused, lost or stopped): out of the host's lobby at once, so a refused friend never keeps
 // one of its places, and the local port closed. The state and the reason stay for the Join window.
 void end_join(JoinState state,const std::string& why,const char* line){
  if(local_!=INVALID_SOCKET)closesocket(local_);local_=INVALID_SOCKET;localPort_=0;gameAddr_={};
  if(joinLobby_)steam_.leave_lobby(joinLobby_);joinLobby_=0;joinCall_=0;host_=0;state_=state;why_=why;trace_={};if(line)say(line);
 }
 void game_from_steam(const Message& m){
  if(m.data.empty()||m.data.size()>MaxGamePacket)return;
  if(hosting_){auto it=peers_.find(m.from);if(it==peers_.end()||!it->second.flood.allow(now_))return;it->second.heard=now_;if(gate_old(it->second,m.data.data(),static_cast<int>(m.data.size())))return;send(it->second.sock,m.data.data(),static_cast<int>(m.data.size()),0);return;}
  if(state_==JoinState::Off||m.from!=host_||!gameAddr_.sin_port||!hostFlood_.allow(now_))return;hostHeard_=now_;
  trace(true,m.data.data(),static_cast<int>(m.data.size()));
  sendto(local_,m.data.data(),static_cast<int>(m.data.size()),0,reinterpret_cast<const sockaddr*>(&gameAddr_),sizeof(gameAddr_));
 }
 void drop_peer(std::uint64_t id,const char* why){auto it=peers_.find(id);if(it==peers_.end())return;closesocket(it->second.sock);peers_.erase(it);steam_.close(id);say(std::string("RELAY a friend ")+why+" ("+std::to_string(peers_.size())+" linked)");}

 // After v0.12.6 (a player 2026-12-19: "cant see his steam friend in the join window"): a host whose lobby Steam did not
 // open, or whose lobby was gone after his Steam connection dropped, was on nobody's Join list until he hosted again
 // (a lobby that failed to open: until the next map), and nothing said so. A lobby that does not open is asked for again every 15 s
 // (the first 3 tries are logged). One the host himself has been missing from for 10 s is replaced by a new one; until
 // then nobody is dropped for not being on its member list, and the friends linked in the old one stay linked (they
 // leave with their "bye", or after 30 s of silence).
 void open_lobby(){
  lobbyCall_=steam_.create_lobby(maxPlayers_);lobby_=0;lobbyHeld_=0;nextLobby_=now_+LobbyRetryMs;if(++lobbyTries_>3)return;
  say(lobbyCall_?"RELAY hosting: opening a friends-only Steam lobby":"RELAY hosting refused: Steam would not open a lobby; trying again in 15 s");
 }
 void host_step(){
  if(!lobby_&&!lobbyCall_&&now_>=nextLobby_)open_lobby();
  if(!lobby_&&lobbyCall_){std::uint64_t lobby=0;const int r=steam_.created(lobbyCall_,lobby);
   if(r<0||(r>0&&!lobby)){lobbyCall_=0;nextLobby_=now_+LobbyRetryMs;if(lobbyTries_<=3)say("RELAY hosting failed: Steam did not open the lobby; trying again in 15 s");}
   else if(r>0){lobby_=lobby;lobbyCall_=0;lobbyTries_=0;info_.clear();say("RELAY lobby open; Steam friends can join from the Join list");}}
  if(lobby_)lobby_step();
  peers_step();
 }
 void lobby_step(){
  if(wanted_!=info_){for(const auto& [k,v]:wanted_)if(!info_.count(k)||info_[k]!=v)steam_.set_lobby(lobby_,k.c_str(),v.c_str());info_=wanted_;}
  if(now_>=nextMembers_){nextMembers_=now_+MemberPollMs;const auto inside=steam_.lobby_members(lobby_);
   if(std::find(inside.begin(),inside.end(),steam_.me())!=inside.end())lobbyHeld_=now_;
   else if(lobbyHeld_){if(now_-lobbyHeld_<LobbyLostMs)return;
    say("RELAY the Steam lobby was lost (Steam reconnected?); opening a new one");steam_.leave_lobby(lobby_);members_.clear();pending_.clear();open_lobby();return;}
   members_.clear();
   for(auto id:inside){if(id==steam_.me())continue;members_.insert(id);if(steam_.is_friend(id)){steam_.accept(id);if(!peers_.count(id)&&!pending_.count(id)){pending_[id];say("RELAY a friend entered the lobby; linking through Steam");}}}
   for(auto it=peers_.begin();it!=peers_.end();){const auto id=it->first;const bool here=it->second.lobby==lobby_;++it;if(here&&!members_.count(id))drop_peer(id,"left the lobby");}
   for(auto it=pending_.begin();it!=pending_.end();)if(!members_.count(it->first))it=pending_.erase(it);else ++it;}
 }
 void peers_step(){
  // v0.12.3 (Katz: "it just says trying to connect through relay and never does"): the host does not only wait for the
  // friend's hello. Sending to him accepts his Steam session (SendMessageToUser accepts a pending session request) and
  // opens one from this side, so the link starts from both ends; he answers "hi" with his hello at once.
  for(auto& [id,pd]:pending_){
   if(now_>=pd.hi){pd.hi=now_+HelloMs;send_control(id,"hi");}
   if(now_>=pd.status&&pd.lines<StatusLines){if(pd.status){const auto st=steam_.link_status(id);if(!st.empty()){++pd.lines;say("RELAY waiting for a friend's link: "+st);}}pd.status=now_+StatusMs;}}
  for(auto it=peers_.begin();it!=peers_.end();){
   auto& p=it->second;const auto id=it->first;++it;
   for(int n=0;n<256;++n){const int got=recv(p.sock,buffer_,MaxGamePacket+1,0);if(got<=0)break;if(got<=MaxGamePacket)steam_.send(id,buffer_,got,gate_first(p,buffer_,got)||in_order(p.port),0);}
   if(now_>=p.pinged+KeepaliveMs){p.pinged=now_;send_control(id,"ping");}
   if(now_>p.heard+PeerTimeoutMs){const auto status=steam_.link_status(id);drop_peer(id,"timed out");if(!status.empty())say("RELAY link status: "+status);}
  }
 }
 void join_step(){
  if(state_==JoinState::Entering){std::uint64_t lobby=0;const int r=steam_.entered(joinCall_,lobby);
   if(r<0){end_join(JoinState::Refused,"Steam could not enter the host's lobby.","RELAY could not enter the lobby");return;}
   if(r==0)return;const auto owner=steam_.lobby_owner(joinLobby_);
   if(!owner||!steam_.is_friend(owner)){end_join(JoinState::Refused,"The host is not on your Steam friends list.","RELAY the lobby's host is not a Steam friend");return;}
   host_=owner;
   state_=JoinState::Linking;hostHeard_=now_;nextHello_=0;nextStatus_=now_+StatusMs;statusLines_=0;heardHi_=false;say("RELAY in the host's lobby; linking through Steam");
  }
  if(state_!=JoinState::Linking&&state_!=JoinState::Ready)return;
  if(state_==JoinState::Linking&&now_>=nextHello_){nextHello_=now_+HelloMs;send_control(host_,"hello "+version_);}
  if(state_==JoinState::Linking&&now_>=nextStatus_&&statusLines_<StatusLines){const auto st=steam_.link_status(host_);if(!st.empty()){++statusLines_;say("RELAY linking: "+st);}nextStatus_=now_+StatusMs;}
  if(state_==JoinState::Ready&&now_>=nextPing_){nextPing_=now_+KeepaliveMs;send_control(host_,"ping");}
  for(int n=0;n<256;++n){sockaddr_in from{};int len=sizeof(from);const int got=recvfrom(local_,buffer_,MaxGamePacket+1,0,reinterpret_cast<sockaddr*>(&from),&len);if(got<=0)break;
   if(from.sin_addr.s_addr!=htonl(INADDR_LOOPBACK)||got>MaxGamePacket)continue;gameAddr_=from;trace(false,buffer_,got);steam_.send(host_,buffer_,got,false,0);}
  if(now_>hostHeard_+PeerTimeoutMs){const auto status=steam_.link_status(host_);end_join(JoinState::Lost,"The host stopped answering.","RELAY the host stopped answering");if(!status.empty())say("RELAY link status: "+status);}
 }
 // A friend's lobby data arrives a moment after request_lobby (Steam downloads it): while some is missing, the first
 // few scans come 0.5 s apart instead of 3 s, so the list fills at once. A lobby that is not ours never gets an "sc".
 int quickScans_=0;
 void scan(){
  std::vector<HostRow> rows;bool missing=false;int playing=0,lobbies=0;
  for(const auto& f:steam_.friends_in_game()){++playing;if(!f.lobby)continue;++lobbies;steam_.request_lobby(f.lobby);const auto sc=steam_.lobby_data(f.lobby,"sc");missing=missing||sc.empty();if(sc!="1")continue;
   HostRow r;r.lobby=f.lobby;r.host=f.id;r.name=friends_name(steam_.name(f.id));r.map=friends_ascii(steam_.lobby_data(f.lobby,"map"));r.version=steam_.lobby_data(f.lobby,"version");
   r.players=std::atoi(steam_.lobby_data(f.lobby,"players").c_str());r.maxPlayers=std::atoi(steam_.lobby_data(f.lobby,"max").c_str());
   r.full=r.maxPlayers>0&&r.players>=r.maxPlayers;r.sameVersion=r.version==version_;r.version=friends_ascii(r.version);rows.push_back(r);}
  rows_=rows;
  // Why a friend is not listed: Steam does not show him in the game at all (offline, invisible or private), he has no
  // Steam lobby (not hosting, or hosting without Steam friends), or the lobby is not a co-op game's.
  const std::string now="RELAY Join list: "+std::to_string(playing)+" Steam friend(s) in Cry of Fear, "+std::to_string(lobbies)+" with a Steam lobby, "+std::to_string(rows.size())+" hosting co-op";
  if(now!=listed_&&!(missing&&quickScans_>0)){listed_=now;say(now);}   // not while the lobbies' data is still coming
  if(missing&&quickScans_>0){--quickScans_;nextScan_=now_+QuickScanMs;}
 }
};

// v0.12.0 (Katz 2026-12-06: "make buttons in the menu for steam friends instead of commands"): the text of the Steam
// Friends page the Join button opens (relay-runtime.hpp friends_box). The game's computer panel shows it in a box of
// 211 x 152 pixels: lines of at most about 28 characters, at most 9 lines, so 4 games around the marked one, names
// cut to 14 characters, a longer note broken into lines.
inline std::string friends_wrap(const std::string& s,std::size_t width=26){
 std::string out,line,word;
 auto put=[&]{if(word.empty())return;if(!line.empty()&&line.size()+1+word.size()>width){out+=line+"\n";line.clear();}line+=(line.empty()?"":" ")+word.substr(0,width);word.clear();};
 for(char c:s){if(c==' '||c=='\n')put();else word+=c;}
 put();if(!line.empty())out+=line+"\n";return out;
}
inline std::string friends_page_body(const std::vector<HostRow>& rows,std::size_t marked,const std::string& note,const std::string& linking){
 if(!linking.empty())return "\n"+friends_wrap("Joining "+friends_name(linking).substr(0,14)+" through Steam...")+"\nNext: stop and go back\n";
 if(rows.empty())return "\n"+(note.empty()?std::string():friends_wrap(note))+"No Steam friend is hosting\nco-op right now. The list\nupdates by itself.\n\nNext: join by IP address\n";
 if(marked>=rows.size())marked=rows.size()-1;
 std::string t="\n"+(note.empty()?std::string("Friends hosting co-op:\n"):friends_wrap(note));
 const std::size_t first=marked<2?0:(std::min)(marked-2,rows.size()>4?rows.size()-4:std::size_t{0});
 for(std::size_t i=first;i<rows.size()&&i<first+4;++i){const auto& r=rows[i];
  t+=(i==marked?"> ":"   ")+friends_name(r.name).substr(0,14)+"  "+std::to_string(r.players)+"/"+std::to_string(r.maxPlayers)+(r.full?" full":"")+(r.sameVersion?"":" "+friends_ascii(r.version).substr(0,8))+"\n";}
 return t+"\nJoin: join the marked game\n"+(marked+1>=rows.size()?"Next: join by IP address\n":"Next: mark the next game\n");
}
inline std::string friends_page_text(const std::vector<HostRow>& rows,std::size_t marked,const std::string& note,const std::string& linking){
 return friends_ascii(friends_page_body(rows,marked,note,linking),true);   // the note can carry another host's version text
}

}  // namespace steamrelay
