// ("patch" stays out of this file and exe name: Windows treats such an exe as an installer and refuses to run it unelevated.)
// The patch lists against the real game files, read as bytes and never loaded.
// v0.7.2: one wrong address in the 5-slot save patches turned the whole co-op
// menu off in the game ("MENU co-op menu off: unexpected bytes at 101442B4") in
// v0.6.3 to v0.7.1, which the fake images of the other suites cannot show.
#define _CRT_SECURE_NO_WARNINGS
#include "adapter.cpp"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
using namespace rc4;
namespace {
std::vector<unsigned char> mapped(const std::filesystem::path& path){
 std::ifstream in(path,std::ios::binary);std::vector<unsigned char> file((std::istreambuf_iterator<char>(in)),std::istreambuf_iterator<char>());
 auto dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(file.data());auto nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(file.data()+dos->e_lfanew);
 std::vector<unsigned char> image(nt->OptionalHeader.SizeOfImage);std::memcpy(image.data(),file.data(),nt->OptionalHeader.SizeOfHeaders);
 auto section=IMAGE_FIRST_SECTION(nt);
 for(unsigned i=0;i<nt->FileHeader.NumberOfSections;++i,++section)if(section->SizeOfRawData)std::memcpy(image.data()+section->VirtualAddress,file.data()+section->PointerToRawData,section->SizeOfRawData);
 return image;
}
void apply(const char* name,const std::vector<ClientPatch>& list,std::vector<unsigned char>& image,bool undo=false){
 auto use=list;if(undo)for(auto& p:use)std::swap(p.from,p.to);
 std::string why;const int result=patch_apply(use,image.data(),image.size(),ClientPreferredBase,why);
 if(result!=1){std::printf("FAIL %s%s: result %d %s\n",name,undo?" (undo)":"",result,why.c_str());std::exit(1);}
}
}
int main(int argc,char** argv){
 if(argc<2||!std::filesystem::is_regular_file(std::filesystem::path(argv[1])/"cl_dlls"/"client.dll")){std::puts("SKIP patch lists: no game folder given");return 0;}
 const std::filesystem::path game=argv[1];
 auto client=mapped(game/"cl_dlls"/"client.dll");
 // v0.12.8, teammates' flashlights: the function they sit in (the loop's start after the nop, the beam's "mulss"), and the -3.0.
 {auto own=client;const auto at=[&](std::uint32_t va,std::vector<unsigned char> want){return std::equal(want.begin(),want.end(),own.begin()+(va-ClientPreferredBase));};
  if(!at(0x1006528F,{0x89,0x45,0xf4})||!at(0x100652A0,{0x50,0xff,0x15})||!at(0x1006562B-5,{0xff,0x75,0xf4})||!at(0x1006559C,{0xf3,0x0f,0x59,0x05})||!at(0x1013EFA4,{0x00,0x00,0x40,0xc0})){std::puts("FAIL teammate light addresses");return 1;}
  // v0.13.1: StudioDrawPlayer loads his interpolated pitch into xmm0 (1008DB5C), keeps the entity in eax for the replaced store
  // (1008DB83) and reloads it after it (1008DB90); nothing between them writes xmm0. The beam's three reads after the patch:
  // pitch from syncbase, yaw and roll from the drawn angles.
  if(!at(0x1008DB5C,{0xf3,0x0f,0x10,0x80,0x54,0x0b,0x00,0x00,0xc7,0x80,0x54,0x0b})||!at(0x1008DB6E,{0x8b,0x43,0x30,0xf3,0x0f,0x11,0x85})||!at(0x1008DB83,{0x8b,0x43,0x30})||!at(0x1008DB90,{0x8b,0x43,0x30})){std::puts("FAIL teammate light pitch store");return 1;}
  apply("teammate_light_patches",teammate_light_patches(),own);
  if(!at(0x1008DB86,{0xf3,0x0f,0x11,0x80,0xa0,0x0b,0x00,0x00,0x66,0x90,0x8b,0x43,0x30})||!at(0x10065594,{0xf3,0x0f,0x10,0x83,0xa0,0x0b,0x00,0x00})||!at(0x10065577,{0xf3,0x0f,0x10,0x83,0x58,0x0b,0x00,0x00})||!at(0x10065587,{0xf3,0x0f,0x10,0x83,0x5c,0x0b,0x00,0x00})){std::puts("FAIL teammate light after the patch");return 1;}}
 // In the order the game runs them: the co-op menu first, then each box and the hold on top of it.
 apply("client_patches",client_patches(),client);
 for(const auto& [name,list]:std::vector<std::pair<const char*,std::vector<ClientPatch>>>{{"join_box_patches",join_box_patches()},{"model_box_patches",model_box_patches()},{"menu_hold_patches",menu_hold_patches()}}){apply(name,list,client);apply(name,list,client,true);}
 // The picture name the model box changes per model must be there too.
 apply("model box picture",{{ModelBoxPicture,client_text(ModelBoxPictureShipped,ModelBoxPictureBytes),client_text("gfx/vgui/sc_mb0.tga",ModelBoxPictureBytes),false}},client);
 // v0.9 team HUD (qol-runtime.hpp): the list line, the list switch and every address the adapter reads.
 apply("team list line",{{TeamLineVa,team_line_shipped(ClientPreferredBase),team_line_ours(ClientPreferredBase,0x20000000),false}},client);
 for(const std::uint32_t to:{TeamAlways,TeamNever}){apply("team list switch",{{TeamListPattern,client_dword(TeamFour),client_dword(to),false}},client);apply("team list switch",{{TeamListPattern,client_dword(TeamFour),client_dword(to),false}},client,true);}
 auto bytes_at=[&](std::uint32_t va,const std::vector<unsigned char>& want){return va>=ClientPreferredBase&&va-ClientPreferredBase+want.size()<=client.size()&&std::equal(want.begin(),want.end(),client.begin()+(va-ClientPreferredBase));};
 const std::vector<std::pair<std::uint32_t,std::vector<unsigned char>>> reads{
  {TeamFour,{'4',0}},{TeamNever,client_text("%s - Health %i - Ping %d",25)},{TeamPlainFormatVa,{'%','s',0}},
  {0x1003C9DF,{0x83,0xc3,0x14}},                                                                                      // g_PlayerInfoList rows: add ebx,14h
  {0x1003C80C,{0x8b,0x85,0x98,0xfd,0xff,0xff,0xff,0x34,0x30}},                                                          // (before the line patch: health from the HUD's own array)
  {0x10079156,{0xa1,0x00,0x26,0x1b,0x10,0x85,0xc0,0x74,0x63,0x8b,0x88,0x04,0x14,0x00,0x00,0x85,0xc9,0x74,0x59,0x8b,0x01,0x8b,0x40,0x28}}};   // gViewPort->m_pRECBInventory->isVisible
 auto shipped=mapped(game/"cl_dlls"/"client.dll");
 for(const auto& [va,want]:reads){const bool ok=va>=0x1003C807&&va<0x1003C823?std::equal(want.begin(),want.end(),shipped.begin()+(va-ClientPreferredBase)):bytes_at(va,want);if(!ok){std::printf("FAIL team HUD read at %08X\n",va);return 1;}}
 auto ui=mapped(game/"cl_dlls"/"GameUI.dll");apply("gameui_patches",gameui_patches(),ui);
 auto server=mapped(game/"cl_dlls"/"hl.dll");apply("ammo_limit_patches",ammo_limit_patches(),server);
 // v0.10 (qol2-runtime.hpp): the player fields the adapter reads and writes, at the code that uses them.
 for(const auto& [va,want]:std::vector<std::pair<std::uint32_t,std::vector<unsigned char>>>{
   {0x10019F94,{0x8a,0x8a,0xe9,0x1e,0x00,0x00}},                         // dodgetoggle: m_bDodgeDisabled +0x1EE9
   {0x100E9290,{0xf3,0x0f,0x11,0x87,0xd4,0x03,0x00,0x00}},               // MultiplayerKilled: m_flCoopRespawnDelayTime +0x3D4
   {0x100E92A9,{0xf3,0x0f,0x11,0x87,0xd0,0x03,0x00,0x00}},               // m_flNextDeadNotifyTime +0x3D0
   {0x100E92CB,{0xd9,0x9f,0x2c,0x1f,0x00,0x00}},                         // m_flDeadAutoReviveTime +0x1F2C
   {0x100195CA,{0xc7,0x80,0xa0,0x1e,0x00,0x00,0x02,0x00,0x00,0x00}}})    // freeze 768: m_iUsingComputerOrPhone +0x1EA0 = 2 (v0.9)
  if(va-ClientPreferredBase+want.size()>server.size()||!std::equal(want.begin(),want.end(),server.begin()+(va-ClientPreferredBase))){std::printf("FAIL hl.dll field use at %08X\n",va);return 1;}
 // The spray pass reads engine data, wraps an SDK callback, and never calls a private game function.
 assert(sha_file((game.parent_path()/L"hw.dll").wstring())==SprayHwSha);
 auto hardware=mapped(game.parent_path()/"hw.dll");
 const std::vector<unsigned char> poolRef{0x68,0x00,0xc0,0x01,0x00,0x6a,0x00,0x68,0x90,0xbd,0x3a,0x02};
 assert(std::equal(poolRef.begin(),poolRef.end(),hardware.begin()+(0x01D6F7F2-SprayHwBase)));
 const std::vector<unsigned char> sdkRef{0xff,0x15,0x38,0x9c,0xfb,0x02};
 assert(std::equal(sdkRef.begin(),sdkRef.end(),hardware.begin()+(0x01D22D6C-SprayHwBase)));
 // v0.12.1 (testers: Steam friends saw the host's game in the server browser, and connecting said it was LAN only):
 // with sv_lan 1 (the relay) the engine's address check (01DD8E02, its only caller 01DD9906 refuses with "LAN servers
 // are restricted to local clients (class C)") lets in only the host's own /16 and private addresses. Patched, its
 // sv_lan branch jumps to its own "mov eax,1" (allowed); sv_lan 0 keeps the game's checks.
 {auto lan=hardware;apply("engine_lan_patches",engine_lan_patches(),lan);const std::size_t at=0x01DD8E47-SprayHwBase;
  assert(lan[at]==0xEB&&at+2+lan[at+1]==0x01DD8E8E-SprayHwBase);
  const std::vector<unsigned char> allowed{0xb8,0x01,0x00,0x00,0x00,0xeb,0x02,0x33,0xc0,0x5f,0x5e,0x5d,0xc3};
  assert(std::equal(allowed.begin(),allowed.end(),lan.begin()+(0x01DD8E8E-SprayHwBase)));
  const std::vector<unsigned char> svLanBranch{0xd9,0x05,0x24,0xa0,0xec,0x01,0xd8,0x1d,0x84,0xc3,0xe8,0x01,0xdf,0xe0,0xf6,0xc4,0x40,0x75,0x4e};   // sv_lan==0: to "xor eax,eax"
  assert(std::equal(svLanBranch.begin(),svLanBranch.end(),lan.begin()+(0x01DD8E34-SprayHwBase)));
  const std::vector<unsigned char> refusal{0xe8,0xf7,0xf4,0xff,0xff,0x83,0xc4,0x08,0x85,0xc0,0x75,0x19,0x68,0xb0,0xb2,0xec,0x01};
  assert(std::equal(refusal.begin(),refusal.end(),lan.begin()+(0x01DD9906-SprayHwBase)));
  apply("engine_lan_patches",engine_lan_patches(),lan,true);assert(std::equal(lan.begin(),lan.end(),hardware.begin()));}
 std::puts("PASS engine LAN check: with sv_lan 1 every address may join; sv_lan 0 unchanged");
 // v0.12.1 (Katz: "the server browser should join with steam"): relay-runtime.hpp relay_connect_hook swaps the handler
 // of the engine's "connect" command in its command list (head ConnectCommandList; nodes {next, name, function}) and
 // reads the address the way the handler does (Cmd_Args, the engine's pfnCmd_Args, slot 82).
 {const auto at=[&](std::uint32_t va,const std::vector<unsigned char>& want){return std::equal(want.begin(),want.end(),hardware.begin()+(va-SprayHwBase));};
  assert(at(ConnectCommandName,{'c','o','n','n','e','c','t',0}));
  const std::vector<unsigned char> registration{0x68,0xdd,0x1c,0xd3,0x01,0x68,0x50,0xe4,0xea,0x01,0xe8};   // push handler; push "connect"; call Cmd_AddCommand
  assert(ConnectCommandHandler==0x01D31CDD&&ConnectCommandName==0x01EAE450&&at(0x01D3422D,registration));
  assert(at(0x01D44F44,{0xa1,0x90,0xb2,0x06,0x02})&&ConnectCommandList==0x0206B290);   // Cmd_AddCommand walks the list from its head
  assert(at(0x01D44F51,{0x8b,0x11})&&at(0x01D44F5F,{0x8b,0x48,0x04})&&at(0x01D44FB9,{0x89,0x51,0x08}));   // next +0, name +4, function +8
  assert(at(0x01D31D36,{0xe8,0xf1,0x2f,0x01,0x00}));                                                          // the handler: Cmd_Args (01D44D2C)
  assert(load<std::uint32_t>(hardware.data(),0x01ECEE60-SprayHwBase)==0x01D44D2C&&load<std::uint32_t>(hardware.data(),0x01ECEE64-SprayHwBase)==0x01D44CFE);}   // engine table: Cmd_Args, then Cmd_Argv
 {std::uint32_t ip=0;std::uint16_t port=0;
  assert(connect_address("203.0.113.34:27016",ip,port)&&ip==0xCB007122u&&port==27016);
  assert(connect_address(" \"10.0.0.2\" ",ip,port)&&ip==0x0A000002u&&port==27015);
  for(const char* bad:{"host.example:27015","1.2.3","1.2.3.4.5","256.1.1.1","1.2.3.4:","1.2.3.4:70000","1..3.4","","1.2.3.4x"})assert(!connect_address(bad,ip,port));}
 std::puts("PASS engine connect command: handler, name and list layout as the connect hook expects");
 const std::vector<unsigned char> passGuard{0x83,0x3d,0x48,0x6b,0x55,0x10,0};
 assert(std::equal(passGuard.begin(),passGuard.end(),shipped.begin()+0x93cf0));
 // Independent retail API initializer: nested callback parameters are not table fields.
 for(const auto& getter:std::vector<std::pair<std::size_t,std::uint32_t>>{{SprayCvarSlot,0x01D21A5E},{SprayEntitySlot,0x01D23831},{SprayClockSlot,0x01D23868},{SprayLevelSlot,0x01D23BFB}})
  assert(load<std::uint32_t>(hardware.data(),0x01EA9A90-SprayHwBase+getter.first*4)==getter.second);
 assert(load<std::uint32_t>(hardware.data(),0x01EA9A90-SprayHwBase+76*4)==0x01D23C40); // recorded crash: SetScreenFade + 0x1f
 std::puts("PASS real client API getters: entity 53, time 54, level 74; fade setter 76 is never used as a getter");
 std::puts("PASS spray engine pool, public SDK callback and render-pass guard pins");
 std::puts("PASS patch lists: every patch fits the real client.dll, GameUI.dll and hl.dll");
 return 0;
}
