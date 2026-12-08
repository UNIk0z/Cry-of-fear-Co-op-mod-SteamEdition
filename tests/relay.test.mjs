// v0.12.0 Steam relay (native/rc4/relay.hpp, relay-runtime.hpp; adapted from CoFLink by Mhdshehri, MIT). The core runs
// in the native fixture test-relay.cpp; these check the wiring, the credits and, where the Steamworks SDK headers are
// on this PC (STEAMWORKS_SDK, or Unreal Engine's copy), every interface slot the adapter calls against the headers:
// a wrong slot would call the wrong Steam function inside the game.
import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import path from 'node:path';

const read=p=>fs.readFileSync(new URL('../'+p,import.meta.url),'utf8');
const runtime=read('native/rc4/relay-runtime.hpp'),core=read('native/rc4/relay.hpp'),adapter=read('native/rc4/adapter.cpp');

test('the relay is credited and wired into the adapter',()=>{
 assert.ok(core.includes('Adapted from CoFLink by Mhdshehri (MIT license, github.com/Mhdshehri/coflink)'));
 assert.ok(adapter.includes('#include "relay-runtime.hpp"')&&adapter.includes('relay_register();install_id_announce();')&&adapter.includes('downpour_frame();relay_frame();')&&adapter.includes('if(world)relay_world_spawned();'));
 assert.ok(runtime.includes('netUtils_->SetConfigValue(104,1,0,1,&zero);'));   // relay only: no direct connections, no IP shared
 assert.ok(read('native/rc4/session-runtime.hpp').includes('std::string(cvar_value("sc_friends")!=0?"sv_lan 1;":"sv_lan 0;")'));
 assert.ok(read('native/rc4/test.ps1').includes("@{name='relay';sources=@('test-relay.cpp');extra=@()}"));
});

test('the relay thread never outlives the adapter DLL and never stalls the game',()=>{
 // The engine unloads the adapter when it quits: DllMain parks the thread first (native fixture: test-relay-worker.cpp).
 assert.ok(adapter.includes('if(reason==DLL_PROCESS_DETACH){rc4::relay_shutdown(reserved==nullptr);'));
 assert.ok(runtime.replaceAll('\r\n','\n').includes('void relay_shutdown(bool unloading){\n if(unloading&&connectHook.slot){*connectHook.slot=connectHook.original;connectHook={};}\n if(unloading&&relayRuntime.worker.running())relayRuntime.worker.park();\n}'));
 assert.ok(!runtime.includes('std::thread')&&!runtime.includes('unique_ptr'));   // no detached thread, no core destructor at process end
 assert.ok(runtime.includes('if(relayRuntime.steam.alive())'));                  // no Steam calls after the game shut Steam down
 assert.ok(runtime.includes('std::unique_lock<std::mutex> guard(r.lock,std::try_to_lock);if(!guard.owns_lock())return;'));
 // Back at the menu after a relay join: out of the host's lobby.
 assert.ok(runtime.includes('if(relayRuntime.connectSent){relayRuntime.connectSent=false;relayRuntime.core->stop_join();}'));
});

// The slots relay-runtime.hpp declares: class name -> [[slot, method]].
function declared(){
 const out={};
 for(const m of runtime.matchAll(/class (\w+) \{public:([\s\S]*?)\};/g)){
  let slot=0;const list=[];
  for(const t of m[2].matchAll(/SC_PAD\(\d+\)|virtual [^(]*?(\w+)\(/g)){if(t[0].startsWith('SC_PAD')){++slot;continue;}list.push([slot++,t[1]]);}
  out[m[1]]=list;
 }
 return out;
}
function sdkDir(){
 const c=[process.env.STEAMWORKS_SDK,'C:/Program Files/Epic Games/UE_5.6/Engine/Source/ThirdParty/Steamworks/Steamv157/sdk/public/steam'].filter(Boolean);
 return c.find(d=>fs.existsSync(path.join(d,'isteamclient.h')));
}
function headerSlots(dir,file,cls){
 const text=fs.readFileSync(path.join(dir,file),'utf8').split(String.fromCharCode(13)).join('');const start=text.indexOf('\nclass '+cls+'\n');assert.ok(start>=0,cls);
 const body=text.slice(start,text.indexOf('\n};',start));
 return [...body.matchAll(/virtual [^(;]*?(\w+)\s*\(/g)].map(v=>v[1]);
}
test('every Steam interface slot the adapter calls matches the Steamworks SDK headers',{skip:!sdkDir()&&'Steamworks SDK headers not on this PC'},()=>{
 const dir=sdkDir(),ours=declared();
 const map={Client012:['isteamclient.h','ISteamClient'],User023:['isteamuser.h','ISteamUser'],Friends017:['isteamfriends.h','ISteamFriends'],Matchmaking009:['isteammatchmaking.h','ISteamMatchmaking'],
  Utils010:['isteamutils.h','ISteamUtils'],NetMessages002:['isteamnetworkingmessages.h','ISteamNetworkingMessages'],NetUtils004:['isteamnetworkingutils.h','ISteamNetworkingUtils']};
 for(const [cls,[file,sdk]] of Object.entries(map)){
  const slots=headerSlots(dir,file,sdk);assert.ok(ours[cls]?.length,cls);
  for(const [slot,name] of ours[cls])assert.equal(slots[slot],name,`${cls} slot ${slot}`);
 }
 // The interface versions asked for are the headers' own.
 for(const [file,define,version] of [['isteamuser.h','STEAMUSER_INTERFACE_VERSION','SteamUser023'],['isteamfriends.h','STEAMFRIENDS_INTERFACE_VERSION','SteamFriends017'],['isteammatchmaking.h','STEAMMATCHMAKING_INTERFACE_VERSION','SteamMatchMaking009'],
  ['isteamutils.h','STEAMUTILS_INTERFACE_VERSION','SteamUtils010'],['isteamnetworkingmessages.h','STEAMNETWORKINGMESSAGES_INTERFACE_VERSION','SteamNetworkingMessages002'],['isteamnetworkingutils.h','STEAMNETWORKINGUTILS_INTERFACE_VERSION','SteamNetworkingUtils004']]){
  assert.ok(fs.readFileSync(path.join(dir,file),'utf8').includes(`#define ${define} "${version}"`),version);assert.ok(runtime.includes(`"${version}"`),version);
 }
});
