// Each lane contains timestamps from the same run as its illustration.
// Keep measured traffic separate from scheduled inputs and replay decisions.
const violet='#c5a6ff';
const tracks={
  alpine:r=>[
    ['Sensor sends',mint,r.samples.map(d=>d.sent)],
    ['Link fails',gold,[r.fault]],
    ['Parent changes',mint,r.switch_time===null?[]:[r.switch_time]],
    ['Via relay A',mint,r.samples.filter(d=>d.relay==='A').map(d=>d.relay_received)],
    ['Via relay B',mint,r.samples.filter(d=>d.relay==='B').map(d=>d.relay_received)],
    ['Valley receives',mint,r.samples.filter(d=>d.received!==null).map(d=>d.received)],
    ['Gust starts',gold,[r.gust]]],
  ramen:r=>[
    ['Orders sent',mint,r.orders.map(o=>o.sent)],
    ...[1,2].map(n=>['At station '+n,mint,r.orders.flatMap(o=>o.deliveries.filter(d=>d.station===n).map(d=>d.received))]),
    ['Cooking starts',violet,r.orders.flatMap(o=>o.deliveries.map(d=>d.cook_start))],
    ['Bowls ready',violet,r.orders.flatMap(o=>o.deliveries.map(d=>d.cook_end))]],
  observatory:r=>[
    ['Registered',mint,[r.registration]],
    ['Write due',gold,[r.queued]],
    ['Original expiry',gold,[r.expiry]],
    ['Update sent',mint,[r.wake]],
    ['Write arrives',mint,r.action===null?[]:[r.action]],
    ['Reply arrives',mint,r.result===null?[]:[r.result]],
    ['Shower bounds',gold,[r.meteor_start,r.meteor_end]]],
  fireworks:r=>[
    ['Cues sent',mint,r.cues.map(c=>c.sent)],
    ['Stop / restart',gold,[r.offline,r.restart]],
    ['Cues expired',mint,r.cues.filter(c=>c.expired!==null).map(c=>c.expired)],
    ['Queue released',mint,[r.release]],
    ['Session resumed',mint,[r.resumed]],
    ['Cues received',mint,r.cues.filter(c=>c.received!==null).map(c=>c.received)]],
  manta:r=>[
    ['Camera sends',mint,r.readings.map(p=>p.sent)],
    ['Deadlines',gold,r.readings.map(p=>p.sent+r.deadline)],
    ['At display',mint,r.readings.filter(p=>p.received!==null).map(p=>p.received)],
    ['Late arrivals',violet,r.readings.filter(p=>p.received!==null&&p.received-p.sent>r.deadline).map(p=>p.received)]],
  finish:r=>[
    ['GET attempts',mint,r.shot.attempts],
    ['Link restored',gold,[r.recovery]],
    ['At camera',mint,r.shot.camera===null?[]:[r.shot.camera]],
    ['At desk',mint,r.shot.received===null?[]:[r.shot.received]]],
  cadence:r=>[
    ['Crank turns',gold,r.turns],
    ['Samples',mint,r.sent.map(([t])=>t)],
    ['At computer',mint,r.counts.map(([t])=>t)],
    ['RPM updates',violet,r.rpm.map(([t])=>t)]],
  espresso:r=>[
    ['On scale',gold,r.samples.map(([t])=>t)],
    ['At machine',mint,r.display.map(([t])=>t)],
    ['Stop command',violet,[r.command]],
    ['Valve closes',violet,[r.closed]]],
  baggage:r=>[
    ['Pass reader',gold,r.bags.map(b=>b.crossing)],
    ['Name received',mint,r.reads.map(([t])=>t)]],
  stadium:r=>[
    ['Cue arrivals',mint,r.cues.map(c=>c.received)],
    ['Target beats',gold,[...new Set(r.cues.map(c=>c.target))]],
    ['Lights switched',violet,r.cues.map(c=>c.lit)]],
  fire:r=>[
    ['Fire detections',gold,r.sensors.map(s=>s.detected)],
    ['Alarms sent',mint,r.sensors.map(s=>s.sent)],
    ['At gateway',mint,r.sensors.map(s=>s.reported).filter(t=>t!==null)]],
  port:r=>[
    ['Publications',mint,r.temperatures.filter(d=>d.source==='published').map(d=>d.time)],
    ['Stop / restart',gold,[2,7]],
    ['At monitor',mint,r.temperatures.filter(d=>d.source==='received').map(d=>d.time)]],
  conveyor:r=>[
    ['Scan requests',mint,r.packages.map(p=>p.scanned)],
    ['Report on air',mint,r.packages.map(p=>p.uplink)],
    ['At controller',mint,r.packages.map(p=>p.coordinator)],
    ['Reply on air',mint,r.packages.map(p=>p.downlink)],
    ['At scanner',mint,r.packages.map(p=>p.decision)],
    ['Deadlines',gold,r.packages.map(p=>p.deadline)]],
  greenhouse:r=>[
    ['Probe updates',mint,r.temperature.slice(1).map(p=>p[0])],
    ['Client sends',mint,r.outgoing],
    ['Readings in',mint,r.readings.map(p=>p[0])],
    ['Vent changes',violet,r.vent.slice(1).map(p=>p[0])]],
  drone:r=>[
    ['Contact starts',gold,r.contacts.map(p=>p[1])],
    ['Sensor sends',mint,r.sensors.flatMap(s=>s.uplink)],
    ['Sensor receives',mint,r.sensors.flatMap(s=>s.downlink)],
    ['Samples stored',mint,r.sensors.flatMap(s=>s.received)],
    ['Contact ends',gold,r.contacts.map(p=>p[2])]],
  blackout:r=>[
    ['Connected',mint,r.devices.map(d=>d.events[0][0])],
    ['Links fail',gold,r.devices.map(d=>d.events[1][0])],
    ['Wills received',mint,r.devices.map(d=>d.events[2][0])],
    ['Links restored',gold,r.devices.map(d=>d.events[3][0])],
    ['Reconnected',mint,r.devices.map(d=>d.events[4][0])]],
  firmware:r=>[
    ['Meter radio TX',mint,r.frames.filter(f=>!f.node).map(f=>f.time)],
    ['Server radio TX',mint,r.frames.filter(f=>f.node).map(f=>f.time)],
    ['Fragments sent',mint,r.fragments.map(f=>f.time)],
    ['CoAP blocks in',mint,r.blocks.map(b=>b.time)]],
  river:r=>[
    ['Gauge sends',mint,r.gauges.flatMap(g=>g.samples.map(s=>s[0]))],
    ['At dashboard',mint,r.gauges.flatMap(g=>g.samples.map(s=>s[1]))],
    ['Warning',violet,[r.warning]],
    ['Town at 3 m',gold,[r.town.arrival]]],
  parking:r=>[
    ['Bay readings',gold,r.devices.flatMap(d=>d.events.map(e=>e[0]))],
    ['Sign updates',mint,r.devices.flatMap(d=>d.displayed.map(e=>e[0]))],
    ['Driver checks',gold,r.decisions.map(d=>d.time)],
    ['Wrong choices',violet,r.decisions.filter(d=>d.success===false).map(d=>d.time)]]
};

