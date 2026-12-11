// relay.hpp over a fake Steam network and real loopback UDP sockets (v0.12.0): a host, a friend, a stranger in the
// lobby and a friend on another version; the game packets go friend game -> friend relay -> "Steam" -> host relay ->
// host server and back. No Steam, no game.
#include "relay.hpp"
#include <cassert>
#include <cstdio>
#include <algorithm>
#include <deque>

struct FakeNet;
struct FakeLobby {std::uint64_t owner=0;std::vector<std::uint64_t> members;std::map<std::string,std::string> data;};
struct FakeNet {
 std::map<std::uint64_t,std::deque<steamrelay::Message>> queues[2];
 std::set<std::pair<std::uint64_t,std::uint64_t>> friends;
 std::map<std::uint64_t,FakeLobby> lobbies;std::uint64_t nextLobby=900;
 std::map<std::string,std::uint64_t> games;   // who plays in which lobby (friends_in_game)
 std::map<std::uint64_t,std::pair<std::uint32_t,std::uint16_t>> servers;   // the game server Steam shows for a player (v0.12.1)
 bool befriend(std::uint64_t a,std::uint64_t b){friends.insert({a,b});friends.insert({b,a});return true;}
 // v0.12.3: Steam's session rule (isteamnetworkingmessages.h): a message waits until its receiver accepts the sender's
 // session request (AcceptSessionWithUser, only once a request is pending) or sends to the sender himself.
 // acceptWorks=false: AcceptSessionWithUser never takes (the friend's join then waited for ever).
 bool strict=false,acceptWorks=true;std::set<std::pair<std::uint64_t,std::uint64_t>> open;   // {receiver, sender}
 std::map<std::pair<std::uint64_t,std::uint64_t>,std::deque<std::pair<int,steamrelay::Message>>> held;
 void open_session(std::uint64_t receiver,std::uint64_t sender){if(!open.insert({receiver,sender}).second)return;auto it=held.find({receiver,sender});if(it==held.end())return;for(auto& [ch,m]:it->second)queues[ch][receiver].push_back(m);held.erase(it);}
};
struct FakeSteam : steamrelay::RelaySteam {
 FakeNet& net;std::uint64_t id;std::map<std::uint64_t,std::pair<int,std::uint64_t>> calls;std::uint64_t nextCall=1;int sent=0;
 FakeSteam(FakeNet& n,std::uint64_t i):net(n),id(i){}
 std::uint64_t me() override {return id;}
 bool send(std::uint64_t to,const void* d,int n,bool,int ch) override {steamrelay::Message m;m.from=id;m.data.assign(static_cast<const char*>(d),static_cast<const char*>(d)+n);++sent;
  if(!net.strict){net.queues[ch][to].push_back(m);return true;}
  net.open_session(id,to);if(net.open.count({to,id}))net.queues[ch][to].push_back(m);else net.held[{to,id}].push_back({ch,m});return true;}
 void receive(int ch,std::vector<steamrelay::Message>& out) override {auto& q=net.queues[ch][id];while(!q.empty()){out.push_back(q.front());q.pop_front();}}
 void accept(std::uint64_t from) override {if(net.strict&&net.acceptWorks&&net.held.count({id,from}))net.open_session(id,from);}
 std::string status;std::string link_status(std::uint64_t) override {return status;}
 void close(std::uint64_t peer) override {for(auto& q:net.queues){auto& d=q[peer];d.erase(std::remove_if(d.begin(),d.end(),[&](const steamrelay::Message& m){return m.from==id;}),d.end());}}
 bool is_friend(std::uint64_t other) override {return net.friends.count({id,other})>0;}
 std::string name(std::uint64_t other) override {return "player"+std::to_string(other);}
 int scans=0;std::set<std::uint64_t> asked,known;
 std::vector<steamrelay::FriendGame> friends_in_game() override {++scans;std::vector<steamrelay::FriendGame> out;for(auto& [lobbyId,l]:net.lobbies)if(is_friend(l.owner)){steamrelay::FriendGame g{l.owner,lobbyId};auto sv=net.servers.find(l.owner);if(sv!=net.servers.end()){g.ip=sv->second.first;g.port=sv->second.second;}out.push_back(g);}return out;}
 std::uint64_t create_lobby(int) override {const auto c=nextCall++;calls[c]={1,0};return c;}
 std::uint64_t join_lobby(std::uint64_t lobby) override {const auto c=nextCall++;calls[c]={2,lobby};return c;}
 int created(std::uint64_t call,std::uint64_t& lobby) override {auto& c=calls.at(call);if(c.first!=1)return -1;lobby=net.nextLobby++;net.lobbies[lobby].owner=id;net.lobbies[lobby].members={id};c.first=0;return 1;}
 int entered(std::uint64_t call,std::uint64_t& lobby) override {auto& c=calls.at(call);if(c.first!=2||!net.lobbies.count(c.second))return -1;lobby=c.second;net.lobbies[lobby].members.push_back(id);c.first=0;return 1;}
 void leave_lobby(std::uint64_t lobby) override {auto it=net.lobbies.find(lobby);if(it==net.lobbies.end())return;if(it->second.owner==id){net.lobbies.erase(it);return;}auto& m=it->second.members;m.erase(std::remove(m.begin(),m.end(),id),m.end());}
 void set_lobby(std::uint64_t lobby,const char* k,const char* v) override {net.lobbies[lobby].data[k]=v;}
 std::string lobby_data(std::uint64_t lobby,const char* k) override {if(!known.count(lobby))return {};auto it=net.lobbies.find(lobby);if(it==net.lobbies.end())return {};auto d=it->second.data.find(k);return d==it->second.data.end()?"":d->second;}
 void request_lobby(std::uint64_t lobby) override {if(asked.count(lobby))known.insert(lobby);asked.insert(lobby);}
 std::vector<std::uint64_t> lobby_members(std::uint64_t lobby) override {auto it=net.lobbies.find(lobby);return it==net.lobbies.end()?std::vector<std::uint64_t>{}:it->second.members;}
 std::uint64_t lobby_owner(std::uint64_t lobby) override {auto it=net.lobbies.find(lobby);return it==net.lobbies.end()?0:it->second.owner;}
};

