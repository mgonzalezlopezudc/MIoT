// Harbour elevation. The crane is scenery. The readings are MQTT events.
scenes.port = (r,t,poster) => {
  const sent=r.temperatures.filter(d=>d.source==='published'&&d.time<=t);
  const seen=r.temperatures.filter(d=>d.source==='received'&&d.time<=t);
  const temp=sent.at(-1)?.value, offline=t>=2&&t<7;
  box(0,0,W,220,shade(0,220,'#223865','#bf6778','#ffb46e','#ffe1a0'));
  glow(190,138,144,'#ffb460ed');dot(190,138,35,'#fff1c6');
  skyline(211,'#604563','#ffce92',.63);
  skyline(225,'#353857','#ffb460',.45);
  box(0,224,W,136,shade(224,360,'#366183','#20425f','#0f263e'));
  for(let i=1;i<200;i++){
    const x=noise(i)*W,y=225+noise(i+100)*136;
    box(x+Math.sin(i+t)*4,y,noise(i+11)*40+2,1.8,Math.abs(x-170)<50?'#ffba8070':'#b2edff23');
  }
  // Ship, bridge and deck stacks.
  const container=(x,y,c)=>{
    box(x,y,53,21,c,1);box(x,y,53,2,'#ffffff50');
    for(let i=0;i<10;i++) box(x+3+i*5,y+3,2,16,'#080e233c');
    box(x+4,y+4,7,3,'#ffffffad');
  };
  ctx.save();ctx.translate(0,Math.sin(t*1.5)*1.6);
  poly([22,218,360,218,402,204,367,257,65,257,29,239],'#10243c');
  poly([41,245,375,245,367,257,65,257],'#ee7055');
  line([24,218,360,218,402,204],ice,3);
  label('MIoT',105,233,ice,14);
  for(let i=0;i<6;i++) dot(304+i*10,230,2.2,'#f5cb91');
  box(48,151,52,66,'#d0e4dc');box(40,158,68,17,'#ecfbf4');
  for(let j=0;j<3;j++) for(let i=0;i<5;i++) box(48+i*11,162+j*20,7,6,'#17405b');
  box(52,127,11,25,'#143851');box(52,127,11,6,red);tower(85,154,.55);
  const palette=['#d66b50','#4988a9','#d89647','#2a9087','#c44c51'];
  for(let j=0;j<3;j++) for(let i=0;i<4-j%2;i++) {
    if(j===2&&i===3) continue;
    container(109+i*54,195-j*22,palette[(j*3+i)%5]);
  }
  ctx.restore();
  // Quay, gantry rails and lifting cables.
  box(432,231,208,109,'#16263d');box(432,226,208,9,'#66799a');
  for(let i=0;i<5;i++) box(440+i*48,239,14,54,'#243d57');
  for(const x of [454,546]){
    line([x-9,225,x+21,75,x+50,225],'#732f41',13);
    line([x-9,225,x+21,75,x+50,225],'#ee7651',7);
  }
  line([298,93,475,29,596,90,475,47,341,93],'#3b304a',2);
  box(467,29,15,66,'#dd674e');box(270,88,356,16,'#ed7951');
  for(let i=0;i<14;i++) line([273+25*i,101,285+25*i,91,297+25*i,101],'#723947',2.8);
  box(501,104,32,24,'#edc576');box(506,108,22,12,'#103440');
  for(let i=0;i<2;i++) for(let j=0;j<2;j++) container(520+i*54,204-j*22,palette[3-i+j]);
  const x=mix(298,459,(t-3)/5),y=195-64*clamp((t-.8)/2.2)+72*clamp((t-8)/2.8);
  const heat=temp>8?red:mint;
  box(x-8,91,69,18,'#263f57',3);
  for(const dx of [7,46]) line([x+dx,109,x+dx,y],'#27334d',2);
  box(x-2,y-3,57,4,'#102038');
  glow(x+27,y+10,57,heat+'88');container(x,y,heat);
  if(poster) return;
  tag(temp?temp.toFixed(1)+' °C':'Probe ready',x+26,y-25,heat);
  box(15,14,222,70,'#081427e8',10);
  label(offline?'Monitor disconnected':'Monitor history',29,32,offline?gold:ice,14,'left');
  seen.forEach((d,i)=>label(d.value.toFixed(1)+'°',30+66*i,59,d.value>8?red:mint,20,'left'));
  if(!seen.length) label('Awaiting sample',29,57,'#abc7df',14,'left');
  // Place each received sample against its original publication time.
  box(14,285,612,62,'#071726ea',9);
  ['Sent','Seen'].forEach((name,i)=>label(name,27,303+25*i,ice,13,'left'));
  const axis=v=>88+v*43;
  box(axis(2),292,5*43,48,'#ffae541e',4);
  for(const y of [304,328]) line([88,y,605,y],'#456078',1);
  for(const d of sent){
    const c=d.value>8?red:mint;
    dot(axis(d.time),304,5,c);
    if(seen.some(v=>v.value===d.value)) dot(axis(d.time),328,5,c);
    else dot(axis(d.time),328,5,null,'#8ba4ba');
  }
  const pos=axis(t);
  line([pos,292,pos,339],ice,1);
};

