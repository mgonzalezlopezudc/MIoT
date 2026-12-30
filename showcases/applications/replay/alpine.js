// The terrain is schematic. The radio coordinates come from alpine/omnetpp.ini.
function ridge(x,y,w,h,light,dark) {
  const peak=[x-w,y+h,x-.62*w,y+h*.47,x-.55*w,y+h*.49,x-.27*w,y+h*.17,
    x-.21*w,y+h*.2,x,y,x+.38*w,y+h*.38,x+.46*w,y+h*.35,x+w,y+h];
  poly(peak,dark);
  poly([...peak.slice(0,12),x-.08*w,y+.24*h,x+.09*w,y+.37*h,
    x-.34*w,y+.63*h,x-.29*w,y+.66*h,x-.61*w,y+h],light);
  poly([x-.42*w,y+.32*h,x-.27*w,y+.17*h,x-.21*w,y+.2*h,x,y,
    x+.38*w,y+.38*h,x+.11*w,y+.21*h,x+.13*w,y+.34*h,x-.06*w,y+.19*h,
    x-.3*w,y+.4*h,x-.25*w,y+.28*h],'#ffe8da');
  for(let i=0;i<6;i++) {
    const f=.24+noise(i)*.65;
    poly([x-.73*w*f,y+h*f,x-.51*w*f,y+h*f*.74,x-.56*w*f,y+h*f],dark+'70');
  }
}

function gondola(x) {
  ctx.save();ctx.translate(x,77+.31*x);
  line([-12,-4,12,4],'#16192e',7);
  line([0,0,-9,16,0,26],'#131931',5);
  box(-34,23,68,61,'#131932',14);
  box(-31,26,62,54,'#fc5c42',12);
  box(-32,35,64,28,shade(35,63,'#153052','#5d6179'),8);
  poly([-27,36,-11,36,0,62,-8,62],'#ffda9d60');
  for(const a of [-10,10]) line([a,35,a,64],'#10172d',3);
  line([-22,72,22,72],'#ffe38b',3);
  box(-24,22,48,7,'#22203d',4);
  ctx.restore();
}

function alpineView(t,gust) {
  box(0,0,W,H,shade(0,232,'#5c4086','#ef7281','#ffbd73','#ffe997'));
  glow(307,93,142,'#ffc586f0');dot(307,93,44,'#fff5b0');
  for(let i=0;i<38;i++){
    const x=(noise(i)*760+t*3)%760-80,y=12+noise(i+57)*115;
    oval(x,y,14+noise(i)*62,1+noise(i)*1.6,'#ffe7c344');
  }
  for(let i=0;i<9;i++)
    ridge(85*i,96+noise(i)*49,99,134,'#fdac92','#9b6e97');
  ridge(422,103,212,152,'#de8791','#664b7c');
  ridge(181,137,123,128,'#e3898b','#744d79');
  box(0,206,W,74,shade(206,280,'#ffa18200','#d08a99','#57476b'));
  ridge(41,81,186,238,'#a96586','#493861');
  ridge(642,132,260,184,'#805076','#3c365c');
  poly([0,85,110,110,178,229,226,242,380,283,556,245,646,231,646,360,0,360],'#222648');
  for(let i=0;i<68;i++){
    const x=i*10,y=247+40*Math.sin(x/200)-Math.max(0,120-x)*.86;
    const h=7+noise(i)*23;
    poly([x-7,y,x,y-h,x+7,y],'#121c3b');
  }
  for(let i=0;i<21;i++){
    const x=310+noise(i)*325, y=273+noise(i+80)*26-(x-310)*.063;
    box(x-7,y-10,15,12,'#151931');
    poly([x-10,y-9,x,y-17,x+11,y-9],'#ffd5ba');
    for(let n=0;n<2;n++) box(x-4+6*n,y-6,3,4,gold);
  }
  line([0,77,640,275],'#12172b',3);
  line([0,84,640,282],'#12172b',1.5);
  gondola(48+t*25);
  // Crags beneath both relay masts.
  poly([132,245,168,230,191,227,233,255,262,286,178,286],'#332c50');
  poly([151,239,177,229,191,227,206,237,189,233,176,238],'#ffd7bc');
  poly([482,280,535,255,552,256,591,277,590,298,485,298],'#242341');
  // A continuous phase at the onset of the gust keeps snow and cups moving forward.
  const wind=t+2*Math.max(0,t-gust);
  for(let i=0;i<72;i++){
    const x=(noise(i)*700+wind*(18+noise(i+5)*40))%700-30, y=noise(i+123)*284;
    line([x,y,x+(t>=gust?16:4),y+1],'#fff4de9c',1.2);
  }
  line([91,110,91,55],'#19213d',5);
  for(let i=0;i<3;i++){
    const a=wind*3+i*tau/3,x=91+24*Math.cos(a),y=55+6*Math.sin(a);
    line([91,55,x,y],'#1b243b',2.5);
    oval(x,y,6,5,'#ffb241','#241d3c',2);
  }
  for(const [x,y] of [[422,69],[186,193],[542,218]]) tower(x,y+41,.78);
}

