// v0.14.2 (2026-12-23; Katz's playtest list of 2026-12-23).
import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {V0141_PARENT} from '../scripts/package-state-rc4.mjs';
const read=p=>fs.readFileSync(new URL('../'+p,import.meta.url),'utf8');

test('v0.14.2: the playtest fixes run where the game needs them',()=>{
 const adapter=read('native/rc4/adapter.cpp');
 assert.ok(adapter.includes('if(world)melee_damage_world();')&&adapter.indexOf('melee_damage_world();')<adapter.indexOf('native<int(__cdecl*)(Edict*)>(1)(e)'));   // before the game rules read skill.cfg's values
 for(const frame of ['plates_frame();','follow_frame();','wheelchair_frame();'])assert.ok(adapter.includes(frame),frame);
 assert.ok(read('native/rc4/downpour-runtime.hpp').includes('constexpr float MeleeBoost=1.5f;'));
});

test('v0.14.2 package: v0.14.1 is the parent, its own README and start page',()=>{
 const pack=read('scripts/package-state-rc4.mjs');assert.equal(V0141_PARENT,'29f463464c6d91a3615eeaea83254d675b707fbcf7983f6f64d0a0158b29d209');
 assert.ok(pack.includes("v0142=args[6]==='v0142',v0141=args[6]==='v0141'||v0142,")&&pack.includes("id:'v0.14.2',version:'v0.14.2',parentCatalog:V0141_PARENT"));
 assert.equal(pack.split('(v0142?V0141_PARENT:v0141?V0140_PARENT:').length,3);
 assert.ok(read('docs/V0142_RELEASE.md').startsWith('# Cry of Fear co-op v0.14.2')&&read('docs/V0142_START.md').includes('"Cry of Fear Co-op v0.14.2.zip"'));
 assert.ok(read('native/rc4/relay-runtime.hpp').includes('CoopVersion="v0.14.2"')&&read('native/rc4/session-runtime.hpp').includes('MenuCredit="Co-op mod v0.14.2 developed by'));
});
