const catalog = {
  stadium: {
    title:'The stadium light show', protocol:'MQTT', still:2.646, key:2.651,
    question:'If every wristband receives the cue, why does the crowd light up in a wave?',
    watch:'Look at the second beat. In A, the first sector turns pink while the far side is still blue. In B, each wristband holds the cue until its local clock reaches the target. Step through the events to see the last arrivals before the flash.',
    limits:'Both runs deliver the same 72 MQTT messages over the same uneven links. Each bank of seats represents one of 24 receivers. The replay applies local timer errors of up to 1.2 ms and slows down near each beat.'
  },
  fire: {
    title:'The missing fire alarms', protocol:'IEEE 802.15.4  /  6LoWPAN', still:4.7, key:6.25,
    question:'Four sensors spot the same fire front. Should they all report at once?',
    watch:'Every two seconds the front reaches another row. Gold sensors have detected fire. They turn green when the gateway knows. In B, each sensor waits an extra 50 ms compared with its neighbour. Count the gaps left in A after the third row.',
    limits:'Each sensor sends one 100-byte UDP alarm. The radio gets one channel assessment and no frame retries. The straight front is prescribed. Results describe this deliberately tight retry budget and one random seed.'
  },
  port: {
    title:'The cold chain blind spot', protocol:'MQTT  /  QoS 1', still:4.65, key:7.3,
    question:'A container is cold again when the monitor reconnects. Did it ever get warm?',
    watch:'The sensor publishes 12 °C during the outage. After reconnection, compare the dots in the shaded interval. A fresh subscription gets the last retained value. The persistent subscription also recovers the queued peak.',
    limits:'The simulation follows three readings from one refrigerated container. A dot in the Seen row is placed at the original sample’s publication time once it arrives. The crane illustrates the setting. The monitor outage is scripted.'
  },
  conveyor: {
    title:'The conveyor belt race', protocol:'IEEE 802.15.4  /  GTS', still:1.55, key:2.89,
    question:'Will a reserved radio slot get the sorting decision to the diverter in time?',
    watch:'Check parcel 2 in B. Its 50 ms deadline passes before the reply. The reserved downlink slot falls before the uplink, so the reply has to wait for the next beacon. The quiet link lets A collect its reply promptly by polling.',
    limits:'Each run repeats 12 scanner exchanges. The strip measures time from each scan, with the travel limit in amber. The runs start parcels at different times because each exchange includes a fresh network join. Deadlines of 10, 50 and 180 ms are applied in replay.'
  },
  greenhouse: {
    title:'A greenhouse between polls', protocol:'CoAP  /  Observe', still:7.5, key:7.5,
    question:'Can a brief burst of heat disappear between two temperature checks?',
    watch:'From 6.1 to 8.2 s, the probe reads 30 °C. The next four-second poll comes too late. In B, CoAP Observe delivers a change notification and the vent opens. The lines at the bottom compare probe and controller readings. Green covers amber when they agree.',
    limits:'The controller opens at 28 °C and closes at 25 °C. Its decisions follow the client’s actual message arrivals. The same temperature schedule drives both runs, independent of vent position.'
  },
  drone: {
    title:'One pass over the fields', protocol:'MQTT-SN  /  Wi-Fi', still:9.18, key:15.8,
    question:'How many samples can a drone collect before it flies out of range?',
    watch:'Each sensor has four samples. In A, discovery and connection setup use some of the contact window. In B, sensors know the gateway address and topic identifiers in advance. Watch which counters reach four before the aircraft moves on.',
    limits:'The drone follows a recorded INET path at 20 m/s. The oval shows a 12 m radio radius on a map with different scales along and across the flight path. Connectionless QoS −1 sends without an application acknowledgement.'
  },
  blackout: {
    title:'When the street goes silent', protocol:'MQTT  /  Last Will', still:1.25, key:7,
    question:'Eight lamps lose contact together. How long does the control room stay unaware?',
    watch:'The beams go out together at 1.5 s. A red ring appears when control receives the broker’s offline message, called a Will. The broker infers failure sooner with a short keepalive. After 20 s watch the clients reconnect.',
    limits:'A beam represents the state of a communication link. The simulation corrupts outbound frames while the lights retain power. Green rings show a local connection. Reconnection does not by itself tell the controller that the lamp is back.'
  },
  firmware: {
    title:'The overnight update', protocol:'CoAP  /  DTLS  /  6LoWPAN', still:.34, key:.351,
    question:'Can sending blocks that need four radio fragments actually finish sooner?',
    watch:'Each mark below the meter is a radio transmission. Small blocks avoid fragmentation, but the client requests 16 of them. Two large blocks carry the same 512 bytes. See which meter finishes first and count the exchanges it saves.',
    limits:'One meter downloads a synthetic image over a preconfigured IEEE 802.15.4 link. The clock includes modeled DTLS setup. The lower strip starts at the request and covers both radios, including link acknowledgements. Installation is outside the experiment.'
  },
  river: {
    title:'A flood warning downstream', protocol:'MQTT', still:14.5, key:10.1,
    question:'How much warning can the town gain if gauges sample faster as the river rises?',
    watch:'A gauge reaching 3 m should trigger a warning. A samples every six seconds. B speeds up to one-second intervals while the water rises from 2 m. Compare the warning lead at the bridge and the number of reports needed to gain it.',
    limits:'The river follows a prescribed wave with four seconds between stations. G1–G3 show the latest reports delivered to the dashboard. The town shows its local level. The sampling schedules were calculated for this wave in advance.'
  },
  parking: {
    title:'The last parking space', protocol:'MQTT', still:8.45, key:8.8,
    question:'What happens when the overhead sign is one car behind?',
    watch:'At 8 s, all three monitored bays are taken. A still advertises space 3. B received the change as it happened. The yellow car illustrates the latest driver’s choice. A red arrow marks a wasted trip.',
    limits:'Four independent drivers pick the lowest-numbered space advertised as free. A samples every five seconds. B sends each change. The replay checks each choice against the same scripted occupancy. The drivers do not reserve or occupy a bay.'
  }
};

