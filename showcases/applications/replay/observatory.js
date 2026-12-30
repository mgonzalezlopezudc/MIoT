// A long wait in the server queue, then a short exchange and a brief patch of sky.
// Rebuild the meteor trails and the two halves of the dome at the selected time.
function nightSky(t, start, end) {
  box(0,0,W,H,shade(0,282,'#050d2d','#162459','#4c438b','#fc8d85'));
  glow(100,196,210,'#ff778535');

  // Curtains of light. Thin vertical bands stay rooted on the same curved edge.
  for(let n=0;n<2;n++){
    const ink=n?'#64ffe9':'#ac84ff';
    const ribbon=shade(-45,140,ink+'00',ink+'22',ink+'6a');
    for(let i=0;i<320;i++){
      const x=2*i, f=x/86+n*1.6+t*.012;
      const y=71+35*Math.sin(f)+16*Math.cos(f*2.7)+x*.065;
      ctx.globalAlpha=(.44+.56*noise(i))*(.62+.38*Math.cos(f*1.6));
      poly([x,y,x+2,y+1,x+26,y-161,x+22,y-164],ribbon);
    }
    ctx.globalAlpha=1;
  }
  for(let i=0;i<470;i++){
    const x=noise(i)*W, y=noise(i+1600)*241, size=.3+noise(i+777)**5;
    dot(x,y,size,'#edfaffba');
    if(i%34===0){
      const a=2.2+1.6*Math.cos(i+t*.24);
      glow(x,y,10,'#98dfff89');
      line([x-a,y,x+a,y],ice,.75);line([x,y-a*1.6,x,y+a*1.6],ice,.75);
    }
  }
  glow(550,58,75,'#9ccaff66');
  ctx.beginPath();
  ctx.arc(550,58,23,.09*Math.PI,1.51*Math.PI);
  ctx.bezierCurveTo(529,53,551,80,572,64);
  ctx.fillStyle='#ffefa9';ctx.fill();
  if(t<start||t>=end) return;
  for(let i=0;i<31;i++){
    const age=t-start-noise(3*i+1)*(end-start-4);
    if(age<0||age>4) continue;
    const x0=80+noise(i)*630, y0=130*noise(i+100)-25;
    const a=age*.25, x=x0-a*201, y=y0+a*130;
    const length=.76*Math.sin(Math.PI*a);
    const tail=ctx.createLinearGradient(x,y,x+201*length,y-130*length);
    tail.addColorStop(0,'#ffffee');tail.addColorStop(.18,'#8efaff');
    tail.addColorStop(1,'#84aaff00');
    line([x,y,x+201*length,y-130*length],tail,2);
    glow(x,y,13,'#6befffbe');dot(x,y,2,ice);
  }
}

function telescope(open) {
  ctx.save();ctx.translate(441,205);
  // Warm interior and the drive yoke, revealed as the shutters slide apart.
  dot(0,0,81,'#08132f');
  glow(-10,-5,75,'#f9755088');
  box(-10,-36,20,47,'#797294');
  // Clip each hemisphere at the moving seam. The outer wall is stationary.
  const metal=ctx.createLinearGradient(-90,0,88,0);
  ['#7ebacb','#fcf8df','#92b5cf','#577098','#313b65','#51b5b4'].forEach((c,i)=>metal.addColorStop(i/5,c));
  for(const side of [-1,1]){
    ctx.save();ctx.beginPath();
    ctx.rect(side<0?-90:open*55,-94,90-open*55,96);ctx.clip();
    dot(0,0,87,metal,'#b3e8ec',2);
    ctx.beginPath();ctx.arc(0,0,87,0,tau);ctx.clip();
    for(let i=0;i<6;i++) oval(0,0,16*i+7,87,null,'#1429565e',1.4);
    for(const y of [-55,-18]) oval(0,y,90,8,null,'#263d5e77',1.5);
    line([side*(2+open*55),0,side*(2+open*55),-87],'#172b4e',5);
    ctx.restore();
  }
  // The barrel points through the aperture, in front of the near shutter.
  if(open>0) {
    ctx.save();ctx.translate(-5,-33);ctx.rotate(.91-.32*open);
    const reach=117*open;
    box(-reach,-12,reach,26,shade(-12,14,'#eefffc','#87b4d2','#384674'),4);
    for(const f of [.27,.78,1]) box(-reach*f-3,-16,10,34,'#1c294a',2);
    box(-reach-4,-14,4,30,'#85f6ff',2);
    glow(-reach,0,24,'#65f7ff77');
    dot(0,0,15,'#152c50','#a9cee0',2);dot(0,0,6,gold);
    ctx.restore();
  }
  box(-86,0,172,80,metal);
  for(let i=-82;i<86;i+=12) box(i,0,1.3,76,'#0d153e44');
  for(const y of [-6,8,54,67]) box(-91,y,182,6,'#182746',2);
  for(let i=-72;i<=72;i+=24){
    box(i-7,25,14,18,'#14294b',2);
    box(i-5,27,10,13,open?'#ffcd81':'#27537e');
    line([i,27,i,41],'#283456',2);
    if(open) glow(i,33,20,'#ffbc5f55');
  }
  ctx.restore();
}

