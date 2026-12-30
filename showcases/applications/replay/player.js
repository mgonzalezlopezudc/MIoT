const catalog = {
  alpine: {
    title:'The broken mountain link', protocol:'RPL  /  6LoWPAN', still:11.2, key:10.45, posterRun:1,
    question:'A radio link fails just before a gust. What wind speed reaches the valley?',
    captures:[
      ['alpine','Adaptive','Reading 11 takes two radio hops. Node 3 transmits at #4836 and relay B, node 2, forwards it at #4864. Each event lists three other radios. Check the event record for the successful receptions at B and the valley.']
    ],
    watch:'At 9 s the summit loses its link to A. The replay slows down for the first reading that makes it through B. Look at the strip below each mountain. Each square marks one report. Green means delivered, amber means waiting and red means still missing after half a second.',
    limits:'The radio network measures routes and packet times. The illustrated wind jumps from 8 to 24 m/s at 10 s. The valley holds the value from the most recent delivery. The scenery and cable cars have no effect on the radio links.',
    // Expand 14 ms around reading 11, including both radio hops.
    playback:[[0,0],[2,4],[7,9],[8,9.499],[11,9.513],[13,10.5],[19,18]]
  },
  ramen: {
    title:'The midnight ramen counter', protocol:'MQTT 5  /  Shared subscriptions', still:8.8, key:11.1,
    question:'Six customers order ramen. Why do the two cooks make twelve bowls?',
    captures:[
      ['ramen','Shared','Follow the first two orders on ramen/orders. At #426 the switch forwards the first order to station[0]. At #497 it forwards the second to station[1]. Each set of four hops carries one order from the terminal through the broker to a cook.']
    ],
    watch:'Each coloured ticket marks an order that reached that cook. Watch ticket 1 light up twice in A. In B, the broker gives each order to one member of a shared group. At 11.1 s the group has finished all six bowls. Both independent cooks are still busy.',
    limits:'The one-byte order numbers and arrival times come from MQTT clients. Each cook takes 2.2 s per ticket in arrival order. That kitchen rule and the resulting bowls are illustrations. Both runs keep the two clients connected at QoS 0.'
  },
  observatory: {
    title:'A window for meteors', protocol:'LwM2M  /  Queue Mode', still:330, key:330, posterRun:1,
    question:'Both controllers wake before the meteor shower. Why does only one dome open?',
    captures:[
      ['observatory','Timely','The controller sends an Update at #54. The server answers at #81 and releases the waiting Write at #84. Follow message ID 57043 to the reply at #115. The response code 2.04 means Changed.']
    ],
    watch:'The server queues a Write at 121 s. The original registration runs out at 301 s unless the device renews it. In A the controller wakes ten seconds late. In B it wakes ten seconds early and the server sends the command. Watch the shutters part before the first meteor.',
    limits:'The simulation measures one wired management exchange. A successful Write of 1 to a local resource triggers the illustrated dome. The eight-second opening and the shower from 320 to 340 s are scripted. The deadline marker stays at the original expiry time in both panels.',
    playback:[[0,0],[3,121],[7,290],[9,295],[13,320],[18,340],[19,350]]
  },
  fireworks: {
    title:'Fireworks on the harbour', protocol:'MQTT 5  /  Message expiry', still:8.68, key:8.68,
    question:'The display comes back online. Should it play every cue it missed?',
    captures:[
      ['fireworks-history','History','At 8.006052 s the broker accepts the returning display. At its application boundary, event #789 sends one connection acknowledgement (type 2) and five publications (type 3). The switch can carry several publications in one TCP segment.'],
      ['fireworks-fresh','FreshOnly','At #793 the broker forwards just cue 6. The MQTT packet identifier is 2 on this connection. The number 6 is in the delivered payload. The broker starts delivery before expiry, even though the cue reaches the display after its one-second lifetime.']
    ],
    watch:'Look at the numbered lights. Gold rings mark sent cues still waiting for delivery. Crossed numbers have expired. At 8.21 s five colours burst together in A. In B, just the rose cue survives the wait.',
    limits:'Both displays resume a saved MQTT session after the same six-second interruption. Only B puts a one-second expiry on each publication. Each received byte triggers a digital firework. The sky and ferry are illustrations.',
    playback:[[0,0],[3,2],[6,7.9],[7,8.2],[10,9.1],[16,15]]
  },
  manta: {
    title:'Manta after dark', protocol:'6TiSCH  /  Radio scheduling', still:4.55, key:6.78,
    question:'Every update arrives. Why does one tracker lose sight of the manta ray?',
    captures:[
      ['manta-retry','Hopping','Follow the second update. At #569 and #570 two radios send towards node 1 almost simultaneously. The camera, node 0, tries again one slotframe later at #654. Node 1 acknowledges at #665. The display gets the update 336 ms after sampling.'],
      ['manta-cell','Adaptive','With extra scheduled cells, node 0 sends the second update earlier, at 1.272120 s. Its acknowledgement starts at 1.275040 s. The display receives the update at 1.276288 s, just 76 ms after sampling.']
    ],
    watch:'The finder jumps to the position in the latest delivered update. Each square marks one reading. Grey means in flight, green means it arrived within 250 ms and amber means late. Both networks hop between channels. B also negotiates dedicated time slots.',
    limits:'A camera above the tank reports every 200 ms. A third radio sends competing traffic. The replay maps packet numbers to positions on a scripted path, which stops at the last sample. The 250 ms target is a choice for this tracking display.',
    playback:[[0,0],[1,1],[13,8.8],[16,11.5],[17,18]]
  },
  finish: {
    title:'The photo finish', protocol:'CoAP  /  Retransmission', still:2.96, key:5.82,
    question:'Two cars cross the line together. Can the timing desk recover the missing photo?',
    captures:[
      ['finish-non','NonConfirmable','At 3 s the desk sends a non-confirmable GET. The first Ethernet link corrupts it, so there is no corresponding hop from the switch to the server. No second request follows.'],
      ['finish-get','Confirmable','Find message ID 45891. After the failed attempt at #7, the desk sends the same GET at #16. The switch forwards it at #23. The camera returns the content in an acknowledgement at #34, which the switch forwards at #41.']
    ],
    watch:'At 3 s the camera freezes the race. Both requests fail. Restoring the link at 3.5 s leaves both desk screens blank. Watch B send the GET again at 5.646 s. The replay slows down for the two-millisecond round trip.',
    limits:'The camera serves a fixed 12-byte marker for the stored photo. The cars and image are illustrative. Both runs use the same scripted one-way outage. The replay shows eight seconds. The simulation checks for delivery through 25 s.',
    playback:[[0,0],[3,2.7],[5,3],[8,5.6458],[12,5.648],[15,8]]
  },
  stadium: {
    title:'The stadium light show', protocol:'MQTT', still:2.646, key:2.651,
    question:'If every wristband receives the cue, why does the crowd light up in a wave?',
    captures:[
      ["cue", "Immediate", "The controller publishes once on arena/cue. Events #3569 and #3576 show the two Ethernet hops to the MQTT broker. It supplies a copy for each subscribed wristband. Three of the 24 copies appear below. The switch sends them within a millisecond of each other, but the links add different delays. The timestamp in the cue lets the wristbands wait for the same beat."]
    ],
    watch:'Look at the second beat. In A, the first sector turns pink while the far side is still blue. In B, each wristband holds the cue until its local clock reaches the target. Step through the events to see the last arrivals before the flash.',
    limits:'Both runs deliver the same 72 MQTT messages over the same uneven links. Each bank of seats represents one of 24 receivers. The replay applies local timer errors of up to 1.2 ms and slows down near each beat.'
  },
  fire: {
    title:'The missing fire alarms', protocol:'IEEE 802.15.4  /  6LoWPAN', still:4.7, key:6.25,
    question:'Four sensors spot the same fire front. Should they all report at once?',
    captures:[
      ["alarm", "Staggered", "6LoWPAN lets one 100-byte UDP alarm travel over a radio with a 127-byte frame limit. Look for FRAG1 and FRAGN with the same tag. Each frame gets its own radio acknowledgment. Only after both fragments arrive can the gateway deliver the alarm. Staggering gives each sender time to complete both transmissions."]
    ],
    watch:'Every two seconds the front reaches another row. Gold sensors have detected fire. They turn green when the gateway knows. In B, each sensor waits an extra 50 ms compared with its neighbour. Count the gaps left in A after the third row.',
    limits:'Each sensor sends one 100-byte UDP alarm. The radio gets one channel assessment and no frame retries. The straight front is prescribed. Results describe this deliberately tight retry budget and one random seed.'
  },
  port: {
    title:'The cold chain blind spot', protocol:'MQTT  /  QoS 1', still:4.65, key:7.3,
    question:'A container is cold again when the monitor reconnects. Did it ever get warm?',
    captures:[
      ["retained", "Latest", "The MQTT broker retains the most recent reading. After reconnection it acknowledges the new subscription (type 9) and sends a single publication (type 3). The 36-byte message carries 4.1 °C."],
      ["queued", "Persistent", "The broker kept the subscription and queued both readings during the outage. Event #627 hands the 41-byte peak and the 36-byte recovery to TCP together. The monitor can now see the earlier 12 °C excursion."]
    ],
    watch:'The sensor publishes 12 °C during the outage. After reconnection, compare the dots in the shaded interval. A fresh subscription gets the last retained value. The persistent subscription also recovers the queued peak.',
    limits:'The simulation follows three readings from one refrigerated container. A dot in the Seen row is placed at the original sample’s publication time once it arrives. The crane illustrates the setting. The monitor outage is scripted.'
  },
  conveyor: {
    title:'The conveyor belt race', protocol:'IEEE 802.15.4  /  GTS', still:1.55, key:2.89,
    question:'Will a reserved radio slot get the sorting decision to the diverter in time?',
    captures:[
      ["polling", "Poll", "The coordinator buffers the decision so the scanner can request it when ready. Look for COMMAND at #135 between the scan and the reply. The link is quiet and the decision follows promptly."],
      ["reserved", "ReservedSlots", "A reserved slot gives the scanner a predictable opportunity to transmit without competing for the channel. The acknowledgment at #194 confirms the scan, but the reply slot has already passed. The intervening beacon at #208 explains the wait."]
    ],
    watch:'Check parcel 2 in B. Its 50 ms deadline passes before the reply. The reserved downlink slot falls before the uplink, so the reply has to wait for the next beacon. The quiet link lets A collect its reply promptly by polling.',
    limits:'Each run repeats 12 scanner exchanges. The strip measures time from each scan, with the travel limit in amber. The runs start parcels at different times because each exchange includes a fresh network join. Deadlines of 10, 50 and 180 ms are applied in replay.'
  },
  greenhouse: {
    title:'A greenhouse between polls', protocol:'CoAP  /  Observe', still:7.5, key:7.5,
    question:'Can a brief burst of heat disappear between two temperature checks?',
    captures:[
      ["observe", "Observe", "A single CoAP subscription lets the controller react between polls. Follow message ID 15430 from the probe’s PUT to the server’s acknowledgment. A second ID, 33524, pairs the change notification with the controller’s acknowledgment. Each packet appears on both sides of the switch."]
    ],
    watch:'From 6.1 to 8.2 s, the probe reads 30 °C. The next four-second poll comes too late. In B, CoAP Observe delivers a change notification and the vent opens. The lines at the bottom compare probe and controller readings. Green covers amber when they agree.',
    limits:'The controller opens at 28 °C and closes at 25 °C. Its decisions follow the client’s actual message arrivals. The same temperature schedule drives both runs, independent of vent position.'
  },
  drone: {
    title:'One pass over the fields', protocol:'MQTT-SN  /  Wi-Fi', still:9.18, key:15.8,
    question:'How many samples can a drone collect before it flies out of range?',
    captures:[
      ["discovery", "Discovery", "MQTT-SN can find a gateway and bind a topic at runtime. The fourth sensor, sensor[3], wakes at 11.6 s and waits until 12.296 s to search. Setup then takes about 3 ms. The first six rows cover discovery, connection and registration. The final row carries a sample."],
      ["direct", "Connectionless", "With the gateway address and topic identifier already known, the same sensor starts sending at 11.6 s. All four packets are publications (type 12). QoS −1 saves setup time and gives the sender no MQTT-SN delivery confirmation."]
    ],
    watch:'Each sensor has four samples. In A, discovery and connection setup use some of the contact window. In B, sensors know the gateway address and topic identifiers in advance. Watch which counters reach four before the aircraft moves on.',
    limits:'The drone follows a recorded INET path at 20 m/s. The oval shows a 12 m radio radius on a map with different scales along and across the flight path. Connectionless QoS −1 sends without an application acknowledgement.'
  },
  blackout: {
    title:'When the street goes silent', protocol:'MQTT  /  Last Will', still:1.25, key:7,
    question:'Eight lamps lose contact together. How long does the control room stay unaware?',
    captures:[
      ["wills", "ShortKeepAlive", "A lamp with a broken link cannot report its own outage. The MQTT broker publishes its stored Will when the keepalive deadline expires. Follow the first two Wills (type 3) and their acknowledgments (type 4) using identifiers 1 and 2. They alert control about 150 ms apart because the lamps connected at different times."]
    ],
    watch:'The beams go out together at 1.5 s. A red ring appears when control receives the broker’s offline message, called a Will. The broker infers failure sooner with a short keepalive. After 20 s watch the clients reconnect.',
    limits:'A beam represents the state of a communication link. The simulation corrupts outbound frames while the lights retain power. Green rings show a local connection. Reconnection does not by itself tell the controller that the lamp is back.'
  },
  firmware: {
    title:'The overnight update', protocol:'CoAP  /  DTLS  /  6LoWPAN', still:.34, key:.351,
    question:'Can sending blocks that need four radio fragments actually finish sooner?',
    captures:[
      ["frames", "LargeBlocks", "CoAP Block2 lets the client request the image in pieces. Here one 256-byte block needs four 6LoWPAN fragments. Match each DATA frame from node 1 to an ACK from node 0 with the same sequence number (DSN). Two such blocks still need fewer request and response exchanges than sixteen small blocks."]
    ],
    watch:'Each mark below the meter is a radio transmission. Small blocks avoid fragmentation, but the client requests 16 of them. Two large blocks carry the same 512 bytes. See which meter finishes first and count the exchanges it saves.',
    limits:'One meter downloads a synthetic image over a preconfigured IEEE 802.15.4 link. The clock includes modeled DTLS setup. The lower strip starts at the request and covers both radios, including link acknowledgements. Installation is outside the experiment.'
  },
  river: {
    title:'A flood warning downstream', protocol:'MQTT', still:14.5, key:10.1,
    question:'How much warning can the town gain if gauges sample faster as the river rises?',
    captures:[
      ["stage", "Adaptive", "MQTT routes readings by topic, so the upstream gauge can change its sampling rate without changing the dashboard’s subscription. Each group of four hops carries one stage/0 publication. The 2.5 m sample and the 3.0 m warning sample leave a second apart. Earlier sampling accounts for the extra warning time."]
    ],
    watch:'A gauge reaching 3 m should trigger a warning. A samples every six seconds. B speeds up to one-second intervals while the water rises from 2 m. Compare the warning lead at the bridge and the number of reports needed to gain it.',
    limits:'The river follows a prescribed wave with four seconds between stations. G1–G3 show the latest reports delivered to the dashboard. The town shows its local level. The sampling schedules were calculated for this wave in advance.'
  },
  parking: {
    title:'The last parking space', protocol:'MQTT', still:8.45, key:8.8,
    question:'What happens when the overhead sign is one car behind?',
    captures:[
      ["occupancy", "EventDriven", "The sign subscribes to parking/+/status once for all three spaces. When space 1 fills up, the sensor sends a publication (type 3) with identifier 2. The MQTT broker forwards it with identifier 4. Each acknowledgment (type 4) refers to just one connection. Reporting the change immediately keeps the sign current for the next driver."]
    ],
    watch:'At 8 s, all three monitored bays are taken. A still advertises space 3. B received the change as it happened. The yellow car illustrates the latest driver’s choice. A red arrow marks a wasted trip.',
    limits:'Four independent drivers pick the lowest-numbered space advertised as free. A samples every five seconds. B sends each change. The replay checks each choice against the same scripted occupancy. The drivers do not reserve or occupy a bay.'
  },
  cadence: {
    title:'The two-second sprint', protocol:'Bluetooth LE', still:7.15, key:7.12,
    question:'Can a bike computer miss a rider’s peak cadence?',
    captures:[
      ["ble-subscribe", "EverySecond · Connect", "The crank sensor advertises at #8. The computer requests a connection at #16. Follow the highlighted rows at the end. The computer writes the subscription at #233. The 10-byte frames carry no readings. The write response starts at #270."],
      ["ble-enable", "EverySecond · Subscribe", "The crank receives 12 04 00 01 00 at #238. Writing 1 to descriptor 4 enables notifications. The computer receives the response byte 13 at #275."],
      ["ble-turns", "EverySecond · Measure", "Compare #5299 and #6163. The count advances from 8 to 10. The clock wraps from 65,280 ticks to 768, an elapsed time of 1,024 ticks. Two turns in one second give 120 rpm."],
      ["cadence", "EverySecond · Display", "The sensor shows ten completed revolutions and the computer shows the rate calculated from the last two reports."]
    ],
    watch:'At 7.12 s both computers know about turn 10. A averages five turns over three seconds. B averages the last two turns over one second. Watch how long each display holds its peak after the sprint ends.',
    limits:'Both sensors see the same prescribed turns. The crank fields use the Cycling Speed and Cadence format inside a custom GATT service. The sensor reports at a fixed rate over a 30 ms connection. The replay interpolates pedal motion between turns.'
  },
  espresso: {
    title:'Stop at 36 grams', protocol:'Bluetooth LE', still:23.8, key:25.85,
    question:'How much coffee flows while the machine waits for the scale?',
    captures:[
      ["ble-weigh", "TenHertz · Radio traffic", "Find the two 19-byte frames from the scale at #22684 and #22792. Between them, the machine and scale exchange three pairs of empty 10-byte frames. Only the longer frames carry a weight."],
      ["ble-stop", "TenHertz · Threshold", "At #22689 the machine sees 35.9 g. The scale updates at #22774. At #22797 the machine receives 1b 03 00 69 01. The last two bytes encode 361 tenths of a gram."],
      ["espresso", "TenHertz · Stop", "The display changes to STOP at 25.123536 s. Flow continues for another 120 ms while the valve closes."]
    ],
    watch:'Look at the machine’s last received weight beside the actual cup mass. At 25.85 s the faster scale has already triggered a stop. The other machine still sees 35.9 g and keeps pouring.',
    limits:'The simulated scale sends tenths of a gram over a custom GATT characteristic. The same flow ramp, 30 ms connection and valve delay apply to both shots. The model omits scale noise, predictive stopping and residual drips.'
  },
  baggage: {
    title:'A bag goes unread', protocol:'Bluetooth LE', still:4.5, key:2.4,
    question:'Can a tag announce itself before the bag leaves the reader?',
    captures:[
      ["ble-scan", "FastTags · Active scan", "The first three transmissions go unanswered. At #1140 the reader hears the next advertisement. It sends a request at #1159 and the tag replies at #1177. Tag indices start at zero, so tag[5] is BAG-6."],
      ["ble-name", "FastTags · Name", "The reader validates the response at #1191. In its bytes, 06 09 introduces the name and 42 41 47 2d 36 spells BAG-6. The reader records that name at #1192."],
      ["baggage", "FastTags · Position", "The tag is still approaching the reader when the count changes to one. The bag passes the reader about 615 ms later."]
    ],
    watch:'Follow bag 6 at the front of the line. The reader needs a scan response to learn its name. Shorter advertising intervals give each tag more chances to complete the exchange. Compare the total advertising traffic below.',
    limits:'Six synthetic tags pass one active scanner at 2.5 m/s. The light band illustrates proximity. The radio model decides reception. This seed uses a clear path, low transmit power and a deliberately short range. One pass cannot predict an airport’s read rate.'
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
    const run=traces[id][data.posterRun??(id==='greenhouse'||id==='firmware'?1:0)];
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
function showCaptures(id) {
  $('packets').open=false;
  $('captures').replaceChildren();
  for(const [name,config,description] of catalog[id].captures) {
    const figure=document.createElement('figure');
    const caption=document.createElement('figcaption');
    const label=document.createElement('strong');
    label.textContent=config;
    caption.append(label,description);
    const link=document.createElement('a');
    const image=document.createElement('img');
    image.alt=catalog[id].title+' · '+config+' packet traffic in Qtenv';
    image.loading='lazy';
    link.href=image.src='packets/'+name+'.png';
    link.target='_blank';
    link.rel='noopener';
    link.append(image);
    figure.append(caption,link);
    $('captures').append(figure);
  }
  $('guide').href='../'+id+'/'+$('guide').dataset.page;
}
function details(id) {
  scene=id;pair=traces[id];duration=Math.max(...pair.map(r=>r.duration));
  const data=catalog[id],index=ids.indexOf(id);
  const next=ids[(index+1)%ids.length];
  $('prev').href='#'+ids[(index+ids.length-1)%ids.length];
  $('next').href=$('following').href='#'+next;
  $('following').textContent=catalog[next].title+' →';
  $('chapter').textContent=number(index)+' / '+ids.length+'     ·     '+data.protocol;
  for(const name of ['title','question','watch','limits']) $(name).textContent=data[name];
  $('panels').replaceChildren();$('records').replaceChildren();$('results').replaceChildren();
  $('log').open=false;
  showCaptures(id);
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
  knots=data.playback??(id==='stadium'?[[0,0],[1,1.10],[4,1.26],[5,2.6],[8,2.76],[9,4.1],[12,4.26],[13,5]]:
        id==='espresso'?[[0,0],[7,24.5],[14,26.5],[15,duration]]:
        id==='firmware'?[[0,0],[1,.2],[14,.48],[15,duration]]:[[0,0],[id==='conveyor'?22:15,duration]]);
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