scenes.alpine=(r,t,poster)=>{
  const summit=[91,78], valley=[542,218], relays={A:[422,69],B:[186,193]};
  const broken=t>=r.fault, viaB=r.switch_time!==null&&t>=r.switch_time;
  const offered=r.samples.filter(d=>d.sent<=t);
  const delivered=offered.filter(d=>d.received!==null&&d.received<=t);
  const seen=delivered.at(-1), active=viaB?'B':offered.length?'A':null;
  alpineView(t,r.gust);
  for(const [id,p] of Object.entries(relays)){
    const selected=id===active, failed=broken&&id==='A';
    const color=selected?mint:'#f2effe94';
    for(const [from,to,down] of [[summit,p,failed],[p,valley,false]]){
      const route=[...from,...to];
      line(route,'#17133280',4);
      ctx.setLineDash(selected&&!down?[]:[5,6]);
      line(route,down?red:color,selected?2.5:1.75);
      ctx.setLineDash([]);
    }
    if(!poster) tag('Relay '+id,p[0]+(id==='A'?65:-65),p[1]-1,selected?mint:ice,16);
  }
  if(broken){
    dot(254,73,14,'#291930',red,2);
    line([249,68,259,78],red,3);line([259,68,249,78],red,3);
  }
  // Draw only observed hops, between their measured endpoints. Slow motion in
  // the player exposes both hops of the first restored delivery.
  for(const d of offered){
    if(d.received===null) continue;
    const p=relays[d.relay];
    packet(...summit,...p,(t-d.sent)/(d.relay_received-d.sent),gold);
    packet(...p,...valley,(t-d.relay_received)/(d.received-d.relay_received),gold);
  }
  for(const [p,at] of [[summit,offered.at(-1)?.sent],[valley,seen?.received]]){
    const age=t-at;
    dot(...p,6,mint,'#0e2036',2);
    if(age>=0&&age<.35) dot(...p,8+age*38,null,ice,2);
  }
  if(poster) return;
  tag('Summit   '+(t>=r.gust?24:8)+' m/s',95,23,gold,17);
  tag('Valley   '+(seen?seen.wind:'–')+' m/s',538,267,seen?.wind===24?mint:ice,18);
  box(0,297,W,63,'#09162d');
  label('Received   '+delivered.length+' / '+r.samples.length,19,316,ice,16,'left');
  label(seen?'Last route   '+seen.relay:'Awaiting data',309,316,blue,16);
  label(seen?'Sample age   '+(t-seen.sent).toFixed(2)+' s':'',620,316,gold,16,'right');
  for(const d of r.samples){
    const shown=d.received!==null&&t>=d.received;
    const ink=shown?mint:t<d.sent?'#304461':t-d.sent>=.5?red:gold;
    box(20+25*d.seq,334,20,11,ink,2);
  }
};
