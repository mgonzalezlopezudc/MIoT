scenes.stadium = (r,t,poster) => {
  const cue=r.cues.findLast(c=>c.index===0&&c.received<=t)?.cue||1;
  const beat=r.cues.filter(c=>c.cue===cue);
  const count=beat.filter(c=>c.lit<=t).length;
  const current=beat[0].color;
  box(0,0,W,H,shade(0,216,'#070d2c','#342162','#713383','#152746'));
  stars(130);
  glow(315,120,245,current+'55');
  skyline(155,'#171b41','#97ccea99',.67);
  // Draw the far grandstand before the pitch and the near tiers after it.
  oval(320,217,398,136,'#0c1432','#616eb4',3);
  const positions=Array.from({length:24},(_,i)=>{
    const a=(i+.5)*tau/24;
    const prev=r.cues.findLast(c=>c.index===i&&c.lit<=t);
    return {a,lit:prev?.color||'#5063a2',flash:prev&&t-prev.lit<.12,i};
  });
  const stand=near=>{
    for(const {a,lit,flash,i} of positions) {
      if((Math.sin(a)>0)!==near) continue;
      const x=320+284*Math.cos(a),y=215+99*Math.sin(a);
      glow(x,y,57,lit+(flash?'c0':'6a'));
      // Seats in each bank echo a single modeled receiver.
      for(let j=0;j<8;j++){
        for(let k=0;k<11;k++){
          const theta=a+(.115-.023*k),rx=229+14*j;
          const cx=320+rx*Math.cos(theta), cy=211+(68+j*8.6)*Math.sin(theta)-j*(near?-.6:2.4);
          dot(cx,cy,near?2.45:1.9,noise(i*501+j*11+k)>.24?lit:'#354c7b');
        }
      }
      dot(x,y,6,lit,ice,1.3);
      if(flash) {glow(x,y,30,lit);dot(x,y,7,ice)}
    }
  };
  stand(false);
  oval(320,210,229,71,'#111936','#8babef',2);
  oval(320,211,216,62,'#14536a','#45a7ad',2);
  line([105,210,535,210],'#62dcb782',1.8);
  oval(320,211,63,21,null,'#62dcb782',2);
  for(const x of [70,570]){
    line([x,112,x,43],'#151832',7);
    for(let i=0;i<4;i++){
      const dx=x+(i-1.5)*12;
      poly([dx,46,293+i*19,242,179+i*34,228],shade(45,241,'#baceff44','#9bf5ff08'));
      for(let j=0;j<2;j++) {
        glow(dx,41+j*10,26,'#9ccfffad');dot(dx,41+j*10,3.8,ice);
      }
    }
  }
  // Stage deck and the show controller.
  poly([230,183,406,183,432,222,204,222],'#162037',current,2);
  box(204,222,228,12,'#080e20');
  for(let i=0;i<28;i++) box(207+i*8,225,5,4,current);
  for(const s of [-1,1]) {
    const x=320+s*105;
    box(x-11,123,22,82,'#101327',3);
    for(let j=0;j<4;j++) dot(x,136+j*19,7,'#253356','#080e20',3);
    poly([x,194,x+s*(52+Math.sin(t*5)*45),0,x+s*(96+Math.sin(t*5)*45),0],
         shade(0,194,current+'00',current+'88'));
  }
  box(240,109,160,91,'#061329',6);box(245,114,150,81,'#162044',4);
  for(let k=0;k<23;k++){
    const h=7+(1+Math.sin(k*.7+t*6))*(5+noise(k)*12);
    box(251+k*6,174-h*.5,4,h,current,2);
  }
  label('BEAT  0'+cue,320,136,ice,19,'center',780);
  stand(true);
  if(poster) return;
  tag(count+' / 24 switched',320,34,current);
  tag('Target   '+beat[0].target.toFixed(3)+' s',103,329);
  const spread=(r.spreads[cue-1]*1e3).toFixed(2);
  tag(count===24?spread+' ms spread':'Cue '+cue+' pending',531,329,count===24?mint:ice);
};