static std::uint64_t clock_ms=1000;
static void run(std::initializer_list<steamrelay::Relay*> relays,int rounds=6,std::uint64_t stepMs=100){for(int i=0;i<rounds;++i){clock_ms+=stepMs;for(auto r:relays)r->step(clock_ms);Sleep(1);}}
static bool logged(const steamrelay::Relay& r,const char* text){for(const auto& l:r.lines)if(l.find(text)!=std::string::npos)return true;return false;}
static int drain(SOCKET s,std::vector<std::string>& got,sockaddr_in* from=nullptr){int n=0;char b[9000];for(;;){sockaddr_in f{};int len=sizeof(f);const int k=recvfrom(s,b,sizeof(b),0,reinterpret_cast<sockaddr*>(&f),&len);if(k<=0)break;got.emplace_back(b,k);if(from)*from=f;++n;}return n;}
static void send_to(SOCKET s,unsigned short port,const std::string& data){sockaddr_in a{};a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(INADDR_LOOPBACK);a.sin_port=htons(port);sendto(s,data.data(),static_cast<int>(data.size()),0,reinterpret_cast<sockaddr*>(&a),sizeof(a));}

// The relay thread in a DLL that is unloaded (the engine quits): parked by DllMain, the process goes on.
static void unload_check(const char* dll){
 HMODULE m=LoadLibraryA(dll);assert(m);
 auto start=reinterpret_cast<int(__cdecl*)()>(GetProcAddress(m,"worker_start"));auto ticks=reinterpret_cast<LONG(__cdecl*)()>(GetProcAddress(m,"worker_ticks"));
 assert(start&&ticks&&start()==1);Sleep(50);assert(ticks()>0);
 assert(FreeLibrary(m));assert(!GetModuleHandleA(dll));Sleep(200);   // a thread still running in the DLL would crash here
}
int main(int argc,char** argv){
 if(argc>1)unload_check(argv[1]);
 WSADATA w{};assert(WSAStartup(MAKEWORD(2,2),&w)==0);
 FakeNet net;net.befriend(1,2);net.befriend(1,4);   // 1 hosts; 2 and 4 are his friends; 3 is nobody's
 FakeSteam hs(net,1),fs(net,2),ss(net,3),os(net,4);steamrelay::Relay host(hs),buddy(fs),stranger(ss),other(os);
 SOCKET server=steamrelay::udp_local(0);assert(server!=INVALID_SOCKET);const unsigned short serverPort=steamrelay::udp_port(server);
 // The host opens a friends-only lobby with what the Join list shows.
 host.start_host(serverPort,4,"v0.12.0");host.set_info({{"sc","1"},{"map","s4_park_e0"},{"version","v0.12.0"},{"players","1"},{"max","4"}});
 run({&host},3);assert(host.hosting()&&host.lobby()&&logged(host,"lobby open")&&net.lobbies.at(host.lobby()).data.at("map")=="s4_park_e0");
 // The friend's list shows him; the stranger's does not (not a friend).
 buddy.listing(true,"v0.12.0");stranger.listing(true,"v0.12.0");run({&buddy,&stranger},1);assert(buddy.rows().empty());run({&buddy,&stranger},6);
 assert(buddy.rows().size()==1&&buddy.rows()[0].name=="player1"&&buddy.rows()[0].map=="s4_park_e0"&&buddy.rows()[0].players==1&&buddy.rows()[0].sameVersion&&!buddy.rows()[0].full&&stranger.rows().empty());
 // v0.12.1 (Katz: "the server browser should join with steam"): the server browser and Steam's Join Game connect to the
 // address Steam shows for a friend's game. That address finds the friend's lobby; another port, a stranger's game, a
 // lobby of another co-op version or a friend without a lobby does not (those connect by IP as before).
 net.servers[1]={0x5DB8D822u,std::uint16_t(27015)};net.servers[3]={0x01020304u,std::uint16_t(27015)};
 assert(buddy.game_at(0x5DB8D822u,27015,"v0.12.0")==host.lobby()&&buddy.game_at(0x5DB8D822u,27016,"v0.12.0")==0&&buddy.game_at(0x01020304u,27015,"v0.12.0")==0);
 assert(buddy.game_at(0x5DB8D822u,27015,"v0.11.0")==0&&stranger.game_at(0x5DB8D822u,27015,"v0.12.0")==0&&buddy.game_at(0,0,"v0.12.0")==0);
 // Join: lobby, link, ready. The friend's game gets its local port at once (v0.12.1: the connect from the server
 // browser goes there right away; the game retries its first packets until the link is up).
 buddy.join(host.lobby(),"v0.12.0");const unsigned short early=buddy.local_port();assert(early>=steamrelay::FriendPortBase);const int scansBefore=fs.scans;run({&host,&buddy},12);assert(fs.scans==scansBefore);
 assert(buddy.join_state()==steamrelay::JoinState::Ready&&buddy.local_port()==early&&host.friends_linked()==1&&logged(host,"a friend linked"));
 // The friend's game talks to the host's server and back, unchanged.
 SOCKET game=steamrelay::udp_local(0);send_to(game,buddy.local_port(),"\xff\xff\xff\xffgetchallenge steam\n");run({&host,&buddy},4,10);
 std::vector<std::string> atServer;sockaddr_in client{};assert(drain(server,atServer,&client)==1&&atServer[0]=="\xff\xff\xff\xffgetchallenge steam\n"&&client.sin_addr.s_addr==htonl(INADDR_LOOPBACK));
 sendto(server,"\xff\xff\xff\xff" "A00000000 12345",19,0,reinterpret_cast<sockaddr*>(&client),sizeof(client));run({&host,&buddy},4,10);
 std::vector<std::string> atGame;assert(drain(game,atGame)==1&&atGame[0]==std::string("\xff\xff\xff\xff" "A00000000 12345",19));
 assert(logged(host,"a friend entered the lobby; linking through Steam")&&logged(host,"hello from a friend in the lobby")&&logged(buddy,"the host reached us through Steam"));
 // A packet bigger than any GoldSrc packet is dropped; so is a flood past 3000 a second.
 {std::string big(steamrelay::MaxGamePacket+1,'x');fs.send(1,big.data(),static_cast<int>(big.size()),false,0);run({&host},1,1);atServer.clear();assert(drain(server,atServer)==0);
  for(int i=0;i<3100;++i)fs.send(1,"p",1,false,0);host.step(clock_ms);Sleep(20);atServer.clear();drain(server,atServer);assert(atServer.size()<=3000&&atServer.size()>2900);}
 // A stranger in the lobby is never linked; packets from him go nowhere.
 stranger.join(host.lobby(),"v0.12.0");run({&host,&stranger},12);
 assert(stranger.join_state()==steamrelay::JoinState::Refused&&stranger.join_problem().find("not on your Steam friends")!=std::string::npos&&host.friends_linked()==1);
 auto inLobby=[&](std::uint64_t who){const auto& m=net.lobbies.at(host.lobby()).members;return std::find(m.begin(),m.end(),who)!=m.end();};
 assert(!inLobby(3)&&stranger.local_port()==0);
 // A stranger who stays in the lobby (a modified game) and says hello anyway: the host still refuses him.
 net.lobbies.at(host.lobby()).members.push_back(3);run({&host},6);
 ss.send(1,"SCR1 hello v0.12.0",18,true,1);ss.send(1,"sneaky",6,false,0);run({&host},6);atServer.clear();assert(drain(server,atServer)==0&&host.friends_linked()==1&&logged(host,"not a Steam friend"));
 // A friend on another co-op version is told so and not linked.
 other.join(host.lobby(),"v0.11.0");run({&host,&other},12);
 assert(other.join_state()==steamrelay::JoinState::Refused&&other.join_problem()=="The host has co-op v0.12.0, you have v0.11.0."&&host.friends_linked()==1&&!inLobby(4)&&other.local_port()==0);
 // A friend silent for 30 s is dropped; one who says bye at once.
 run({&host},2,16000);assert(host.friends_linked()==0&&logged(host,"timed out"));
 buddy.stop_join();buddy.join(host.lobby(),"v0.12.0");run({&host,&buddy},12);assert(buddy.join_state()==steamrelay::JoinState::Ready&&host.friends_linked()==1);
 buddy.stop_join();run({&host},2);assert(host.friends_linked()==0&&logged(host,"left"));
 // The host stops: the lobby closes and a linked friend learns it.
 buddy.join(host.lobby(),"v0.12.0");run({&host,&buddy},12);assert(buddy.join_state()==steamrelay::JoinState::Ready);
 other.listing(true,"v0.12.0");run({&other},1);const int otherScans=os.scans;other.start_host(serverPort,4,"v0.12.0");run({&other},40);assert(os.scans==otherScans);
 // v0.12.1 review: the same server again keeps its lobby; restarted with another player count it opens a new one (Steam
 // keeps a lobby's member limit, and "full" counts from it).
 {const auto first=other.lobby();other.start_host(serverPort,4,"v0.12.0");run({&other},2);assert(other.lobby()==first);
  other.start_host(serverPort,2,"v0.12.0");run({&other},2);assert(other.lobby()&&other.lobby()!=first&&!net.lobbies.count(first));}
 other.stop_host();
 host.stop_host();run({&buddy},2);assert(buddy.join_state()==steamrelay::JoinState::Lost&&buddy.join_problem()=="The host stopped hosting."&&net.lobbies.empty());
 // v0.12.1 (Katz 2026-12-08, "stuck on joining": in the host's lobby, then 30 s of silence): when the host's game never
 // answers, the friend's log says what Steam knows of the link (numbers only).
 fs.status="relay network 100, session 2, end reason 0, last send error none";host.start_host(serverPort,4,"v0.12.0");run({&host},3);
 buddy.join(host.lobby(),"v0.12.0");run({&buddy},4);assert(buddy.join_state()==steamrelay::JoinState::Linking);
 run({&buddy},2,16000);assert(buddy.join_state()==steamrelay::JoinState::Lost&&logged(buddy,"RELAY link status: relay network 100, session 2, end reason 0, last send error none"));
 assert(logged(buddy,"RELAY linking: relay network 100, session 2"));   // v0.12.3: while it waits, not only at the end
 host.stop_host();run({&host,&buddy},2);for(auto& q:net.queues)q.clear();
 // v0.12.3 (Katz 2026-12-10: "it just says trying to connect through relay and never does"; 11 tries, never linked):
 // with Steam's session rule, and even when the host's AcceptSessionWithUser never takes, the link comes up: the host
 // says "hi" to each friend in his lobby, which accepts the friend's session from his side, and the friend answers with
 // his hello at once. While a link waits, both logs say what Steam knows of it every 5 s (a few lines).
 {net.strict=true;net.acceptWorks=false;net.open.clear();net.held.clear();hs.status="relay network 100, session 1, end reason 0, last send error none";
  host.start_host(serverPort,4,"v0.12.0");run({&host},3);buddy.stop_join();buddy.join(host.lobby(),"v0.12.0");run({&host,&buddy},20);
  assert(buddy.join_state()==steamrelay::JoinState::Ready&&host.friends_linked()==1);
  send_to(game,buddy.local_port(),"\xff\xff\xff\xffgetchallenge steam\n");run({&host,&buddy},4,10);atServer.clear();assert(drain(server,atServer)==1);
  buddy.stop_join();run({&host},2);host.stop_host();run({&host,&buddy},2);
  // The host never hears the friend (his messages are lost): the host's log says what Steam knows while it waits.
  net.open.clear();net.held.clear();host.lines.clear();host.start_host(serverPort,4,"v0.12.0");run({&host},3);
  buddy.join(host.lobby(),"v0.12.0");clock_ms+=10;buddy.step(clock_ms);assert(buddy.join_state()==steamrelay::JoinState::Linking);
  net.queues[1][1].clear();net.held.clear();net.strict=false;   // the friend's hello is lost, and he is not stepped again
  run({&host},8,1000);
  assert(host.friends_linked()==0&&logged(host,"RELAY waiting for a friend's link: relay network 100, session 1, end reason 0, last send error none"));
  int waiting=0;run({&host},40,1000);for(const auto& l:host.lines)waiting+=l.find("waiting for a friend's link")!=std::string::npos;assert(waiting==6);
  buddy.stop_join();host.stop_host();run({&host,&buddy},2);for(auto& q:net.queues)q.clear();net.held.clear();net.open.clear();net.acceptWorks=true;}
 // Nothing a relay logs names a player or an ID.
 for(const auto* r:{&host,&buddy,&stranger,&other})for(const auto& l:r->lines)assert(l.find("player")==std::string::npos||l.find("player in the lobby")!=std::string::npos);
 closesocket(game);closesocket(server);WSACleanup();
 // v0.12.0: the Steam Friends page's text (Join on the main menu): the marked game, 4 at most, Next to the IP box after the last.
 {using steamrelay::HostRow;std::vector<HostRow> rows;
  for(int i=0;i<6;++i){HostRow r;r.lobby=100+i;r.name="Friend"+std::to_string(i)+(i==0?"WithAVeryLongName":"");r.version="v0.12.0";r.players=1;r.maxPlayers=4;r.sameVersion=true;rows.push_back(r);}
  rows[1].full=true;rows[1].players=4;rows[2].sameVersion=false;rows[2].version="v0.11.2";
  std::string t=steamrelay::friends_page_text({},0,"","");assert(t.find("No Steam friend is hosting")!=std::string::npos&&t.find("Next: join by IP address")!=std::string::npos&&t.find("Join:")==std::string::npos);
  t=steamrelay::friends_page_text(rows,0,"","");
  assert(t.rfind("\nFriends hosting co-op:\n> Friend0WithAVe  1/4\n   Friend1  4/4 full\n   Friend2  1/4 v0.11.2\n   Friend3  1/4\n\nJoin: join the marked game\nNext: mark the next game\n",0)==0&&t.find("Friend4")==std::string::npos);
  t=steamrelay::friends_page_text(rows,5,"","");assert(t.find("> Friend5")!=std::string::npos&&t.find("   Friend2")!=std::string::npos&&t.find("Friend1")==std::string::npos&&t.find("Next: join by IP address")!=std::string::npos);   // the last 4
  t=steamrelay::friends_page_text(rows,3,"","");assert(t.find("   Friend1")!=std::string::npos&&t.find("> Friend3")!=std::string::npos&&t.find("   Friend4")!=std::string::npos&&t.find("Friend5")==std::string::npos);
  t=steamrelay::friends_page_text(rows,9,"","");assert(t.find("> Friend5")!=std::string::npos);   // a row that went away: the last one
  t=steamrelay::friends_page_text(rows,1,"The host has co-op v0.11.2, you have v0.12.0.","");assert(t.rfind("\nThe host has co-op\nv0.11.2, you have v0.12.0.\n   Friend0WithAVe  1/4\n> Friend1  4/4 full\n",0)==0);   // a note in place of the heading
  t=steamrelay::friends_page_text(rows,1,"","Friend1");assert(t=="\nJoining Friend1 through\nSteam...\n\nNext: stop and go back\n");
  for(const auto& page:{steamrelay::friends_page_text(rows,2,"That game is full.",""),steamrelay::friends_page_text({},0,"",""),steamrelay::friends_page_text(rows,0,"",rows[0].name)}){
   std::size_t lines=0,from=0;while(from<page.size()){const auto end=page.find('\n',from);assert(end!=std::string::npos&&end-from<=28);++lines;from=end+1;}assert(lines<=10);}
  // v0.12.1 (Katz's crash, 2026-12-08: vgui.dll+0x20CBC with a friend hosting): the game's panel font crashes on a byte
  // above 127, and Steam names are UTF-8 (here a tag character and a right-to-left isolate). The page is plain ASCII.
  std::vector<HostRow> named(2,rows[0]);named[0].name="\xF3\xA0\x81\xB3" "Bob\xE2\x81\xA7";named[1].name="\xE5\xA4\xA7\xE5\x90\x8D";named[1].sameVersion=false;named[1].version="v0.1\xC3\xA9";
  const auto page=steamrelay::friends_page_text(named,0,"","");assert(page.find("> Bob  1/4\n")!=std::string::npos&&page.find("   Steam friend  1/4 v0.1\n")!=std::string::npos);
  for(const auto& p:{page,steamrelay::friends_page_text(named,1,"The host has co-op v\xC3\xA9.",""),steamrelay::friends_page_text(named,0,"",named[0].name),steamrelay::friends_page_text(named,0,"",named[1].name)})
   for(const unsigned char c:p)assert(c=='\n'||(c>=0x20&&c<0x7f));
  assert(steamrelay::friends_page_text(named,0,"",named[1].name).find("Joining Steam friend")!=std::string::npos);}
 std::puts("PASS relay fixture: friends-only lobby with the Join list data, friend list rows, link and game packets both ways over loopback, oversized and flooding packets dropped, stranger in the lobby refused, other version refused, 30 s timeout, bye, host stop (the bye arrives although the session is closed), refused players leave the lobby, the list stops while joining or hosting, the relay thread parked when its DLL is unloaded, the Steam Friends page text (4 games around the marked one, short lines); v0.12.3: Steam's session rule (a message waits for an accept or a reply), the link comes up when the host's accept never takes (the host says hi first), link status every 5 s while a link waits. No Steam or game.");
 return 0;
}