scenes.observatory=(r,t,poster)=>{
  const success=r.result!==null&&t>=r.result;
  const lost=!success&&t>=r.expiry;
  const open=success?clamp((t-r.result)/8):0;
  nightSky(t,r.meteor_start,r.meteor_end);
  // Moonlit peaks, the valley lights and the dark edge of the caldera.
  for(let n=0;n<3;n++){
    const ridge=[-2,361];
    for(let i=-1;i<=53;i++){
      const x=i*13, y=195+31*n+18*Math.sin(i*.22+n)+noise(n*80+i)*19;
      ridge.push(x,y);
    }
    poly([...ridge,668,361],['#454376','#242e58','#141f41'][n]);
    if(n===1) for(let j=0;j<68;j++) {
      const x=noise(j)*330, y=245+Math.sin(x*.05)*9+noise(j+99)*20;
      box(x,y,1+noise(j)*2,1.5,'#ffcd8b');
    }
  }
  telescope(open);
  // Annex, warm windows, road and perimeter beacons.
  box(284,251,105,38,'#304062');
  box(280,248,112,6,'#152444');
  for(let i=0;i<7;i++) box(291+i*13,261,8,9,i%4===0?'#344d75':'#ffce99');
  line([312,247,312,203],'#071733',3);dot(312,203,3,red);glow(312,203,12,'#ff6549aa');
  poly([0,317,79,302,176,298,267,278,545,277,651,303,651,365,0,365],'#09152d');
  for(let i=0;i<60;i++){
    const x=110+noise(i)*500, y=285+noise(i+30)*65;
    line([x,y,x+noise(i)*25,y-3],'#34468166',2);
  }
  line([209,361,297,315,373,302,409,280],'#34466b',9);
  for(const [x,y] of [[263,325],[302,309],[362,296],[389,286]]){
    glow(x,y,13,'#ff995679');dot(x,y,2,gold);
  }
  if(poster) return;
  const state=success?(open<1?'Opening dome':'Dome open'):lost?'Write discarded':
    t>=r.queued?'Write queued':t>=r.registration?'Registered':'Connecting';
  const ink=success?mint:lost?red:gold;
  box(18,166,239,108,'#06142be8',12);
  label(state,34,192,ink,23,'left');
  const status=success?'Write confirmed':lost?'Dome closed':t<r.registration?'Waiting for server':
    Math.ceil(r.expiry-t)+' s to original expiry';
  label(status,34,220,ice,16,'left',520);
  box(34,244,206,6,'#425073',3);
  box(34,244,206*clamp((Math.min(t,r.result??t)-r.registration)/(r.expiry-r.registration)),6,ink,3);
  box(0,291,W,69,'#09162de8');
  const x=s=>38+564*s/r.duration;
  line([38,321,602,321],'#405073',4);
  line([x(r.meteor_start),321,x(r.meteor_end),321],'#af9afd',9);
  line([38,321,x(t),321],'#d2daff',2);
  for(const [time,name,dy,ink] of [[r.queued,'Queued',20,gold],[r.wake,'Wake',-18,mint],
      [r.expiry,'Original expiry',20,gold],[r.meteor_start,'Meteors',-18,'#dcc4ff']]){
    dot(x(time),321,4.5,t>=time?ink:'#445171',ink,1.5);
    label(name,x(time)+(name==='Wake'?-25:name==='Meteors'?31:0),321+dy,ink,15);
  }
  dot(x(t),321,6,ice,'#081532',2);
};
