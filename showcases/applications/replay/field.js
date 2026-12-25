function interpolate(series,t,field=1) {
  const b=series.findIndex(p=>p[0]>=t);
  if(b<0) return series.at(-1)[field];
  if(!b) return series[0][field];
  const a=series[b-1];
  return mix(a[field],series[b][field],(t-a[0])/(series[b][0]-a[0]));
}
function house(x,y,s,c) {
  ctx.save();ctx.translate(x,y);ctx.scale(s,s);
  poly([-13,1,18,1,31,9,-2,9],'#122e3e55');
  box(-13,-16,27,19,'#ffdea4');box(6,-16,9,19,'#ae8261');
  box(-9,-7,5,10,'#4d5264');box(0,-8,4,5,'#317596');
  poly([-18,-13,-5,-26,10,-13],c);
  poly([-5,-26,10,-26,20,-13,9,-13],'#a74e3d');
  ctx.restore();
}

scenes.fire = (r,t,poster) => {
  const front=interpolate(r.front,t)*H, gx=W*r.gateway.x, gy=H*r.gateway.y;
  box(0,0,W,H,shade(0,H,'#192a35','#245949','#367454'));
  for(let i=0;i<38;i++) {
    const path=[];
    for(let x=-2;x<W+12;x+=8)
      path.push(x,i*12-36+16*Math.sin(x*.021+i*.25)+9*Math.cos(x*.033-i*.4));
    line(path,'#a4e7a21f');
  }
  // The straight threshold line is the input. Flames and embers are decorative.
  box(0,0,W,front,shade(0,front,'#151c2d','#4c3030','#904134','#ff7738'));
  for(let i=0;i<433;i++){
    const x=noise(i)*W,y=Math.floor(i/19)*17+noise(i+55)*12;
    if(y<front-11) {
      line([x-4,y,x-5,y-7,x,y-4,x,y-15,x,y+1],'#241f27ac',2);
    } else pine(x,y,.44+noise(i+70)*.63);
  }
  for(let i=0;i<70;i++){
    const x=i*9.5+4*Math.sin(i+t*2),y=front-3+Math.sin(i*9.7)*6;
    const h=12+19*(1+Math.sin(i*29+6*t))*.5,dx=9*Math.sin(i+t*5);
    glow(x,y,38,'#ff4c2080');
    poly([x-11,y,x-5,y-20,x,y-13,x+dx,y-h-11,x+10,y-5,x+6,y+4],'#ff713a');
    poly([x-6,y+3,x+dx*.5,y-h*.6,x+6,y+3],'#ffe57d');
    dot(x+dx,front-(noise(i)+t*.7)%1*67,1+noise(i),gold);
  }
  line([0,front,W,front],'#ffed9777',1.8);
  let alarms=0, triggers=0;
  r.sensors.forEach((s,i)=>{
    const x=s.x*W,y=s.y*H,known=s.reported!==null&&t>=s.reported;
    const c=known?mint:t>=s.detected?gold:'#9fbdc9';
    if(known) alarms++;
    if(t>=s.detected) triggers++;
    if(s.reported!==null) packet(x,y,gx,gy-40,(t-s.sent)/(s.reported-s.sent));
    if(t>=s.detected) glow(x,y,34,c+'88');
    dot(x,y,14,'#091d2d',c,2);
    if(poster) dot(x,y,5,c);
    else label(i+1,x,y,c,13);
    if(known) dot(x+10,y-10,4,mint,'#073235',1.4);
  });
  box(gx-22,gy+9,44,8,'#243544',3);tower(gx,gy+8,.89);
  if(poster) return;
  tag(triggers+' triggered',91,28,gold);
  tag(alarms+' at gateway',544,28,mint);
  tag('Waiting or lost',158,325,gold);
  tag('Received',475,325,mint);
  tag('Gateway',320,314);
};