function carton(x,y,index) {
  poly([x-21,y-20,x+19,y-20,x+29,y-29,x-11,y-29],'#ffe098');
  box(x-21,y-20,40,38,'#d39251');
  poly([x+19,y-20,x+29,y-29,x+29,y+9,x+19,y+18],'#915534');
  box(x-5,y-20,7,13,'#ffe9b4');
  line([x-2,y-20,x+8,y-28],'#fff4c9',6);
  box(x-17,y-5,23,17,'#fef9eb',2);
  label(String(index+1).padStart(2,'0'),x-6,y+3,'#222940',11);
}
scenes.conveyor = (r,t,poster) => {
  const p=r.packages.findLast(row=>row.scanned<=t);
  const done=r.packages.filter(row=>row.deadline<=t);
  box(0,0,W,H,shade(0,H,'#162a46','#31526c','#16263e'));
  for(let i=0;i<10;i++){
    box(17+i*68,35,62,107,'#253b56',2);
    for(let j=0;j<4;j++) box(20+i*68,40+j*25,55,22,'#345675',2);
    box(35+i*68,118,4,117,'#172d44');
  }
  for(const x of [64,320,574]) {
    poly([x-37,33,x+37,33,x+100,223,x-100,223],shade(32,222,'#88faff32','#61bfff01'));
    box(x-36,29,72,5,'#c7ffff',2);glow(x,32,55,'#8edbff44');
  }
  for(const x of [40,163,304,432,582]){
    box(x,203,12,67,'#7f98a9');box(x+8,203,7,67,'#304257');box(x-4,267,22,6,'#101b2c');
  }
  // Two exits, with the upper chute reached only by on-time decisions.
  line([400,198,500,108,665,108],'#0f2030',54);
  line([400,198,500,108,665,108],'#708896',40);
  for(let i=0;i<12;i++){
    const f=i/11;
    line([381+f*104,188-f*90,413+f*104,213-f*90],'#4a586d',4);
  }
  box(0,184,W,44,'#12253a');
  for(let i=-1;i<32;i++) {
    const x=i*22+(t*210)%22;
    box(x,186,19,32,shade(186,218,'#415673','#91a3b2','#485975'),4);
    dot(x+10,212,3,'#283953');
  }
  box(0,219,W,10,'#698492');box(0,230,W,8,'#162339');
  for(let i=0;i<43;i++) poly([i*16,231,i*16+8,231,i*16+4,237,i*16-4,237],'#f4b446');
  box(117,113,12,74,'#17324a');box(115,106,82,16,'#90a6b0',3);box(162,122,28,12,'#19314b');
  line([176,135,176,194],'#ff736a',3);glow(176,164,42,'#ff7b5d77');
  box(278,48,98,57,'#0c1a2c',5);
  for(let j=0;j<4;j++) box(288+19*j,88,11,5,j<3?mint:gold,2);
  label('Control',327,68,ice,15);
  tower(394,102,.64);
  const divert=p&&t>=p.decision&&p.sorted&&t<p.deadline+.16;
  line([395,205,430,divert?162:205],divert?mint:gold,8);
  dot(395,205,10,'#0f243d','#abcad5',3);
  for(const row of r.packages) {
    if(t<row.scanned-.21||t>row.deadline+.3) continue;
    if(t<row.scanned) carton(mix(-35,176,(t-row.scanned+.21)/.21),164,row.index);
    else if(t<row.deadline) carton(mix(176,395,(t-row.scanned)/(row.deadline-row.scanned)),164,row.index);
    else {
      const f=(t-row.deadline)/.3;
      carton(mix(395,689,f),164-(row.sorted?90*clamp(f*2.7):0),row.index);
    }
    packet(176,102,278,76,(t-row.uplink)/(row.coordinator-row.uplink),gold);
    packet(376,76,415,174,(t-row.downlink)/(row.decision-row.downlink));
  }
  tag('Sorted',573,48,mint);tag('Missed',573,248,red);
  if(!poster) tag(done.filter(d=>d.sorted).length+' sorted / '+done.length+' passed',113,69);
  // Retain the last exchange's timing strip during idle time between parcels.
  box(14,266,612,82,'#091625ee',9);
  if(!p) {label('Waiting for the first scan',320,307);return}
  const elapsed=t-p.scanned,deadline=p.deadline-p.scanned;
  const X=u=>166+clamp(u/.2)*430;
  label('Parcel '+(p.index+1),31,289,ice,14,'left');
  label(Math.round(deadline*1000)+' ms limit',31,319,gold,14,'left');
  line([X(0),298,X(.2),298],'#44627a',4);
  line([X(0),298,X(elapsed),298],'#85b9d1',4);
  line([X(deadline),282,X(deadline),312],gold,2);
  if(p.next_beacon&&t>=p.next_beacon) {
    const bx=X(p.next_beacon-p.scanned);
    line([bx,281,bx,311],blue,2);label('Beacon',bx,326,blue,12);
  }
  if(t>=p.decision) {
    const color=p.sorted?mint:red,latency=p.decision-p.scanned;
    dot(X(latency),298,6,color);
    label((latency*1000).toFixed(2)+' ms',X(latency),280,color,12);
  }
};