const $=id=>document.getElementById(id);
const ids=Object.keys(catalog);
const number=i=>String(i+1).padStart(2,'0');
const reduced=matchMedia('(prefers-reduced-motion: reduce)').matches;
const seconds=t=>t.toFixed(3)+' s';
let timing=false;
let scene, pair, now=0, duration, times, playing=false, previous, panels, knots;
function gallery() {
  ids.forEach((id,i)=>{
    const data=catalog[id], tile=document.createElement('a');
    tile.href='#'+id; tile.className='tile';
    tile.innerHTML='<span class="num">'+number(i)+'</span><canvas width="1120" height="630" aria-hidden="true"></canvas>'+
      '<div class="copy"><h2>'+data.title+'</h2><p>'+data.question+'</p></div>'+
      '<div class="tag">'+data.protocol+'<span aria-hidden="true">↗</span></div>';
    $('grid').append(tile);
    const run=traces[id][id==='greenhouse'||id==='firmware'?1:0];
    render(tile.querySelector('canvas'),id,run,data.still,true);
  });
}
function pause() {
  playing=false;
  $('play').textContent=now>=duration?'↺':'▶';
  $('play').ariaLabel=now>=duration?'Replay':'Play';
}
function play() {
  if(now>=duration) seek(0);
  $('play').textContent='Ⅱ';$('play').ariaLabel='Pause';
  previous=performance.now();playing=true;
}
function seek(t) {
  now=clamp(t,0,duration);
  $('clock').textContent=seconds(now);
  $('seek').value=now;
  $('seek').style.setProperty('--progress',100*now/duration+'%');
  pair.forEach((r,i)=>{
    const event=r.events.findLast(e=>e[0]<=now);
    const p=panels[i];
    if(timing) drawTracks(p.canvas,p.rows,now,duration);
    else render(p.canvas,scene,r,now);
    p.time.textContent=seconds(event?.[0]??0);
    p.text.textContent=event?.[1]??'Waiting for first event';
  });
  if(now>=duration||!playing) pause();
}
function jump(t) {pause();seek(t)}
function step(dir) {
  const target=dir>0?times.find(t=>t>now):times.findLast(t=>t<now);
  jump(target??(dir>0?duration:0));
}
function frame(wall) {
  if(playing) {
    const delta=Math.min(.1,(wall-previous)/1000)*Number($('speed').value);
    const elapsed=interpolate(knots.map(([a,b])=>[b,a]),now);
    seek(interpolate(knots,elapsed+delta));
    previous=wall;
  }
  requestAnimationFrame(frame);
}
function details(id) {
  scene=id;pair=traces[id];duration=Math.max(...pair.map(r=>r.duration));
  const data=catalog[id],index=ids.indexOf(id);
  const next=ids[(index+1)%ids.length];
  $('prev').href='#'+ids[(index+ids.length-1)%ids.length];
  $('next').href=$('following').href='#'+next;
  $('following').textContent=catalog[next].title+' →';
  $('chapter').textContent=number(index)+' / 10     ·     '+data.protocol;
  for(const name of ['title','question','watch','limits']) $(name).textContent=data[name];
  $('panels').replaceChildren();$('records').replaceChildren();$('results').replaceChildren();
  $('log').open=false;
  const ticks=$('ticks').getContext('2d');
  ticks.clearRect(0,0,1500,34);
  $('seek').max=duration;
  $('end').textContent=seconds(duration);
  panels=pair.map((r,i)=>{
    const tag='<b>'+('AB'[i])+'</b> '+r.label;
    const panel=document.createElement('article');
    panel.className='panel side';
    panel.innerHTML='<h2>'+tag+'</h2><canvas width="1280" height="720" role="img" aria-label="'+
      data.title+', '+r.label+'"></canvas><div class="event"><time></time><span></span></div>';
    $('panels').append(panel);
    const values=document.createElement('section');
    values.className='values side';
    values.innerHTML='<h3>'+tag+'</h3><dl>'+r.metrics.map(([name,value])=>
      '<div><dt>'+name+'</dt><dd>'+value+'</dd></div>').join('')+'</dl>';
    $('results').append(values);
    const record=document.createElement('section');
    record.className='side';
    record.innerHTML='<h3>'+r.config+'</h3>';
    ticks.fillStyle=i?'#62e8c9':'#ffbc74';
    r.events.forEach(([time,text])=>{
      const button=document.createElement('button');
      button.innerHTML='<time>'+time.toFixed(6)+' s</time>';
      button.append(text);
      button.onclick=()=>{jump(time);$('panels').scrollIntoView({block:'center'})};
      record.append(button);
      ticks.fillRect(1498*time/duration,i?22:3,2.4,9);
    });
    $('records').append(record);
    const rows=tracks[id](r),canvas=panel.querySelector('canvas');
    canvas.onclick=e=>{
      if(!timing) return;
      const row=Math.floor((H*e.offsetY/canvas.clientHeight-60)*rows.length/232);
      const near=duration*(W*e.offsetX/canvas.clientWidth-166)/405;
      const points=rows[row]?.[2];
      if(points?.length) jump(points.reduce((a,b)=>Math.abs(a-near)<Math.abs(b-near)?a:b));
    };
    return {canvas,rows,time:panel.querySelector('time'),text:panel.querySelector('span')};
  });
  times=[...new Set(pair.flatMap(r=>r.events.map(e=>e[0])))].sort((a,b)=>a-b);
  // Wall seconds → simulation seconds. Stretch short cue bursts equally on both sides.
  knots=id==='stadium'?[[0,0],[1,1.10],[4,1.26],[5,2.6],[8,2.76],[9,4.1],[12,4.26],[13,5]]:
        id==='firmware'?[[0,0],[1,.2],[14,.48],[15,duration]]:[[0,0],[id==='conveyor'?22:15,duration]];
  jump(reduced?data.key:0);
  if(!reduced) play();
}
$('timing').onclick=()=>{
  timing=!timing;
  $('timing').ariaPressed=String(timing);
  $('timing').textContent=timing?'Scene':'Timing';
  $('panels').classList.toggle('chart',timing);
  seek(now);
};
function route() {
  const id=location.hash.slice(1),selected=ids.includes(id);
  pause();
  $('gallery').hidden=selected;$('detail').hidden=!selected;
  $('browse').style.visibility=selected?'visible':'hidden';
  document.title=(selected?catalog[id].title:'Application showcases')+' · MIoT';
  if(selected) {
    if(timing) $('timing').click();
    details(id);
  }
  else if(!$('grid').children.length) gallery();
  window.scrollTo(0,0);
}
$('about').onclick=()=>{pause();$('info').showModal()};
$('focus').onclick=()=>jump(catalog[scene].key);
$('play').onclick=()=>playing?pause():play();
$('back').onclick=()=>step(-1);
$('forward').onclick=()=>step(1);
$('seek').oninput=e=>jump(Number(e.target.value));
document.addEventListener('keydown',e=>{
  if($('detail').hidden||$('info').open||e.target.matches('select,input')) return;
  if(e.code==='Space'&&!e.target.matches('button,summary')){e.preventDefault();$('play').click()}
  else if(e.key==='ArrowRight') step(1);
  else if(e.key==='ArrowLeft') step(-1);
});
// The manual embeds a paused pair. It needs no animation loop or external images.
function preview(id) {
  const link=document.createElement('a');
  link.href='index.html#'+id;
  link.target='_top';
  link.ariaLabel='Play '+catalog[id].title;
  const still=document.createElement('canvas');
  still.width=2560;still.height=840;
  const context=still.getContext('2d');
  context.scale(2,2);
  const panel=document.createElement('canvas');
  panel.width=1280;panel.height=720;
  traces[id].forEach((r,i)=>{
    const x=i*640;
    render(panel,id,r,catalog[id].key);
    context.drawImage(panel,x,60,640,360);
    ctx=context;
    box(x,0,640,60,'#0c1c2f');
    label('AB'[i]+'   /   '+r.label,x+20,30,i?mint:gold,23,'left');
  });
  link.append(still);
  document.body.replaceChildren(link);
}
if(location.search==='?preview' && ids.includes(location.hash.slice(1))) preview(location.hash.slice(1));
else {
  window.addEventListener('hashchange',route);
  route();
  requestAnimationFrame(frame);
}
