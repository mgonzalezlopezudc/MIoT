// All illustrations use a 640 × 360 coordinate system. Rebuild a frame from
// simulation time alone so seeking, reverse stepping and stills agree.
const scenes = {};
const W = 640, H = 360, tau = Math.PI * 2;
const mint = '#69f8d3', gold = '#ffcb69', red = '#ff795f', ice = '#e6f9ff', blue = '#72d4ff';
let ctx;
function render(canvas, scene, run, time, poster = false) {
  ctx = canvas.getContext('2d');
  ctx.save();
  ctx.scale(canvas.width/W, canvas.height/H);
  ctx.lineJoin = ctx.lineCap = 'round';
  ctx.clearRect(0,0,W,H);
  scenes[scene](run, time, poster);
  ctx.restore();
}
const clamp = (x, a=0, b=1) => Math.min(b, Math.max(a, x));
const mix = (a,b,f) => a+(b-a)*clamp(f);
const noise = i => (Math.sin(i*129.91+276.73)*4839.78 % 1+1)%1;
const latest = (list,t) => list.findLast(row => row[0]<=t)?.[1];
function shade(y0,y1,...colors) {
  const g=ctx.createLinearGradient(0,y0,0,y1);
  colors.forEach((v,i)=>g.addColorStop(i/(colors.length-1),v));
  return g;
}
function box(x,y,w,h,fill,r=0) {
  ctx.fillStyle=fill;
  if (!r) ctx.fillRect(x,y,w,h);
  else {ctx.beginPath(); ctx.roundRect(x,y,w,h,r); ctx.fill()}
}
function poly(points,fill,stroke,width=1) {
  ctx.beginPath();
  for(let i=0;i<points.length;i+=2) ctx.lineTo(points[i],points[i+1]);
  if(fill) {ctx.closePath();ctx.fillStyle=fill;ctx.fill()}
  if(stroke) {ctx.strokeStyle=stroke;ctx.lineWidth=width;ctx.stroke()}
}
const line = (points,color,width=1) => poly(points,null,color,width);
function oval(x,y,rx,ry,fill,stroke,width=1) {
  ctx.beginPath();ctx.ellipse(x,y,rx,ry,0,0,tau);
  if(fill) {ctx.fillStyle=fill;ctx.fill()}
  if(stroke) {ctx.strokeStyle=stroke;ctx.lineWidth=width;ctx.stroke()}
}
const dot = (x,y,r,fill,stroke,width) => oval(x,y,r,r,fill,stroke,width);
function glow(x,y,r,color) {
  const g=ctx.createRadialGradient(x,y,0,x,y,r);
  g.addColorStop(0,color);g.addColorStop(1,color.slice(0,7)+'00');
  box(x-r,y-r,2*r,2*r,g);
}
function label(text,x,y,color=ice,size=14,align='center',weight=650) {
  ctx.fillStyle=color;ctx.font=weight+' '+size+'px system-ui, sans-serif';
  ctx.textAlign=align;ctx.textBaseline='middle';ctx.fillText(text,x,y);
}
function tag(text,x,y,color=ice,size=14) {
  ctx.font='650 '+size+'px system-ui, sans-serif';
  const w=ctx.measureText(text).width+24;
  x=clamp(x,w/2+8,W-w/2-8);
  box(x-w/2,y-14,w,28,'#061523e8',7);
  label(text,x,y,color,size);
}
function skyline(y,base,windows='#ffdf91',scale=1) {
  for(let i=0;i<29;i++) {
    const x=i*24-8, h=scale*(18+noise(i)*74);
    box(x,y-h,27,h+2,base);
    if(i%4===0) line([x+6,y-h,x+6,y-h-15],base,2);
    for(let j=0;j<h-9;j+=9) for(let k=0;k<3;k++)
      if(noise(j*8+i*41+k)>.54) box(x+4+k*7,y-h+j+5,3.8,2.4,windows);
  }
}
function stars(n=85) {
  for(let i=0;i<n;i++) dot(noise(i)*W,noise(180+i)*170,.35+noise(i+42)*.7,'#e7fcffaa');
}
function tower(x,y,s=1) {
  ctx.save();ctx.translate(x,y);ctx.scale(s,s);
  poly([-10,0,0,-52,10,0],'#193149',ice,2);
  line([-7,-7,4,-21,-3,-31,2,-40],ice,1.4);
  dot(0,-53,4,mint);glow(0,-53,17,'#67ffedab');
  for(const a of [0,Math.PI]) for(const r of [9,15]) {
    ctx.beginPath();ctx.arc(0,-53,r,a-.77,a+.77);ctx.strokeStyle=mint;ctx.lineWidth=2;ctx.stroke();
  }
  ctx.restore();
}
function pine(x,y,s) {
  oval(x+3*s,y,8*s,3*s,'#081d2855');
  for(let i=0;i<3;i++){
    const a=y-(2+i*6)*s, w=(10-i*2)*s;
    poly([x-w,a,x,a-16*s,x+w,a],['#154441','#1d6450','#338765'][i]);
    poly([x-w,a,x,a-16*s,x,a],'#07384066');
  }
}
function packet(x,y,X,Y,f,color=mint) {
  if(f<0||f>1) return;
  const a=mix(x,X,f),b=mix(y,Y,f);
  line([x,y,X,Y],color+'55',1.5);
  line([mix(x,X,f-.15),mix(y,Y,f-.15),a,b],color,2);
  glow(a,b,13,color+'aa');dot(a,b,3.5,ice);
}
