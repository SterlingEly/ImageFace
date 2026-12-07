const vm = require("node:vm");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const handlers={}, captured=[], logs=[];let rejectNext=false, retries=0;
const ctx={console:{log:(v)=>logs.push(v)},setTimeout:(fn)=>fn(),Pebble:{addEventListener:(n,f)=>handlers[n]=f,sendAppMessage:(obj,ack,nack)=>{if(rejectNext){rejectNext=false; retries++;return nack();} captured.push(obj); if(ack) ack();}}};
const entry = process.argv[2] || path.join(__dirname, "../src/pkjs/index.js");
vm.runInNewContext(fs.readFileSync(entry, "utf8"), ctx);
handlers.ready();assert.equal(captured.pop().JsReady,1);
for(const [w,h] of [[200,228],[260,260]])for(const bpp of [4,8])for(const chunk of [256,4032,8136]){
 captured.length=0; rejectNext=true; handlers.appmessage({payload:{ReqW:w,ReqH:h,ReqBpp:bpp,ReqChunk:chunk}});
 const [hdr,...chunks]=captured, total=(w/(bpp===4?2:1))*h;assert.equal(hdr.ImgTotal,total);
 assert.equal(hdr.ImgBpp,bpp);assert.equal(hdr.ImgW,w);assert.equal(hdr.ImgH,h);
 assert.equal(hdr.ImgPalette?.length,bpp===4?16:undefined);
 const data=[];for(const packet of chunks){assert.equal(packet.ChunkOffset,data.length);assert.ok(packet.ChunkData.length<=chunk&&packet.ChunkData.length<=8000);data.push(...packet.ChunkData);}
 assert.equal(data.length,total);assert.ok(data.every(x=>x>=0&&x<=255)); const x=(w>>1)&~1,y=(h>>1);
 if(bpp===4)assert.equal(data[y*w/2+x/2],0x12);
 else {assert.equal(data[y*w+x],0xf0);assert.equal(data[y*w+x+1],0xc3);}
}
assert.equal(retries,12); captured.length=0;
for(const payload of [{ReqW:200,ReqH:228,ReqBpp:9,ReqChunk:4032},{ReqW:200,ReqH:228,ReqBpp:4,ReqChunk:255},{ReqW:999,ReqH:260,ReqBpp:4,ReqChunk:4032}]) handlers.appmessage({payload});
assert.equal(captured.length,0); console.log("12 ImageFace phone-entry tests passed; bad dimensions, format and chunk rejected");
