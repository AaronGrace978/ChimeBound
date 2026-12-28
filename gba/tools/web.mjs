import fs from 'node:fs';
let s=fs.readFileSync('src/handheld.html','utf8');
for(let [tag,file] of [['@music@','art/title.m4a'],['@wasm@','out/game.wasm']])s=s.replace(tag,fs.readFileSync(file).toString('base64'));
fs.writeFileSync('../Chimebound.html',s);