scenes.greenhouse = (r,t,poster) => {
  const actual=latest(r.temperature,t),seen=latest(r.readings,t),open=latest(r.vent,t);
  const a=clamp((actual-21)/10);
  box(0,0,W,H,shade(0,240,'#468ec3','#8ed8de','#fff0ad'));
  const sx=107+410*t/r.duration,sy=84-37*Math.sin(t/r.duration*3);
  glow(sx,sy,97,'#ffe37eca');dot(sx,sy,26,'#fff6b8');
  for(let j=0;j<2;j++) {
    const points=[0,H];
    for(let i=0;i<22;i++) points.push(i*32,142+24*j+Math.sin(i*.57+j*7)*22+noise(i+4*j)*23);
    poly([...points,W,H],j?'#437766':'#488795');
  }
  for(let i=0;i<38;i++) pine(i*18,221,1+noise(i)*1.4);
  box(0,220,W,140,shade(220,H,'#76a453','#3c6b4d'));
  for(let i=0;i<10;i++) line([i*83-70,224,i*130-240,H],'#afd06938',11);
  const y=poster?301:262,top=poster?84:72;
  // Roof vents pivot at the ridge. Only the displayed controller state moves them.
  for(let j=0;j<2;j++) {
    const x=45+j*276;
    poly([x,y,x,top+69,x+137,top,x+274,top+69,x+274,y],
         shade(top,y,'#b0e8efae','#6eabad91','#2a605aee'),'#dbf7eb',4);
    box(x+3,top+70,268,y-top-70,'rgba(255,136,54,'+(a*.28)+')');
    for(let i=0;i<6;i++) {
      const px=x+22+i*46;
      const h=42+23*noise(i+12*j);
      line([px,y-16,px,y-16-h],'#275f43',3);
      for(let k=0;k<6;k++){
        ctx.save();ctx.translate(px,y-19-h*k/6);
        ctx.rotate((k%2?1:-1)*.92);
        oval(0,-10,5.5,13,k%2?'#a1d963':'#57bc63');ctx.restore();
      }
      for(let k=0;k<3;k++) {
        const fx=px+8*(k-1),fy=y-32-14*noise(i+11*k+j*3);
        dot(fx,fy,5,k===1?'#f75b3e':'#ffb242');dot(fx-1,fy-2,1.3,'#ffdf9a');
      }
    }
    box(x+4,y-15,265,14,'#9b6244');box(x+4,y-17,265,4,'#e5af78');
    for(let i=0;i<5;i++){
      const px=x+54*i+28;
      line([px,y,px,top+Math.abs(137-54*i-28)*.5],'#daf9efb0',3);
    }
    line([x,top+69,x+274,top+69],'#d8f8ef',4);
    poly([x+138,top,x+245,top+(open?-30:54),x+219,top+42],'#a8e8f4a8');
    line([x+138,top,x+245,top+(open?-30:54)],open?'#166657':'#e0fffc',6);
    if(open) for(let k=0;k<3;k++) {
      const ax=x+167+k*26,ay=top+22-((t*32+k*4)%19);
      line([ax,ay+12,ax,ay-7,ax-4,ay-2,ax,ay-7,ax+4,ay-2],ice,2);
    }
  }
  box(40,y,562,9,'#335153',3);
  if(poster) return;
  tag('Air '+actual+' °C',80,26,actual>=r.thresholds[1]?gold:ice);
  tag('Controller '+(seen===undefined?'–':seen+' °C'),307,26);
  tag(open?'Vent open':'Vent shut',552,26,open?mint:ice);
  box(15,281,610,69,'#0a1e2dea',8);
  const X=u=>154+455*u/r.duration,Y=v=>339-4.1*(v-20);
  line([X(0),Y(r.thresholds[1]),X(r.duration),Y(r.thresholds[1])],'#f4d28460');
  for(const [list,c,text,ly] of [[r.temperature,gold,'Probe',303],[r.readings,mint,'Controller',328]]) {
    label(text,31,ly,c,14,'left');
    let prev=null;
    for(const [u,v] of list) {
      if(u>t) break;
      if(prev) line([...prev,X(u),prev[1],X(u),Y(v)],c,2.4);
      prev=[X(u),Y(v)];
    }
    if(prev) {line([...prev,X(t),prev[1]],c,2.4);dot(X(t),prev[1],3,c)}
  }
};

scenes.drone = (r,t,poster) => {
  const x=interpolate(r.flight,t)*W,y=interpolate(r.flight,t,2)*H;
  box(0,0,W,H,'#aabe74');
  ctx.save();ctx.translate(300,180);ctx.rotate(-.27);
  const colors=['#447c58','#80a047','#b69c46','#489074','#74964b','#8aa551'];
  for(let i=-3;i<3;i++) for(let j=-2;j<2;j++){
    const l=i*152+i%2*4,u=j*165;
    box(l,u,147,160,colors[Math.floor(noise(i*13+j+33)*6)]);
    for(let k=0;k<15;k++) line([l+4+k*10,u+4,l+4+k*10,u+155],'#e8f59436',3);
    for(let k=0;k<6;k++) dot(l+noise(i*17+j+k)*147,u+157,5+noise(k)*4,'#245d43');
  }
  box(-480,-99,960,12,'#d7c68c');
  box(-102,-360,13,720,'#d7c68c');
  house(-143,-123,1.5,'#ea7449');house(-190,-122,1,'#da9a55');
  ctx.restore();
  box(0,0,W,H,'#062a3640');
  ctx.setLineDash([6,7]);line([35,y,605,y],'#ffffffb0',1.8);ctx.setLineDash([]);
  const [rx,ry]=r.radio_range;
  oval(x,y,rx*W,ry*H,'#68ffdb4a','#bdfde5',1.5);
  let count=0;
  r.sensors.forEach((s,i)=>{
    const px=s.x*W,py=s.y*H,got=s.received.filter(u=>u<=t).length;
    count+=got;
    const [,start,end]=r.contacts[i],near=t>=start&&t<=end;
    const c=near?ice:t<start?blue:got===4?mint:gold;
    dot(px,py,10,'#142d37',c,2);dot(px,py,4,c);
    const offset=py>y?1:-1;
    const cy=py+offset*35;
    line([px,py+offset*11,px,cy],ice,1.5);
    if(!poster) tag('S'+(i+1)+'   '+got+'/4',px,cy,c,13);
    if(got) {
      const age=t-s.received[got-1];
      if(age<.17) dot(px,py,11+age*90,null,mint,2);
    }
  });
  ctx.save();ctx.translate(x,y);
  const scale=poster?1.32:1;
  ctx.scale(scale,scale);
  oval(7,15,32,14,'#102b355e');
  for(const a of [-1,1]) for(const b of [-1,1]){
    const px=a*22,py=b*16;
    line([0,0,px,py],'#102336',9);line([0,0,px,py],ice,5);
    dot(px,py,12,'#dff6ff4b','#23364abb',1.5);
    const dx=Math.cos(t*38*a)*10,dy=Math.sin(t*38*a)*10;
    line([px-dx,py-dy,px+dx,py+dy],'#183745',2);
    dot(px,py,3.8,ice);
  }
  box(-16,-9,33,18,'#e0f7ff',6);box(-11,-6,16,12,'#213e4e',3);dot(11,0,3,'#0ba88c');
  ctx.restore();
  if(poster) return;
  tag(count+' of 20 samples onboard',131,26,mint);
  tag('20 m/s    ·    12 m range',514,26);
  label('0 m',45,333,ice,12);label('360 m',590,333,ice,12);
  box(75,331,483,4,'#153643b0');box(75,331,483*t/r.duration,4,mint);
};

