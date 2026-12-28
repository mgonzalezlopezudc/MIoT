// The order number travels in MQTT. The two mechanical cats and their cooking
// cycles illustrate the FIFO calculation in ramen/scenario.py.
function noodleBowl(x,y,s,color) {
  ctx.save();ctx.translate(x,y);ctx.scale(s,s);
  oval(0,20,39,5,'#190e285e');
  box(-14,15,28,8,'#ffecce',3);
  poly([-38,-4,-34,5,-25,15,-14,20,14,20,25,15,34,5,38,-4],color,'#2c1629',1.8);
  line([-32,6,-23,10,0,13,23,10,32,6],'#fff4d6',2);
  oval(0,-4,38,10,'#fff2cc','#381830',2);
  oval(0,-4,33,7,'#e17034');
  for(let i=0;i<4;i++) oval(-5+i*4,-5,10,3,null,'#ffcc6d',1.4);
  poly([-22,-5,-26,-20,-17,-23,-10,-6],'#193d40');
  oval(13,-9,10,7,'#fff3cf');dot(13,-9,4.5,'#ff9927');
  for(let i=0;i<7;i++) dot(-13+noise(i)*21,-5+noise(i+9)*5,1.8,'#72bc5f');
  ctx.restore();
}

function noodleCook(x,station,order,t,ink) {
  const phase=order?(t-order.cook_start)/(order.cook_end-order.cook_start):0;
  const lift=order?Math.sin(Math.PI*phase):0;
  ctx.save();ctx.translate(x,177);
  // Articulated arm on the outside of each counter. The mitt lifts the noodles.
  ctx.scale(station===1?1:-1,1);
  const ax=-80-10*lift, ay=-3-42*lift;
  line([-58,34,-98,15,ax,ay],'#230e28',26);
  line([-58,34,-98,15,ax,ay],'#75859f',18);
  dot(-98,15,12,'#efca8a','#301b2e',3);dot(-98,15,5,'#89414a');
  box(-57,-10,114,64,'#482242',21);
  box(-43,6,86,44,ink,12);
  box(-24,-3,48,31,'#151931',6);
  dot(0,8,9,gold);line([-5,8,5,8],'#522037',2);line([0,8,0,16],'#522037',2);
  ctx.save();ctx.translate(0,-38+lift*3);
  const outline='#391a36', fur=station===1?'#fff2d6':'#c3d9eb';
  for(const s of [-1,1]){
    poly([s*53,-6,s*49,-53,s*10,-27],fur,outline,4);
    poly([s*43,-20,s*43,-40,s*25,-27],'#ff8b89');
  }
  box(-55,-33,110,66,outline,31);box(-52,-30,104,60,fur,30);
  box(-49,-26,98,10,ink,4);
  for(let i=-1;i<=1;i++) line([i*13-3,-24,i*13+2,-19],'#fff6d8',3);
  box(-44,-11,88,34,'#17182e',16);
  for(const s of [-1,1]){
    if(order) line([s*14,7,s*21,1,s*28,7],mint,4);
    else line([s*14,7,s*27,7],'#9fb5cc',3);
    oval(s*32,12,5,2,'#ef868f');
    line([s*48,6,s*63,3],outline,2);
    line([s*48,11,s*61,16],outline,2);
  }
  line([-5,10,0,14,5,10],'#ffded3',2);
  ctx.restore();
  // Red enamel pot and a ring of flame.
  if(order){
    glow(0,56,66,'#ff724eac');
    for(let i=-4;i<=4;i++){
      const h=10+8*Math.sin(i+20*t);
      poly([i*10-6,57,i*10,57-h,i*10+5,57],'#ff9637');
    }
  }
  box(-68,31,136,9,'#190f26',4);
  box(-52,21,104,32,'#32152c',13);box(-49,25,98,22,'#bb3941',10);
  line([-39,40,23,40],'#ff905f',2);
  oval(0,22,53,10,'#ffeac2','#2e1a31',2);
  oval(0,22,49,6,order?'#f29639':'#391d37');
  if(order){
    for(let i=0;i<8;i++){
      const strand=[];
      for(let j=0;j<=12;j++){
        const f=j/12;
        strand.push(-31+i*3+f*10+Math.sin(j*.83+i+t*6)*2,mix(ay+12,23,f));
      }
      line(strand,i%2?'#ffefa7':'#ffc95c',2.4);
    }
    for(let i=0;i<6;i++){
      const f=(t*1.1+i/6)%1;
      ctx.globalAlpha=(1-f)*.5;
      oval(25+8*Math.cos(i+t*2)+12*f,20-41*f,4+10*f,5+8*f,'#ffefdd');
    }
    ctx.globalAlpha=1;
  }
  for(const dy of [-7,6]) line([ax-20,ay+dy,-5,ay+16+dy*.22],'#ffce87',3);
  dot(ax,ay,16,fur,outline,3);
  line([ax-9,ay-9,ax-3,ay-5,ax+4,ay-10],outline,2);
  ctx.restore();
}