scenes.blackout = (r,t,poster) => {
  box(0,0,W,H,shade(0,238,'#080e2d','#283578','#bb5e8e'));
  stars(130);glow(538,55,78,'#b4ceff66');dot(538,55,23,'#d6ecff');
  skyline(172,'#242a5c','#b2b8ea80',1.15);
  skyline(189,'#182043','#f4ac72af',.95);
  box(0,182,W,178,shade(182,H,'#192645','#091124'));
  for(let i=0;i<11;i++) {
    const x=-13+i*62,y=182-noise(i)*50;
    box(x,y,58,214-y,'#101831');
    poly([x-4,y,x+29,y-19,x+62,y],'#273855');
    for(let j=0;j<4;j++) for(let k=0;k<3;k++) {
      if(noise(i*33+j*4+k)>.5) box(x+6+13*j,y+6+k*13,7,7,'#f4b075a3');
    }
  }
  box(0,217,W,9,'#3f516c');box(0,230,W,62,'#111a30');
  line([0,231,W,231],'#7e96b4',2);line([0,291,W,291],'#7e96b4',2);
  for(let x=0;x<W;x+=42) box(x,260,21,2,'#d7c7919c');
  let known=0,lost=0,rejoined=0;
  r.devices.forEach((d,i)=>{
    const x=27+i*82, state=latest(d.events,t), on=!['Will delivered','link lost'].includes(state);
    const alarm=state==='Will delivered'||state==='link restored';
    if(alarm) known++;
    if(!on) lost++;
    if(state==='reconnected') rejoined++;
    // The amber beam visualizes a working uplink. Red is a delivered Will.
    line([x,222,x,149,x+9,140,x+25,140],'#070e23',6);
    line([x-1,219,x-1,149,x+8,139,x+24,139],'#7187ac',2);
    box(x-5,210,10,14,'#071121',2);
    box(x+12,138,20,6,'#202e48',3);
    if(on) {
      poly([x+14,144,x+29,144,x+66,250,x-22,250],shade(142,260,'#ffe284b0','#ffbe5711'));
      oval(x+22,250,42,10,'#ffc47125');
      glow(x+22,143,45,'#ffb554be');box(x+14,142,16,3,'#fff8c0',1);
    }
    const color=alarm?red:state==='reconnected'||state==='connected'?mint:'#8e9bb8';
    if(!poster) {
      dot(x+11,114,12,'#071424',color,1.5);label(i+1,x+11,114,color,12);
      if(alarm) glow(x+11,114,30,red+'59');
    }
  });
  for(let i=0;i<3;i++){
    const x=((t*61+217*i)%730)-50;
    glow(x+35,274,29,'#aae2ff66');
    box(x,266,37,15,['#459bca','#cd6956','#8094c8'][i],5);
    box(x+8,268,18,11,'#172e46',3);box(x+33,269,3,7,ice,2);
  }
  if(poster) return;
  tag(lost+' uplinks down',98,33,gold);
  tag(rejoined?rejoined+' clients back':known+' offline alerts',288,33,rejoined?mint:red);
  label('Lamp beam = uplink available',19,327,ice,14,'left');
  label('Red ring = offline alert received',621,327,red,14,'right');
};