function drawTracks(canvas,rows,now,duration) {
  ctx=canvas.getContext('2d');
  ctx.save();ctx.scale(canvas.width/W,canvas.height/H);
  box(0,0,W,H,'#0b1826');
  const x=t=>166+405*t/duration;
  for(const [a,c,name] of [[22,mint,'Network'],[152,gold,'Scenario'],[284,violet,'Decision']]){
    dot(a,28,5,c);label(name,a+14,28,ice,14,'left');
  }
  label('Count so far',616,28,'#b4c6de',14,'right');
  for(let n=0;n<5;n++){
    const t=n*duration/4;
    line([x(t),60,x(t),292],'#293b50');
    label(Number(t.toFixed(4))+' s',x(t),311,'#a6c1d9',13);
  }
  rows.forEach(([name,color,ts],i)=>{
    const y=60+(i+.5)*232/rows.length;
    label(name,17,y,ice,15,'left');
    label(ts.filter(t=>t<=now).length,615,y,color,16,'right');
    line([166,y,571,y],'#2d4459');
    for(const t of ts) box(x(t)-1.5,y-10,3,20,t<=now?color:'#536779',1.5);
  });
  line([x(now),54,x(now),292],ice,1.3);
  poly([x(now)-5,50,x(now)+5,50,x(now),58],ice);
  label('Select a row to jump to the nearest mark. Simultaneous events overlap.',320,340,'#bbccdc',14);
  ctx.restore();
}