function lantern(x,y,s) {
  ctx.save();ctx.translate(x,y);ctx.scale(s,s);
  line([0,-90,0,-38],'#1b1022',3);
  glow(0,0,85,'#ff633e82');
  box(-13,-40,26,81,'#30122c',4);
  box(-23,-34,46,68,'#cf2342',19);
  oval(0,0,18,33,'#ff773a');oval(-3,0,12,32,'#ffc056');
  for(let j=-4;j<=4;j++) line([-21,j*7,21,j*7],'#9522457a',1.5);
  box(-4,41,8,14,'#f35344',2);
  ctx.restore();
}

scenes.ramen=(r,t,poster)=>{
  const jobs=r.orders.flatMap(o=>o.deliveries.map(d=>({...d,id:o.id})));
  const sent=r.orders.filter(o=>o.sent<=t).length;
  const served=jobs.filter(d=>d.cook_end<=t);
  const inks=['#ff7658','#53dccb'];
  // City through the wet window, eaves, overhead sign and paper lanterns.
  box(0,0,W,H,shade(0,240,'#181636','#45437c','#ef658b'));
  skyline(187,'#442d64','#f385a5',1.45);
  skyline(210,'#211d44','#90cdee',1.2);
  for(let i=0;i<95;i++){
    const y=(noise(i)*230+t*102)%230, x=noise(i+100)*W-y*.13;
    line([x,y,x-2,y+13],'#a2e8ff40');
  }
  for(const x of [0,77,311,548,625]){
    box(x,0,15,232,'#27132b');box(x,0,3,226,'#af4c46');
  }
  box(0,0,W,16,'#210f25');box(0,14,W,4,'#c7534b');
  for(const x of [42,598]) lantern(x,72,.99);
  for(const x of [109,531]) lantern(x,40,.61);
  box(187,-10,266,72,'#3b172e',10);
  box(192,-12,256,69,'#ff7c68',8);box(195,-8,250,62,'#35162f',7);
  ctx.save();ctx.shadowColor='#ff334c';ctx.shadowBlur=15;
  label('R A M E N',347,26,'#ffddac',29,'center',850);
  ctx.restore();
  line([215,26,222,39,242,39,249,26,215,26],'#ffa869',2.5);
  for(const i of [224,233,242]) line([i,19,i-2,15,i+1,10],mint,2);
  const colors=['#cd4541','#118681'];
  for(let i=0;i<2;i++){
    const x=167+i*306, station=jobs.filter(d=>d.station===i+1&&d.received<=t);
    const busy=station.find(d=>d.cook_start<=t&&t<d.cook_end);
    noodleCook(x,i+1,busy,t,inks[i]);
    if(poster) continue;
    const dx=i?x-98:x+98;
    box(dx-37,101,74,68,'#160d27',8);
    label('Cook '+(i+1),dx,119,inks[i],15);
    label(busy?'#'+busy.id:'Idle',dx,146,busy?ice:'#a6a4c4',22);
    if(busy){
      const f=(t-busy.cook_start)/(busy.cook_end-busy.cook_start);
      box(dx-30,161,60*f,3,inks[i],2);
    }
  }
  box(0,233,W,127,shade(233,360,'#894433','#cd7448','#692733','#431c2e'));
  for(let i=0;i<9;i++) box(0,246+i*13,W,1.5,'#35132d80');
  box(318,235,4,125,'#45182a');
  for(let i=0;i<2;i++){
    for(let n=1;n<=6;n++){
      const x=37+i*320+(n-1)*49;
      const job=jobs.find(d=>d.id===n&&d.station===i+1);
      const ready=job&&job.cook_end<=t;
      oval(x,278,22,5,'#2b122766');
      if(ready) noodleBowl(x,265,.59,colors[i]);
      const received=job&&job.received<=t;
      box(x-14,285,28,23,received?inks[i]:'#351927',4);
      label(n,x,297,received?'#23132b':'#cc9e96',16);
    }
  }
  box(0,317,W,43,'#200f24');
  box(0,317,W,3,'#ff945d');
  if(!poster){
    label(sent+' orders',26,339,'#ffdfaf',18,'left');
    label(jobs.filter(d=>d.received<=t).length+' tickets received',320,339,ice,18);
    label(served.length+' bowls ready',614,339,mint,18,'right');
  }
};
