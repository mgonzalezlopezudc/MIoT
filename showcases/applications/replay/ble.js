// The two connected instruments hold the last delivered value between updates.
scenes.cadence=(r,t)=>{
  box(0,0,W,H,shade(0,320,'#296289','#ffc584','#558887'));
  dot(314,80,40,'#ffecb6');
  glow(314,80,105,'#ffe9b680');
  for(let i=0;i<3;i++){
    const ridge=[-30,360];
    for(let j=0;j<20;j++) ridge.push(j*45-30,80+55*i+noise(i*30+j)*65);
    poly([...ridge,850,360],['#65889a','#356476','#144051'][i]);
  }
  for(let j=0;j<20;j++) pine(j*23,277,1.3+noise(j));
  box(0,280,W,80,'#14283b');
  line([0,295,640,295],'#95bbbe',3);
  const count=r.turns.filter(x=>x<=t).length;
  const last=r.turns[count-1]??0, next=r.turns[count]??last+.75;
  const angle=tau*(count+(t-last)/(next-last))-.6;
  // Rear wheel, spokes, frame tubes, chain and chainring.
  for(let i=0;i<18;i++){
    const a=angle*2.7+i*tau/18;
    line([-99,185,-99+245*Math.cos(a),185+245*Math.sin(a)],'#93abba',2);
  }
  dot(-99,185,245,null,'#142331',23);
  dot(-99,185,236,null,'#b8cacf',4);
  for(const path of [[-25,193,210,187,115,-20],[210,187,450,-24]]){
    line(path,'#081827',28);line(path,'#139caf',21);line(path,'#50d5cf',6);
  }
  for(const side of [-1,1]){
    const y=187+side*87;
    line([-8,y-side*17,210,y],'#142331',10);
    for(let x=(angle*87*side)%12-12;x<=210;x+=12)
      dot(x,y-side*(210-x)*17/218,3,'#b3c5c7');
  }
  ctx.save();ctx.translate(210,187);ctx.rotate(angle);
  for(let i=0;i<46;i++){
    ctx.rotate(tau/46);box(-3,-91,6,13,'#c7d4da',2);
  }
  dot(0,0,77,null,'#0a1a28',18);dot(0,0,85,null,'#9bafbf',3);
  for(let i=0;i<5;i++){
    ctx.rotate(tau/5);line([0,0,63,38],'#12202e',17);dot(43,26,4,'#aec1cb');
  }
  line([-14,0,126,0],'#111e2a',24);line([0,-6,126,-6],'#667887',3);
  dot(0,0,11,'#bacbd3');dot(0,0,6,'#354f66');
  box(57,-14,44,28,'#08121c',8);dot(89,0,4,mint);
  ctx.translate(126,0);ctx.rotate(-angle);
  box(-28,-7,56,14,'#1a2834',4);box(-20,-3,40,6,gold,2);
  ctx.restore();
  tag(t>=5.25&&t<7.25?'SPRINT   ·   120 rpm':'CRUISE   ·   80 rpm',131,30,gold,16);
  tag(count+' crank turns',210,332,ice,16);

  const rpm=latest(r.rpm,t), received=r.counts.findLast(([at])=>at<=t);
  box(459,0,76,360,'#0c1826');
  box(372,97,245,70,'#778694',7);
  box(378,22,233,318,'#06131e',36);
  box(385,27,219,304,'#253749',29);
  box(394,44,201,270,'#091d2d',19);
  label('CADENCE',495,75,blue,15);
  label(rpm?Math.round(rpm):'–',495,127,ice,64);
  label('rpm',495,169,blue,16);
  for(const v of [80,100,120]) line([408,249-(v-80)*1.3,581,249-(v-80)*1.3],'#335168');
  box(408+173*5.25/15,190,173*2/15,67,'#ffcb6928');
  r.rpm.forEach(([at,v],i)=>{
    if(at>t) return;
    const x=408+173*at/15, y=249-(v-80)*1.3;
    line([x,y,408+173*Math.min(t,r.rpm[i+1]?.[0]??15)/15,y],mint,3);
    dot(x,y,3,mint);
  });
  if(received && t-received[0]<.3)glow(495,285,70,'#69f8d333');
  label(received?'Turn '+received[1]+' received':'Waiting for data',495,285,mint,16);
};

