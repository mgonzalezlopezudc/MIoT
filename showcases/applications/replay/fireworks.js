// Each one-byte cue selects a display effect. All sparks have a stable initial
// velocity so a scrub back to any delivery restores exactly the same sky.
scenes.fireworks = (r,t,poster) => {
  const shells = [
    [290,105,87,'#4abaff'], [113,140,66,'#ff694e'], [231,87,81,'#ffb73d'],
    [408,98,78,'#ac78ff'], [521,148,64,'#3bffd2'], [306,140,93,'#ff4789'],
    [210,117,99,'#4aeaff'], [431,134,85,'#ff973e'], [326,105,100,'#f3d9ff']
  ];
  const delivered = r.cues.filter(c=>c.received!==null && c.received<=t);
  const visible = delivered.filter(c=>t-c.received<1.78);
  const flicker = (x,y,w,c)=>box(x,y,w,1.3,c,.6);
  box(0,0,W,246,shade(0,246,'#060d29','#29194a','#733069','#ff784f'));
  stars(130);
  glow(571,49,86,'#ffad7944');
  dot(571,49,19,'#ffefd3');
  dot(564,43,18.3,'#211b40');
  for(let i=0;i<2;i++){
    const ridge=[-10,250];
    for(let j=0;j<20;j++) ridge.push(j*36,184+25*i+noise(i*81+j)*35-22*Math.cos(j*.39));
    poly([...ridge,660,250],i?'#332044':'#682b58');
  }
  // Light reflected by the bay, then the dark buildings along the waterfront.
  box(0,245,W,116,shade(245,360,'#783565','#1a2052','#080e2b'));
  for(let i=0;i<570;i++){
    const x=noise(i)*660-12, y=246+noise(i+300)*115;
    flicker(x+4*Math.sin(t*2+i),y,1+noise(470+i)*20,i%2?'#ff8a6942':'#17123c84');
  }
  for(const cue of visible) {
    const [x,y,size,color]=shells[cue.id-1],age=t-cue.received;
    const power=clamp(1-(age-.4)/1.4);
    glow(x,y,1.8*size,color+'58');
    ctx.save();
    ctx.globalCompositeOperation='lighter';
    for(let j=0;j<72;j++){
      const d=noise(300*cue.id+j);
      ctx.globalAlpha=power*(1-d*.65)*noise(j+44);
      const dx=(d+.2)*(34*Math.sin(43*j+t*4)+13*Math.cos(j*2.7));
      flicker(x+dx,246+d*110,3+18*d*noise(j+33),color);
    }
    ctx.restore();
  }
  for(let i=0;i<49;i++) {
    const x=i*13.4-5, h=10+noise(i+6)*30+23*Math.cos(i*.13)**6;
    const y=246-h;
    box(x,y,15,h,'#101632');
    box(x+3,y-4,9,5,'#101632');
    if(i%5===1) {
      line([x+6,y,x+6,y-15],'#141233',2);
      dot(x+6,y-15,1.5,'#ff6262');
    }
    for(let j=0;j<h-6;j+=5) for(let k=0;k<3;k++)
      if(noise(i*173+j+k*9)>.52) box(x+2+4*k,y+4+j,1.9,1.8,k===1?'#ffb86b':'#8fcdfc');
    for(let j=0;j<8;j++) flicker(x+3*Math.sin(j+t*3),248+j*3,2+noise(i+j)*7,'#ffb46f66');
  }
  // Suspension bridge. Cables and deck lights frame the bursts.
  for(const x of [70,570]){
    poly([x-9,248,x-3,159,x+3,159,x+9,248,x+4,248,x,181,x-4,248],'#0b1129');
    dot(x,159,2,'#ff6549');
    line([x-6,226,x,161,x+6,226],'#ffa381',1.2);
  }
  const cable=x=>x<70||x>570?162+Math.min(Math.abs(70-x),Math.abs(x-570))*.74:
    217-55*((x-320)/250)**2;
  for(let x=0;x<640;x+=5){
    line([x,cable(x),x+5,cable(x+5)],'#fac0a6',1.1);
    if(x%15===0) line([x,cable(x),x,228],'#e8c1aa93');
    dot(x,228,1,'#ffee9d');
  }
  box(0,230,W,5,'#080c20');
  for(let x=12;x<W;x+=56) box(x,235,5,11,'#090d24');

  // Drag slows radial motion while gravity bends the trails downwards.
  ctx.save();
  ctx.globalCompositeOperation='lighter';
  for(const cue of visible) {
    const [x,y,size,color]=shells[cue.id-1],age=t-cue.received;
    const reach=s=>size*(1-Math.exp(-3.25*s));
    const fall=s=>37*s*s;
    ctx.globalAlpha=clamp(1-age*2.5);
    glow(x,y,68,'#ffe9c3');
    ctx.globalAlpha=1;
    for(let i=0;i<130;i++){
      const n=cue.id*250+i, angle=tau*(i/130+.009*noise(n));
      const speed=(i%3===0?.45:1)*(.68+.48*noise(n+75));
      const ux=Math.cos(angle)*speed,uy=Math.sin(angle)*speed;
      const life=.77+.94*noise(n+163);
      if(age>=life) continue;
      const alpha=clamp((life-age)*1.6);
      for(let j=0;j<4;j++) {
        const a=Math.max(0,age-.068*j),b=Math.max(0,a-.068);
        const X=x+ux*reach(a),Y=y+uy*reach(a)+fall(a);
        ctx.globalAlpha=alpha*(1-j/4)*.83;
        line([X,Y,x+ux*reach(b),y+uy*reach(b)+fall(b)],i%3?color:'#ffd995',1.3-j*.23);
        if(!j){
          dot(X,Y,.6+noise(n+26),'#fff9e7');
          if(i%3===1) glow(X,Y,7,color+'be');
        }
      }
    }
  }
  ctx.restore();
  // Passenger ferry, with a wake that follows the stern.
  const bow=142+21*t;
  ctx.save();ctx.translate(bow,285+1.4*Math.sin(3*t));
  for(let i=0;i<50;i++) flicker(-101-noise(i)*65,2+8*noise(252+i),noise(i+32)*22,'#ffefcc99');
  poly([-125,-12,0,-12,-14,3,-116,3],'#070e23');
  box(-108,-28,80,16,'#111937',3);
  box(-83,-38,30,10,'#101833',2);
  line([-75,-38,-75,-51],'#080f20',2);
  for(let i=0;i<10;i++) box(-104+i*7.7,-23,4,5,'#ffdb83',1);
  line([-112,-10,-15,-10],'#ff9668',2);
  dot(-75,-51,1.8,'#ff6654');
  ctx.restore();
  if(poster) return;
  const away=t>=r.offline && t<r.restart;
  box(14,300,612,48,'#080f25ed',10);
  label(away?'Offline':t<r.restart?'Harbour lights':t<r.resumed?'Reconnecting':'Session resumed',30,324,away?gold:ice,16,'left');
  r.cues.forEach(c=>{
    const x=198+32*(c.id-1), lit=c.received!==null&&t>=c.received;
    const expired=c.expired!==null&&t>=c.expired;
    const col=lit?shells[c.id-1][3]:c.sent<=t&&!expired?gold:'#667899';
    dot(x,324,12,lit?col:'#091228',col,1.5);
    label(c.id,x,324,lit?'#090e25':col,14);
    if(expired) line([x-8,333,x+8,315],'#c1cde0',2);
  });
  label(delivered.length+' / '+r.cues.length+' received',610,324,ice,16,'right');
};
