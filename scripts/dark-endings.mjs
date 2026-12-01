// DownPour's dark copies of the day endings (Katz 2026-12-01: "on the ending maps ... no day maps but rather turn them
// into rainy thundery and dark maps ... if we need to copy the map and change the lighting ... do so"). Each copy,
// <map>_dp, is the served map with its lightmaps dimmed to about a third and tinted a little blue. The install plan is
// the served map's own plan plus a "lighting" step: byte ranges of the lighting lump and an RGB scale (/256), applied
// by both installers to the map they build from the player's own game files, so no map data is shipped. The ranges
// are every lightmap block of every face except the bump light directions (CoF client gl_renderer.h
// BUMP_LIGHTVECS_STYLE 63, read as vectors, not light), found from the faces' texture extents as the engine computes
// them (CalcSurfaceExtents); the blocks must tile the lighting lump exactly or the build stops. The 3D sky marker and
// the sun for models are handled at run time on the copy (downpour-runtime.hpp downpourDark).
import crypto from 'node:crypto';
import {decodeBsp} from './bsp.mjs';

export const DARK_ENDINGS=['s4_ending1_e0','s4_ending1_e1','s4_ending2_e0','s4_ending2_e1','s4_ending3_e0','s4_ending3_e1','s4_ending4_e0','s4_ending4_e1','s4_ending5_e0','s4_ending5_e1'];
export const DARK_SCALE=[87,95,118];   // red, green, blue out of 256: day lightmaps (mean 78) to about the asylum's night (32)
export const LIGHT_VECTORS_STYLE=63;
const sha256=b=>crypto.createHash('sha256').update(b).digest('hex');

export function lightingRanges(bytes){
 const bsp=decodeBsp(bytes),lump=i=>bsp.lumps[i],at=i=>lump(i).offset;
 const light=lump(8),faces=lump(7),tex=lump(6),verts=at(3),edges=at(12),surf=at(13);
 const f32=o=>bytes.readFloatLE(o),vertex=(i)=>[f32(verts+i*12),f32(verts+i*12+4),f32(verts+i*12+8)];
 const blocks=[];
 for(let f=0;f<faces.length/20;f++){
  const o=faces.offset+f*20,first=bytes.readInt32LE(o+4),count=bytes.readUInt16LE(o+8),ti=bytes.readUInt16LE(o+10),lightofs=bytes.readInt32LE(o+16);
  if(lightofs<0)continue;
  const styles=[0,1,2,3].map(k=>bytes[o+12+k]).filter(s=>s!==255);if(!styles.length)continue;
  const t=tex.offset+ti*40,size=[];
  for(let j=0;j<2;j++){
   let lo=Infinity,hi=-Infinity;
   for(let e=0;e<count;e++){const se=bytes.readInt32LE(surf+(first+e)*4),edge=edges+Math.abs(se)*4,vi=se>=0?bytes.readUInt16LE(edge):bytes.readUInt16LE(edge+2),v=vertex(vi);
    const val=v[0]*f32(t+j*16)+v[1]*f32(t+j*16+4)+v[2]*f32(t+j*16+8)+f32(t+j*16+12);if(val<lo)lo=val;if(val>hi)hi=val;}
   size.push(Math.ceil(Math.fround(hi)/16)-Math.floor(Math.fround(lo)/16)+1);   // the engine's float
  }
  const block=size[0]*size[1]*3;
  styles.forEach((style,k)=>blocks.push({start:light.offset+lightofs+k*block,length:block,style}));
 }
 // The blocks must tile the lump: else the extents are not the engine's and the map is left alone.
 blocks.sort((a,b)=>a.start-b.start);let next=light.offset;const seen=new Set();
 for(const b of blocks){if(seen.has(b.start))continue;seen.add(b.start);if(b.start!==next)throw Error(`lightmap blocks do not tile the lighting lump at ${b.start} (expected ${next})`);next=b.start+b.length;}
 if(next!==light.offset+light.length)throw Error(`lightmap blocks end at ${next}, the lump at ${light.offset+light.length}`);
 const ranges=[];for(const b of blocks){if(b.style===LIGHT_VECTORS_STYLE||ranges.length&&ranges.at(-1)[0]===b.start)continue;const last=ranges.at(-1);if(last&&last[0]+last[1]===b.start)last[1]+=b.length;else ranges.push([b.start,b.length]);}
 return {lump:[light.offset,light.length],ranges,kept:blocks.filter(b=>b.style===LIGHT_VECTORS_STYLE).length};
}

export function darken(bytes,ranges,scale=DARK_SCALE){
 const out=Buffer.from(bytes);
 for(const [start,length] of ranges)for(let i=0;i<length;i++)out[start+i]=(out[start+i]*scale[i%3])>>8;
 return out;
}

// The copy's plan: the served map's plan, its own name, the lighting step, the darkened map's hash and size.
export function darkPlan(basePlan,servedBytes){
 const {ranges}=lightingRanges(servedBytes),bytes=darken(servedBytes,ranges);
 const plan={...basePlan,map:basePlan.map+'_dp',outputSha256:sha256(bytes),fileBytes:bytes.length,lighting:{scale:DARK_SCALE,ranges}};
 return {plan,bytes};
}