// Integrate the same prescribed flow as the cup up to the recorded closure.
scenes.espresso=(r,t)=>{
  const seconds=Math.max(0,Math.min(t,r.closed)-5);
  const grams=1.84*(seconds<1?seconds*seconds/2:seconds-.5);
  const scale=latest(r.samples,t), delivery=r.display.findLast(([at])=>at<=t);
  const stopped=t>=r.closed, closing=t>=r.command;
  box(0,0,W,H,shade(0,360,'#42364a','#9b6b5c'));
  for(let j=0;j<6;j++) for(let i=-1;i<9;i++)
    box(i*84+j%2*42,j*48,80,44,'#ffd89913',4);
  box(0,304,W,56,shade(304,360,'#e1ac79','#734835'));
  for(let i=0;i<28;i++)line([noise(i)*490,312+noise(i+30)*45,150+noise(i)*490,312+noise(i+30)*45],'#3617073a');
  const steel=(x,y,w,h)=>box(x,y,w,h,shade(y,y+h,'#d7e2e5','#81949f','#dce3e2','#546770'),6);
  box(30,46,325,282,'#263444',20);
  box(52,104,280,185,'#101d2b',8);
  glow(192,190,150,'#ec933e66');
  steel(20,22,346,75);
  box(38,36,310,46,'#283847',12);
  for(let i=0;i<3;i++)dot(70+i*38,59,12,i===0&&!stopped?mint:'#637c8e','#cad6d8',2);
  label(stopped?'CLOSED':closing?'CLOSING':'BREW',283,59,stopped?mint:gold,16);
  steel(119,97,146,23);steel(131,120,122,22);
  line([243,131,351,150],'#bbcbd3',12);line([286,139,371,154],'#111f2c',23);
  steel(171,141,42,15);
  if(t>5&&!stopped) for(const x of [181,203]){
    const w=2+2*clamp(seconds);
    line([x,155,x,249-grams*1.42],'#a44f1c',w);
    line([x+1,158,x+1,249-grams*1.42],'#efab52',1);
  }
  oval(261,214,21,22,null,'#c5dadc',7);
  box(131,171,122,91,'#d3eeff33',14);
  if(grams>0){
    const y=251-grams*1.42;
    box(137,y,110,252-y,shade(y,257,'#a45322','#401f16','#240e0b'),5);
    oval(192,y,55,4,'#e6a650');oval(192,y-1,46,2,'#ffd38e');
  }
  line([140,183,140,246,148,256,236,256,245,246,245,183],'#ebfcffb0',3);
  oval(192,175,60,6,null,'#e7fbff',3);
  for(let i=0;i<6;i++)line([224,240-i*10,240,240-i*10],'#edfaffbc',1.5);
  steel(36,297,315,19);
  box(75,262,234,37,'#08141f',8);
  label(scale===undefined?'TARE':(scale/10).toFixed(1)+' g',192,280,ice,21);
  box(397,23,222,308,'#0c1a28',21);
  const fresh=delivery && t-delivery[0]<.08;
  if(fresh)glow(425,58,22,'#69f8d356');
  dot(425,58,4,fresh?mint:'#3e566f');
  label('AT THE MACHINE',508,58,blue,15);
  label(!delivery?'–':(delivery[1]/10).toFixed(1)+' g',508,103,mint,43);
  label('Target   36.0 g',508,145,ice,17);
  box(416,173,184,12,'#324554',6);
  box(416,173,184*grams/40,12,gold,6);
  line([581.6,165,581.6,193],ice,3);
  label('IN THE CUP',508,219,gold,15);
  label(grams.toFixed(2)+' g',508,256,ice,34);
  label(stopped?'Flow stopped':closing?'Valve closing':t<5?'Pre-infusion':'Pouring',508,300,closing?mint:gold,17);
};

scenes.baggage=(r,t)=>{
  const xReader=320, speed=2.5, px=23;
  const colors=['#68c4cd','#ff8268','#e7ac58','#a69bdd','#9acf92','#f19d76'];
  box(0,0,W,H,shade(0,360,'#0e2038','#527491','#233449'));
  for(let i=0;i<9;i++){
    box(i*80-5,0,10,215,'#22364b');
    box(i*80+9,13,62,69,shade(13,82,'#a1cfdf','#567d96'));
    line([i*80+40,13,i*80+40,82],'#243b51',3);
  }
  box(0,191,W,74,'#142534');
  for(let i=-1;i<34;i++){
    const x=20*i+(t*speed*px)%20;
    box(x,196,17,48,shade(196,244,'#42566b','#98a9af','#4f6474'),3);
    dot(x+8,236,4,'#273b50');
  }
  box(0,247,W,12,'#a3b4bd');
  box(249,85,142,125,'#10283492',7);
  box(264,85,112,119,'#46657c',6);
  box(280,95,80,109,'#101e31');
  box(280,113,80,108,'#6bf9e124');
  for(const bag of r.bags){
    const x=xReader+(bag.start+speed*t-26)*px;
    if(x < -50 || x > 690)continue;
    const read=bag.read!==null&&t>=bag.read;
    const h=65+bag.id%3*9;
    ctx.save();ctx.translate(x,208);
    oval(0,5,39,7,'#06142075');
    for(const dx of [-24,24])dot(dx,0,6,'#0d1926','#91a3b1',1.5);
    box(-15,-h-14,30,20,'#142334',5);box(-10,-h-9,20,12,'#879baa',2);
    box(-34,-h,68,h-4,colors[bag.id-1],10);
    box(21,-h,12,h-4,'#15213148',6);
    for(let k=-26;k<25;k+=11)box(k,-h+6,4,h-16,'#19243633',2);
    box(-20,-h+14,37,35,'#f8f6e8',3);
    label(bag.id,-2,-h+33,'#192735',24);
    dot(21,-h+8,7,read?mint:'#1f374e','#123044',2);
    ctx.restore();
    if(read && t-bag.read<.42){
      line([x+21,216-h,320,99],mint,2);glow(x+21,216-h,24,'#69f8d3aa');
    }
  }
  box(243,28,154,73,'#142534',12);
  box(255,38,130,52,'#061620',8);
  label('IDENTIFIED',320,53,blue,13);
  label(r.reads.filter(([at])=>at<=t).length+' / 6',320,75,mint,23);
  box(295,98,50,5,mint,2);
  tag('2.5 m/s   →',85,54,ice,16);
  tag('26 m',552,54,ice,16);
  for(const bag of r.bags){
    const x=25+(6-bag.id)*100, read=bag.read!==null&&t>=bag.read;
    const status=read?'Read':t>bag.crossing+.7?'Missed':'Waiting';
    box(x,277,89,65,'#091d2e',10);
    label('BAG-'+bag.id,x+44,295,ice,15);
    label(status,x+44,321,read?mint:status==='Missed'?red:'#9db6c9',16);
  }
};