function car(x,y,c,angle=0) {
  ctx.save();ctx.translate(x,y);ctx.rotate(angle);
  box(-25,-40,53,89,'#09101a88',15);
  for(const a of [-1,1]) for(const b of [-1,1]) box(a*21-3,b*26-8,7,17,'#081421',2);
  box(-22,-45,44,90,c,11);
  box(-20,-29,40,58,'#122639',8);
  box(-17,-13,34,32,c,6);box(-16,-11,32,3,'#ffffff36',2);
  for(const a of [-1,1]){
    box(a*13-5,-43,10,4,'#fff4c4',2);box(a*13-5,39,10,4,'#ff434d',2);
    box(a*23-4,-17,8,5,c,2);
  }
  ctx.restore();
}
scenes.parking = (r,t,poster) => {
  box(0,0,W,H,shade(0,H,'#354861','#253549','#1b2c3d'));
  for(let x=0;x<W;x+=80) line([x,0,x,H],'#ffffff07');
  for(let y=0;y<H;y+=80) line([0,y,W,y],'#ffffff07');
  box(0,0,W,42,'#122438');
  box(0,47,W,7,'#778ea0');box(0,305,W,7,'#778ea0');box(0,317,W,45,'#13283a');
  for(let j=0;j<7;j++){
    const x=29+j*96;
    line([x,56,x,191],'#98b2bd',3);
    box(x+22,67,52,6,'#91a1ac',2);
    if(j<2||j>4) car(x+48,127,['#538da7','#bb6959','#ba6359','#4ea080','#d9b670','#a3acbb','#587ca0'][j]);
  }
  for(const x of [60,155,251,347,443,539]){
    line([x,250,x+29,250,x+18,241,x+29,250,x+18,259],'#a2bace66',4);
    box(x,299,49,3,'#f6d88c88');
  }
  const choice=r.decisions.findLast(d=>d.time<=t);
  r.devices.forEach((d,i)=>{
    const x=269+i*96, real=latest(d.events,t),state=latest(d.displayed,t);
    const c=state==='free'?mint:state?red:'#9aaebe';
    const chosen=choice?.selected===i+1;
    if(chosen) box(x-44,57,88,134,'#ffca6525',4);
    label(i+1,x,123,'#ffffff52',36);
    if(real==='occupied') car(x,129,['#f69a59','#58bcb8','#da6678'][i]);
    glow(x,26,32,c+'77');dot(x,26,6,c);
    if(!poster) label(state==='free'?'FREE':state?'TAKEN':'···',x,12,c,11);
    if(chosen) {
      const col=choice.success?mint:red;
      line([x-24,212,x,196,x+24,212],col,5);
    }
  });
  if(choice) {
    const target=choice.selected?173+choice.selected*96:595;
    const x=mix(17,target,(t-choice.time)*1.5);
    car(x,251,'#f9d175',Math.PI/2);
  }
  if(poster) return;
  label('Overhead signs',18,24,ice,14,'left');
  label('Entrance',16,280,ice,13,'left');
  const msg=!choice?'Waiting for the first driver':choice.selected?
    'At '+choice.time+' s   /   Space '+choice.selected+' was '+(choice.success?'free':'already occupied'):
    'At '+choice.time+' s   /   No spaces advertised';
  label(msg,320,337,choice?.success===false?red:ice,16);
};