scenes.river = (r,t,poster) => {
  const places=[...r.gauges,r.town];
  const route=places.map(p=>[p.x*W,p.y*H,interpolate(p.stage,t)]);
  // Interpolate the river between the four surveyed cross sections.
  route.unshift([-50,132,route[0][2]]);route.push([705,140,route.at(-1)[2]]);
  const points=[];
  for(let i=1;i<route.length;i++){
    const [x0,y0,z0]=route[i-1],[x1,y1,z1]=route[i];
    for(let k=0;k<30;k++){
      const f=k/30;
      points.push([mix(x0,x1,f),mix(y0,y1,(1-Math.cos(f*Math.PI))/2),mix(z0,z1,f)]);
    }
  }
  box(0,0,W,H,shade(0,H,'#275748','#5d925a','#7f9957'));
  for(let i=0;i<226;i++){
    const x=noise(i+60)*W,y=noise(i+121)*H;
    if(x>431&&y>65&&y<244) continue;
    pine(x,y,.47+noise(i)*.78);
  }
  for(const [w,c] of [[14,'#21493e'],[8,'#bdc777'],[3,'#137692'],[0,'#2eaac5']]){
    points.slice(1).forEach(([x,y,z],i)=>{
      const [a,b]=points[i];
      line([a,b,x,y],c,z*9+19+w);
    });
  }
  for(let i=0;i<100;i++){
    const j=Math.floor((noise(i)+t*.076)%1*(points.length-2)),[x,y,z]=points[j],[a,b]=points[j+1];
    const d=(noise(i+311)-.5)*(z*8+9);
    line([x,y+d,x+(a-x)*2,y+d+(b-y)*2],'#b3f6f993',1.6);
  }
  for(let i=0;i<9;i++) house(461+i%3*52,104+Math.floor(i/3)*36,1.1,'#e57852');
  const tx=r.town.x*W,ty=r.town.y*H;
  line([tx,ty-61,tx,ty+56],'#203f4b',23);
  line([tx,ty-61,tx,ty+56],'#ceba90',17);
  for(let j=0;j<15;j++) line([tx-7,ty-56+j*8,tx+7,ty-56+j*8],'#98775c',1.2);
  places.forEach((p,i)=>{
    const x=p.x*W,y=p.y*H,water=interpolate(p.stage,t),c=water>=r.threshold?gold:ice;
    const v=p.samples?.findLast(a=>a[1]<=t)?.[2];
    dot(x,y,10,'#12394a',c,3);dot(x,y,4,c);
    line([x,y-10,x,y-32],ice,2);
    if(poster) return;
    if(i<3) {
      tag('G'+(i+1)+'   '+(v===undefined?'—':v.toFixed(1)+' m'),x,y-45,v>=r.threshold?gold:ice);
      const age=t-p.samples.findLast(a=>a[1]<=t)?.[1];
      if(age>=0&&age<1) dot(x,y,12+age*16,null,mint,2);
    } else tag('Town   '+water.toFixed(1)+' m',x,y+51,c);
  });
  if(poster) return;
  const warned=t>=r.warning,reached=t>=r.town.arrival;
  tag(reached?'Town threshold reached':warned?'Warning sent':'Waiting for 3 m',119,28,warned?gold:ice);
  if(warned) tag(reached?'Lead   '+(r.town.arrival-r.warning).toFixed(1)+' s':(r.town.arrival-t).toFixed(1)+' s until threshold',497,28,mint);
  tag('G1–G3   /   last delivered levels',162,329);
};
