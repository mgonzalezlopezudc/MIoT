// The cars and finish image are illustrations of the fixed CoAP resource.
// After the shutter closes the timing desk can only retrieve that same frame.
scenes.finish = (r,t,poster) => {
  const shot=r.shot, elapsed=t-shot.sent;
  const framed=elapsed>=0 && !poster;
  const received=shot.received!==null && t>=shot.received;
  const frameTime=Math.min(0,elapsed);

  function racer(x,y,paint,dark,trim,id){
    ctx.save();ctx.translate(x,y);
    oval(-3,6,128,40,'#080c19ad');
    for(const side of [-1,1]){
      ctx.save();ctx.scale(1,side);
      // Suspension, tyres, sidepods and front wing.
      for(const axle of [-74,76]){
        line([axle-25,5,axle,35,axle+18,5],'#0a0c12',5);
        box(axle-19,25,38,21,shade(25,46,'#050611','#323340','#070816'),4);
        for(const lane of [27,43]) line([axle-16,lane,axle+16,lane],trim,1.3);
      }
      poly([-91,3,-80,16,-49,21,-40,34,25,34,39,23,37,8],'#080f1c');
      poly([-72,4,-43,18,18,31,37,22,32,8],paint);
      poly([-42,17,14,24,29,17,24,8],dark);
      line([-58,13,13,27,32,21],trim,2);
      poly([95,3,102,39,124,39,115,8,117,0],'#101626');
      for(const a of [103,111,118]) line([a-6,5,a,38],a===118?paint:'#5b6580',3);
      box(97,36,29,5,trim,2);
      line([22,9,38,26],dark,3);box(32,23,12,6,trim,3);
      ctx.restore();
    }
    // Rear wing, engine cover and nose.
    box(-116,-38,22,76,'#0b1020',4);box(-112,-37,10,74,paint,2);
    for(const y of [-39,36]) box(-119,y,27,5,trim,2);
    poly([-100,-7,-43,-15,2,-20,43,-11,110,-6,121,0,110,6,43,11,2,20,-43,15,-100,7],
         shade(-19,19,trim,paint,paint,dark));
    poly([-95,-4,-34,-10,-14,0,-34,10,-95,4],dark);
    line([-94,0,-26,0],trim,3);
    line([38,-5,114,-2],trim,2);
    // Cockpit and helmet.
    oval(4,0,27,16,'#080e20',trim,2);
    dot(-2,0,12,trim,'#121725',1.8);
    oval(3,0,4.5,10,'#1d2342');line([5,-6,5,5],ice,1.5);
    line([10,-14,26,0,10,14],paint,3);line([25,0,40,0],paint,3);
    label(id,58,0,'#081225',14,'center',850);
    dot(-117,0,3,'#ff424e');glow(-117,0,16,'#ff3248');
    ctx.restore();
  }

  function race(){
    ctx.save();
    ctx.translate(320,180);ctx.rotate(-.16);
    const lineX=131-frameTime*355;
    box(-470,-270,940,540,'#0c1a31');
    box(-470,-126,940,252,shade(-126,126,'#1b243e','#43475a','#3e455d','#1b2439'));
    for(let i=0;i<320;i++){
      const x=(noise(i)*940-frameTime*355)%940-470,y=noise(i+782)*247-124;
      line([x,y,x+noise(i+23)*90,y],i%3?'#1a1d2b44':'#e0e7ff1c',.4+noise(i+573)*1.3);
    }
    for(const side of [-1,1]){
      ctx.save();ctx.scale(1,side);
      box(-470,124,940,4,'#e5e9f4');
      box(-470,145,940,103,'#02626c');
      for(let x=lineX%62-496;x<455;x+=62){
        box(x,128,31,17,'#ff4a39');box(x+31,128,31,17,'#ffe9cb');
        poly([x,150,x+28,150,x-6,194,x-35,194],'#0d8786');
        box(x,182,61,6,'#97d8d0');
        box(x,189,61,20,'#14223e');
        line([x,189,x+12,206],'#ebf2fa',3);
        box(x,206,62,47,'#181828');
      }
      for(let i=0;i<66;i++){
        const x=(noise(i)*930-frameTime*340)%930-465,y=155+noise(i+49)*76;
        line([x,y,x+noise(i+24)*78,y],'#5becdd77',1.5);
      }
      ctx.restore();
    }
    for(let x=lineX%90-450;x<450;x+=90) box(x,-1,50,2,'#ced8e368');
    // Keep the finish marker and the cars in the same camera coordinates.
    box(lineX-3,-124,36,248,'#f8f2d6');
    for(let i=0;i<25;i++) for(let j=0;j<3;j++)
      if((i+j)%2===0) box(lineX+j*10,-124+i*10,10,10,'#111329');
    box(lineX-5,-124,3,248,'#ffed51');
    ctx.save();ctx.translate(lineX+62,0);ctx.rotate(-Math.PI/2);
    label('F I N I S H',0,0,'#eeefeb88',24,'center',850);
    ctx.restore();
    racer(5+37*frameTime,-58,'#ff6435','#bc2932','#ffdc4c','7');
    racer(-14+65*frameTime,58,'#32daec','#155dba','#effffa','2');
    ctx.restore();
  }
  if(!framed){
    race();
    if(!poster) tag('FINISH CAM   /   LIVE',113,31,ice,16);
    return;
  }
  // Match the source frame and the received copy by drawing the same frozen view.
  box(0,0,W,H,shade(0,360,'#21324a','#091423'));
  for(let i=0;i<12;i++) line([i*64,0,i*64-220,H],'#ffffff08',23);
  const closed=t<r.recovery;
  const retry=shot.attempts[1];
  const started=retry!==undefined && t>=retry;
  const answered=shot.camera!==null && t>=shot.camera;
  const col=received?mint:closed?red:gold;
  function screen(x,title,hasFrame,color){
    box(x,30,290,233,'#050f1d',12);
    dot(x+22,52,4.5,color);
    label(title,x+37,52,ice,17,'left');
    box(x+10,73,270,152,'#101f31',4);
    if(hasFrame){
      ctx.save();
      ctx.translate(x+10,73);ctx.scale(270/640,270/640);
      ctx.beginPath();ctx.rect(0,0,W,H);ctx.clip();
      race();
      ctx.restore();
    } else {
      for(let j=0;j<24;j++) box(x+10,73+j*6.4,270,2,'#31405544');
      for(const dx of [-1,1]) for(const dy of [-1,1]){
        const a=x+145+dx*115,b=149+dy*56;
        line([a-dx*14,b,a,b,a,b-dy*14],'#718099',2);
      }
      label('No frame',x+145,149,'#bdc9db',20);
    }
  }
  screen(15,'Finish camera',true,ice);
  screen(335,'Timing desk',received,col);
  label('Stored frame',160,244,ice,16);
  label(received?'Frame received':started?'Retry in flight':closed?'Request lost':'No reply yet',480,244,col,16);

  const active=started&&!received;
  const linkColor=closed?red:active?gold:mint;
  line([82,291,558,291],'#3e5368',4);
  for(const x of [82,558]) dot(x,291,6,'#0b1725',linkColor,2);
  if(closed){
    line([311,282,329,300],red,4);line([311,300,329,282],red,4);
  }
  if(active){
    const f=answered?(t-shot.camera)/(shot.received-shot.camera):(t-retry)/(shot.camera-retry);
    packet(answered?82:558,291,answered?558:82,291,f,answered?mint:gold);
  }
  const status=closed?'Desk link down':active?(answered?'Frame returning →':'← Retrying GET'):'Desk link restored';
  label(status,26,329,linkColor,17,'left');
  label(started?'2 attempts':'1 attempt',614,329,ice,17,'right');
  if(elapsed<.13){
    ctx.save();ctx.globalAlpha=.72*(1-elapsed/.13);box(0,0,W,H,'#fff6df');ctx.restore();
  }
};