scenes.firmware = (r,t,poster) => {
  const blocks=r.blocks.filter(b=>b.time<=t), bytes=blocks.reduce((sum,b)=>sum+b.bytes,0);
  const ratio=bytes/r.image_bytes,fragments=r.fragments.filter(b=>b.time<=t);
  box(0,0,W,H,shade(0,H,'#0a1e35','#123a4a','#071629'));
  for(let i=0;i<58;i++) {
    const x=noise(i)*W,y=noise(i+71)*H,s=i%2?1:-1;
    line([x,y,x+42*s,y,x+77*s,y+35,x+134*s,y+35],'#46b8ae2c',2);
    dot(x,y,3,'#327276');dot(x,y,1,'#0b2b3c');
  }
  for(let i=0;i<6;i++) {
    const x=33+i*106;
    box(x,13,48,12,'#071c28',2);
    for(let j=0;j<3;j++) box(x+j*19,13,9,12,'#63918c',1);
  }
  // Server board on the left, receiving meter on the right.
  box(37,76,131,144,'#091b2b',10);box(43,82,119,132,'#2c5069',7);
  for(let i=0;i<4;i++){
    const y=95+i*28;
    box(53,y,100,23,'#112336',4);
    for(let j=0;j<9;j++) box(60+j*6,y+5,3,13,'#446275');
    const on=r.frames.some(f=>f.node===1&&t>=f.time&&t-f.time<.004*(4-i));
    dot(139,y+12,4,on?mint:'#447378');if(on) glow(139,y+12,16,mint+'aa');
  }
  tower(169,94,.8);
  box(426,65,182,165,'#9bb7c8',14);box(433,72,168,151,'#dae9e6',9);
  box(444,88,146,69,'#102b39',6);box(451,95,132,55,'#183e45',3);
  label(Math.round(100*ratio)+'%',516,121,mint,31);
  for(let i=0;i<16;i++) box(448+i*8.7,167,6,18,i<ratio*16?'#0c997e':'#9eb1b9',1);
  label(bytes+' / '+r.image_bytes+' B',517,203,'#1c374a',14);
  const active=r.frames.find(f=>f.time<=t&&t<f.end);
  for(let j=0;j<2;j++){
    const y=124+48*j,c=j?blue:mint;
    ctx.setLineDash([6,7]);line([196,y,408,y],c+'88',2);ctx.setLineDash([]);
    const x=j?196:408,d=j?1:-1;
    line([x+d*9,y-6,x,y,x+d*9,y+6],c,2);
    if(active&&active.node===1-j)
      packet(j?408:196,y,x,y,(t-active.time)/(active.end-active.time),c);
  }
  const phase=t<r.start?'Ready':t<r.handshake?'DTLS setup':t<r.finish?'CoAP Block2':'Image complete';
  tag(phase,299,63,ratio===1?mint:ice);
  label(blocks.length+' / '+r.blocks.length+' blocks',300,101,ice,14);
  label(fragments.length+' fragments',300,197,blue,14);
  label('Server',101,240,ice);label('Meter',517,246,ice);
  box(14,259,612,90,'#071724f0',10);
  const X=u=>142+464*clamp((u-r.start)/(r.duration-r.start));
  label('Server TX',30,284,mint,13,'left');label('Meter TX',30,311,blue,13,'left');
  for(const f of r.frames) {
    const y=f.node?277:303,c=f.node?mint:blue;
    box(X(f.time),y,Math.max(1.25,X(f.end)-X(f.time)),15,t>=f.time?c:'#304756',1);
  }
  line([X(t),272,X(t),322],ice,1.5);
  label(r.frames.filter(f=>f.time<=t).length+' radio transmissions',373,334,ice,13);
};
