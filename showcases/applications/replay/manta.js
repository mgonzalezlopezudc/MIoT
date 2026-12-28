// The animal follows the same illustrated path in both tanks. The finder
// jumps to the position at sampling time only when that reading arrives.
scenes.manta = (r,t,poster) => {
  const {sin,cos}=Math;
  const first=r.readings[0].sent,last=r.readings.at(-1).sent;
  const position=time=>{
    const f=clamp((time-first)/(last-first));
    return [133+390*f,156+46*sin(f*tau*1.35+.9)];
  };
  const path=(d,fill,stroke,width=1)=>{
    const shape=new Path2D(d);
    if(fill){ ctx.fillStyle=fill;ctx.fill(shape) }
    if(stroke){ctx.strokeStyle=stroke;ctx.lineWidth=width;ctx.stroke(shape)}
  };
  // Surface ripples cast slowly moving shafts of light.
  box(0,0,W,H,shade(0,355,'#178ead','#095678','#0d2f58','#06182d'));
  glow(249,-83,365,'#53ffe58c');
  for(let i=0;i<32;i++){
    const x=noise(i)*760;
    const dx=-130+sin(i+1.6*t)*28;
    poly([x,0,x+6+noise(i+2)*40,0,x+dx+95,280,x+dx,280],
      shade(0,255,'#a4fff023','#b4faff00'));
    for(let k=0;k<4;k++){
      const y=noise(93*i+k)*22;
      oval(x+sin(i+k+t)*20,y,8+noise(i+k)*46,1.3,'#ecffff30');
    }
  }
  for(let i=0;i<165;i++){
    const x=(noise(i)*645+6*t)%645,y=336-((noise(i+77)*336+4*t)%336);
    dot(x,y,.4+noise(i+372)*1.3,'#98fff98f');
  }
  // Two shoals pass behind the ray.
  for(let i=0;i<44;i++){
    const x=((noise(i)*215-14*t+(i%2?485:96)+740)%740)-50;
    const y=49+noise(i+63)*61+(i%2?89:0)+10*cos(i+t);
    const s=2+noise(i+272)*6;
    oval(x,y,s,.35*s,'#084261a3');
    poly([x+s*.8,y,x+1.65*s,y-.48*s,x+1.65*s,y+.48*s],'#084261a3');
  }
  // Coral silhouettes at three depths.
  for(let layer=0;layer<3;layer++){
    const col=['#115375','#0e375d','#071f3e'][layer];
    const y=269+29*layer;
    for(let i=0;i<26;i++){
      const x=26*i,h=16+noise(i+70*layer)*28+42*cos(i*.37)**8;
      oval(x,y+21,39,h,col);
      if(i%4===0){
        ctx.save();ctx.translate(x,y-h*.45);
        for(let j=0;j<5;j++){
          ctx.rotate((j===0?-1:.43));
          const l=h*(.55+noise(i+j)*.58);
          line([0,5,4,-l*.46,0,-l],col,5);
          line([4,-l*.46,14,-l*.63,16,-l*.83],col,3);
        }
        ctx.restore();
      }
    }
    box(0,y+20,W,H-y,col);
  }
  // Translucent jellies with trailing filaments.
  for(const [x,y,s] of [[60,115,1.15],[105,76,.58],[551,210,.61],[590,138,1.24]]){
    ctx.save();ctx.translate(x+6*cos(y+t),y+9*sin(x+1.6*t));ctx.scale(s,s);
    glow(0,-5,52,'#ee79ff77');
    for(let i=-3;i<=3;i++){
      const dx=8*sin(t*2+i);
      path('M'+i*4+' 0 q'+(dx-5)+' 13 0 24 t'+dx+' '+(15+9*cos(i)),null,'#ffc1f99e',1.2);
    }
    ctx.scale(1+.11*sin(x+t*3),1);
    path('M-19 1 C-19 -28 19 -28 19 1 Q8 8 -19 1Z',
        shade(-20,5,'#ffc8f8','#ee90ff77','#834dff4d'),'#ffd6ff');
    oval(0,1,18,4,'#aa7fff8e','#f1b1ff',1.2);
    ctx.restore();
  }

  const [x,y]=position(t);
  const flap=sin(t*2.7),dive=cos(t*2.7);
  ctx.save();ctx.translate(x,y);
  ctx.rotate(.18*cos(1.09*clamp(t,first,last)+.9));
  // Foreshortened far wing, long tail, cephalic lobes and spotted near wing.
  const back=-75+21*flap,near=69+26*flap;
  path('M-43 7 Q-72 '+(14-11*dive)+' -102 4 T-176 '+(8+23*dive),
       null,'#041831',3);
  path('M-63 7 Q-52 -7 -61 -20 Q-39 -14 -28 -1Z','#0a1a39');
  path('M-52 -2 Q-34 -42 -78 '+back+' C-35 '+back+' 23 -50 53 -14Z',
       shade(-80,-5,'#3a99b6','#092c57','#07162e'),'#66dadf',1.4);
  path('M22 -11 Q48 -27 71 -16 Q81 -16 94 -29 Q95 -9 72 -4Z','#0b3655','#7be3e4',2);
  path('M-70 3 Q-30 -26 26 -18 Q65 -17 77 -6 Q72 21 29 24 Q-19 27 -70 3Z',
       shade(-16,23,'#0e4765','#041731','#194679','#e5faff'),'#99f7f1',1.5);
  path('M-44 3 Q-27 30 -71 '+near+' C-12 '+(near-5)+' 40 14 51 -1 Q-2 -13 -44 3',
       shade(-8,near,'#08203b','#0d3d6b','#2d94b0','#cdffff'));
  path('M-71 '+near+' C-17 '+(near-2)+' 42 13 51 3',null,'#adfff7',2);
  path('M34 14 Q67 12 89 6 Q82 31 52 22 Q39 21 34 14Z','#b7edee','#b7edee');
  path('M35 10 Q68 16 91 2 Q79 24 54 18Z','#0d3155');
  for(let i=0;i<43;i++){
    const u=noise(i+4),v=noise(i+89);
    dot(-36+u*59-v*27,1+v*(1-u*.61)*near*.7,.6+noise(i)*1.35,'#84d6eeaa');
  }
  path('M-25 -9 Q-3 -18 25 -15 Q7 -14 11 -7 Q-8 -13 -25 -9','#afe9ef');
  dot(54,-5,5,'#001123','#64bebd',1.5);dot(55,-6,1.8,'#ffc864');
  ctx.restore();

  const received=r.readings.filter(p=>p.received!==null&&p.received<=t);
  const current=received.at(-1);
  const timely=p=>p.received-p.sent<=r.deadline;
  if(current){
    const [a,b]=position(current.sent);
    const color=timely(current)?mint:gold;
    const trail=received.slice(-8).flatMap(p=>position(p.sent));
    line(trail,color+'a0',2);
    for(const p of received.slice(-8)) dot(...position(p.sent),2.6,color);
    if(Math.hypot(a-x,b-y)>32){
      ctx.setLineDash([4,5]);line([a,b,x,y],'#ffffffb3',1.8);ctx.setLineDash([]);
    }
    glow(a,b,42,color+'46');
    dot(a,b,19,null,color,2);
    for(const dx of [-1,1]) for(const dy of [-1,1])
      line([a+dx*16,b+dy*28,a+dx*28,b+dy*28,a+dx*28,b+dy*16],color,3);
    dot(a,b,4,color,'#092c46',1.4);
    if(!poster) tag('Fix '+(current.id+1),a,b-49,color,15);
  }
  if(poster) return;
  box(14,290,612,58,'#04152cec',11);
  const ms=current?Math.round((current.received-current.sent)*1000):null;
  label(current?'Last delay   '+ms+' ms':'No fix yet',29,309,current&&!timely(current)?gold:ice,16,'left');
  label(received.filter(timely).length+' of '+received.length+' arrivals within 250 ms',610,309,mint,15,'right');
  r.readings.forEach(p=>{
    const col=p.received!==null && t>=p.received ? (timely(p)?mint:gold) : t>=p.sent?'#849bae':'#274059';
    box(29+14.6*p.id,326,11.8,9,col,2);
  });
};
