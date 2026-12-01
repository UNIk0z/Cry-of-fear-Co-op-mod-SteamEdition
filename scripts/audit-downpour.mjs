// DownPour map audit (Claude, 2026-12-01; docs/DOWNPOUR_DESIGN.md): what the storm does on each served map.
// The game's client rain (decomp cl_dll/rain.cpp ProcessRain) starts every drop at ONE height (RainData
// globalHeight), at a random x/y within distFromPlayer of the local player, and traces it down with the point hull
// (EV_SetTraceHull 2, pm hulls[0]) to the first solid surface; a drop that starts in solid is skipped, one that
// starts in the sky brush or in open air falls. One height for a whole map failed (Katz, first v0.10.10 build: no
// rain on s4_start, whose start area lies under rock at the map's one height), so downpour-runtime.hpp now picks the
// height for each player where he is (downpour_rain_scan). This audit gives each map its flags:
//  - Sky: the map has sky leaves and is not one the story keeps underground (UNDERGROUND, by name): rain, flashes;
//  - OwnWeather: a rain_settings and a rain_modify without a name (the game makes those constant, effects.cpp
//    CRainModify::Spawn) with drops: the map's own rain or snow falls in co-op, so it stays. A named rain_modify
//    never starts in co-op (CRainModify::Use refuses multiplayer), so those maps get DownPour's rain;
//  - Snow: the map's rain_settings asks for snow (m_iMode 1): DownPour's weather there is snow, as the map's;
//  - RainLoops: an ambient_generic plays a rain loop from the start (not "start silent"): no DownPour rain bed.
// coop-runtime.hpp has no copy: downpour-runtime.hpp StormMaps is this audit's table (tests/downpour.test.mjs).
// Usage: audit-downpour.mjs SERVED_MAPS_DIR [OUTPUT_JSON]
import fs from 'node:fs';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {decodeBsp} from './bsp.mjs';

export const UNDERGROUND=/^(cof_campaign_story4|s4_nightmare|s4_down|s4_(f?sewer|avlopp|subtunnel|subway|basement|attic|trainride|trainscene))/;
export const FLAGS={Sky:1,OwnWeather:2,Snow:4,RainLoops:8};
const value=(e,k)=>e.pairs.find(p=>p[0]===k)?.[1];

export function hasSky(bytes){
 const bsp=decodeBsp(bytes),l=bsp.lumps[10],leaves=bytes.subarray(l.offset,l.offset+l.length);
 for(let i=0;i<leaves.length;i+=28)if(leaves.readInt32LE(i)===-6)return true;
 return false;
}
export function auditMap(name,bytes){
 const entities=decodeBsp(bytes).entities,of=c=>entities.filter(e=>value(e,'classname')===c);
 const settings=of('rain_settings')[0],sky=!UNDERGROUND.test(name)&&(hasSky(bytes)||!!settings);
 const own=!!settings&&of('rain_modify').some(e=>!value(e,'targetname')&&Number(value(e,'m_iDripsPerSecond'))>0);
 const loops=of('ambient_generic').some(e=>!(Number(value(e,'spawnflags'))&16)&&/(^|\/)rain[^/]*\.wav$/i.test(value(e,'message')||''));
 const flags=(sky?FLAGS.Sky:0)|(own?FLAGS.OwnWeather:0)|(settings&&value(settings,'m_iMode')==='1'?FLAGS.Snow:0)|(loops?FLAGS.RainLoops:0);
 return {map:name,flags,fog:of('env_fog').length>0};
}
export function main(argv=process.argv.slice(2)){
 const [dir,out]=argv;if(!dir)throw new Error('usage: audit-downpour.mjs SERVED_MAPS_DIR [OUTPUT_JSON]');
 const maps=fs.readdirSync(dir).filter(n=>n.endsWith('.bsp')).sort().map(n=>auditMap(n.slice(0,-4),fs.readFileSync(path.join(dir,n))));
 // The table: every campaign map with a flag (the title map is not played).
 const storm=maps.filter(m=>m.flags&&m.map!=='cof_campaign_story4').map(m=>({map:m.map,flags:m.flags}));
 const report={maps:maps.length,storm,fog:maps.filter(m=>m.fog).map(m=>m.map)};
 if(out)fs.writeFileSync(out,JSON.stringify(report,null,1));
 return report;
}
if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
 const r=main(),n=f=>r.storm.filter(m=>m.flags&f).length;
 console.log(`${r.maps} maps; ${r.storm.length} in the table; sky ${n(1)}; own weather ${n(2)}; snow ${n(4)}; rain loops ${n(8)}; DownPour rain ${r.storm.filter(m=>(m.flags&3)===1).length}`);
}
