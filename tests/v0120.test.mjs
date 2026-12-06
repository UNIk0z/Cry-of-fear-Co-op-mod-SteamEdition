// v0.12.0 (2026-12-06): v0.11.2 plus the Steam relay, Steam-account saves, the DownPour storm and textures, enemies x1.1
// and the limp option (docs/V0120_RELEASE.md). The behaviour runs in the native fixtures and tests/downpour.test.mjs.
import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {V0112_PARENT,V09_DEFAULTS} from '../scripts/package-state-rc4.mjs';

const read=p=>fs.readFileSync(new URL('../'+p,import.meta.url),'utf8');

test('v0.12.0 package: the delivered v0.11.2 is the parent, its own README and start page, menu credit',()=>{
 assert.equal(V0112_PARENT,'9e31115acff21140417c3048358a26a220e5900439cd39ed00c2083801f0f47a');
 const pack=read('scripts/package-state-rc4.mjs');
 assert.ok(pack.includes("v0120=args[6]==='v0120',v0112=args[6]==='v0112'||v0120,")&&pack.includes("id:'v0.12.0',version:'v0.12.0',parentCatalog:V0112_PARENT"));
 assert.ok(pack.includes("v0120&&target==='README.md'?'docs/V0120_RELEASE.md'")&&pack.includes("v0120?'docs/V0120_START.md'"));
 assert.ok(read('docs/V0120_RELEASE.md').startsWith('# Cry of Fear co-op v0.12.0')&&read('docs/V0120_START.md').includes('"Cry of Fear Co-op v0.12.0.zip"'));
 assert.ok(read('native/rc4/session-runtime.hpp').includes('MenuCredit="Co-op mod v0.12.0 developed by'));
});

test('v0.12.0 package: the DownPour models are catalog extras with their source and faces; an unchanged v0.11.2 server file is replaced once',()=>{
 const pack=read('scripts/package-state-rc4.mjs');
 assert.ok(pack.includes("for(const name of DOWNPOUR_MODELS)extras.push(...downpourExtras(name,")&&pack.includes('source:x.source,faces:x.faces,'));
 for(const h of ['fe5388333bf894f3155c132b69e98b764c76438596d5207b139842725c443389','7488128c75234c19719697a61c8a45cc9f6feb05827ec2e653dfd47afe62f501'])assert.ok(V09_DEFAULTS['storycoop_server.cfg'].includes(h),h);
 assert.ok(read('scripts/menu/storycoop_server.cfg').includes('// sc_limp 0'));
});
