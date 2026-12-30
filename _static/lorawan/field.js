// SPDX-License-Identifier: LGPL-3.0-or-later
// Times are simulation seconds. Panel state comes from the same clock in both runs.
const $ = selector => document.querySelector(selector);
const green = "#00796b", orange = "#b0431d", ink = "#133740", pale = "#c9dbd6";
const slider = $("input");
const last = (points, t) => points.findLast(p => p[0] <= t);
const text = (x, y, label, style = "") => `<text x="${x}" y="${y}" ${style}>${label}</text>`;
const line = (x, y, X, Y, color = pale, style = "") =>
    `<path d="M${x} ${y} L${X} ${Y}" stroke="${color}" ${style}/>`;
const mid = 'text-anchor="middle"';
const temp = value => (value / 10).toFixed(1) + " °C";
// The replay also opens directly from a checkout, alongside its RST guides.
const iconRoot = $("#exchange").dataset.guide === "rst" ? "../../../doc/src/icons" : "../../../_static/icons";
const icon = (name, x, y) => `<image href="${iconRoot}/${name}.svg" x="${x}" y="${y}" width="34" height="34"/>`;

function water(run, t) {
    const site = run.sites[1], sample = last(site.samples, t), receipt = last(site.rx, t);
    const tx = site.tx.filter(p => p[0] <= t);
    const received = site.rx.filter(p => p[0] <= t);
    const dial = (x, device, title, point) => {
        const digits = point ? String(point[1]) : "·····";
        const status = !point ? "No reading" : point[2] ? "Check for a leak" : "No alarm";
        return icon(device, x-87, 15) + text(x+17, 38, title, mid) +
            `<rect x="${x-86}" y="57" width="172" height="70" rx="8" fill="${ink}"/>` +
            text(x, 102, digits, mid + ' fill="white" font-size="33" letter-spacing="5" font-family="monospace"') +
            text(x, 152, status, mid + ` font-weight="650" fill="${point?.[2] ? orange : ink}"`);
    };
    let svg = dial(111, "meter", "Meter 1 · litres", sample) + dial(389, "display", "Utility desk · litres", receipt);
    svg += line(203, 92, 297, 92, green, 'stroke-dasharray="4 5" stroke-width="2"') +
        text(250, 79, "1.6 km", mid) + text(24, 189, "Reports received");
    site.tx.forEach(([start, stop], i) => {
        const done = site.rx[i]?.[0] <= t;
        const color = done ? green : !site.rx[i] && stop <= t ? orange : start <= t ? ink : pale;
        svg += `<rect x="${160 + 35*i}" y="174" width="27" height="18" rx="4" fill="${color}"/>`;
    });
    const details = receipt ? "The latest report reached the desk at " + clock(receipt[0]) + "."
        : "The utility has no distant reading yet. Silence cannot rule out a leak.";
    return [svg, received.length + " of " + tx.length + " received", receipt?.[2] ? "Inspect the site" : "Meter 1", details];
}

function cold(run, t) {
    const site = run.sites[0], receipt = last(site.rx, t);
    const x = time => 46 + 427 * time / run.end, y = value => 178 - (value - 30) * 2;
    let svg = icon("radio", 44, -30) + line(87, -13, 118, -13, ink, 'stroke-width="3"') +
        text(126, -8, "Local probe") + icon("display", 278, -30) +
        `<circle cx="326" cy="-13" r="6" fill="${green}"/><circle cx="342" cy="-13" r="6" fill="${orange}"/>` +
        text(357, -8, "Delivered to desk") +
        '<rect x="46" y="18" width="427" height="60" fill="#faeae2"/>';
    for (const n of [4, 6, 8, 10])
        svg += text(9, y(n*10)+5, n + "°") + line(46, y(n*10), 473, y(n*10), n === 8 ? orange : pale);
    for (const n of [0, 10, 20, 30, 40])
        svg += text(x(n*60), 201, n + "m", mid);
    const points = site.samples.filter(p => p[0] <= t).map(([time,v]) => x(time)+","+y(v));
    svg += `<polyline points="${points.join(" ")}" fill="none" stroke="${ink}" stroke-width="3"/>`;
    svg += line(x(t), 18, x(t), 177, ink, 'stroke-dasharray="4 4"');
    for (const [time, v, alert] of site.rx)
        if (time <= t)
            svg += `<circle cx="${x(time)}" cy="${y(v)}" r="6.5" fill="${alert ? orange : green}" stroke="white" stroke-width="2"/>`;
    return [svg, receipt ? "Desk reads " + temp(receipt[1]) : "Awaiting report", receipt?.[2] ? "Warm alarm" : "No active alarm",
        receipt ? "Last report at " + clock(receipt[0]) + ". " + (receipt[2] ? "Check the cabinet." :
            site.rx[site.rx.indexOf(receipt)-1]?.[2] ? "The probe has cooled." : "Routine temperature update.") : "The logger has yet to report."];
}

function bins(run, t) {
    let svg = "", selected = [], fresh = 0;
    run.sites.forEach((site, i) => {
        const reading = last(site.rx, t);
        const current = reading && reading[0] >= 10801;
        if (current) fresh++;
        if (reading?.[2]) selected.push(i);
        const x = 14 + i%6 * 80, y = 8 + Math.floor(i/6) * 105;
        const level = reading ? reading[1] * .53 : 0;
        const fill = current ? (reading[2] ? orange : green) : "#92a9ad";
        svg += `<g transform="translate(${x} ${y})">
          <rect x="12" y="11" width="47" height="56" rx="5" fill="white" stroke="${pale}" stroke-width="2"/>
          <rect x="14" y="${65-level}" width="43" height="${level}" rx="3" fill="${fill}"/>
          <rect x="8" y="6" width="55" height="6" rx="3" fill="${ink}"/>
          <path d="M16 68h7m25 0h7" stroke-width="5" stroke="${ink}"/>
          ${text(35, 91, i + " · " + (reading ? reading[1] + "%" : "—"), mid)}
          </g>`;
    });
    return [svg, fresh + " of 12 fresh", selected.length + " pickups",
        (selected.length ? "Collect from bins " + selected.join(", ") + ". " : "") +
        (fresh === 12 ? "Survey complete." : "Check the remaining sites before skipping them.")];
}

const scenes = {
    water: {
        title: "Did the leak warning reach the utility?",
        intro: "The distant meter records water use every hour. After 24 nonzero hourly readings, it sends a warning. A lower data rate (DR) can help a weak signal reach the gateway.",
        names: ["FastMeters", "EdgeMeter"], labels: ["DR5 at both meters", "DR2 at the distant meter"],
        packets: [
            ["fastmeters-packets", "Event #500 sends the warning. Seven radio paths appear, but neither gateway forwards it."],
            ["edgemeter-packets", "The slower uplink at #584 reaches gateway A. Look for its new 78-byte report at #597."]
        ],
        focus: 86413, draw: water,
        legend: "Distant meter only · Green means received, rust means missing, pale means pending. The near meter is in the event list."
    },
    cold: {
        title: "Did the refrigerator get too warm?",
        intro: "The cabinet door opens during restocking. Both probes sample once a minute. Only one sends an extra report after three readings above 8 °C.",
        names: ["Periodic", "LocalAlarm"], labels: ["Every 20 minutes", "Also send alarm changes"],
        packets: [
            ["periodic-routine", "Six gateway reports carry three routine readings. None covers the warm spell at 601 s."],
            ["localalarm-packets", "The alert at #56 generates two reports. At #88 the server asks A to send the acknowledgement at #97."]
        ],
        focus: 660, draw: cold,
        legend: "Line · local air probe. Dots · readings delivered to the desk. Shading · above the example threshold."
    },
    bins: {
        title: "Which bins make the morning route?",
        intro: "Twelve bins take a second reading together at 03:00:01 elapsed. Dispatch needs fresh readings of at least 80% by 03:06:00.",
        names: ["FleetBurst", "Staggered"], labels: ["One-second upload window", "Five-minute upload window"],
        packets: [
            ["fleetburst-pair", "Bins 8 and 9 overlap for 5.915 ms on the same channel. Both gateways lose both frames."],
            ["staggered-pair", "Bin 9 now transmits almost a minute after bin 8. Two reports at #953 and #958 deliver one update."]
        ],
        focus: 11160, draw: bins,
        legend: "Bin ID · last delivered fill. Grey means old, green means below 80%, rust means collect. Empty outlines have no data."
    }
};

let scene, time, events, animation, times;
function clock(seconds) {
    const ms = Math.round(seconds * 1000);
    const pad = n => String(Math.floor(ms / n) % 60).padStart(2, "0");
    return [3600000, 60000, 1000].map(pad).join(":") + "." + String(ms%1000).padStart(3, "0");
}
function render(t) {
    time = t;
    slider.value = t;
    $("#clock").value = clock(t);
    $("#prev").disabled = t <= 0;
    $("#next").disabled = t >= +slider.max;
    scene.names.forEach((name, i) => {
        const run = runs[name];
        const [svg, result, state, note] = scene.draw(run, t);
        const sites = scene.draw === water ? [run.sites[1]] : run.sites;
        const tx = sites.flatMap(site => site.tx).filter(p => p[0] <= t);
        const airtime = tx.reduce((sum, [start, end]) => sum + Math.min(t, end) - start, 0);
        const scope = scene.draw === water ? "Meter 1" : scene.draw === cold ? "Probe" : "Fleet";
        document.querySelectorAll("article")[i].innerHTML =
            `<div class="caption"><span>${name}</span><span>${i ? "B" : "A"}</span></div>
             <h2>${scene.labels[i]}</h2><svg viewBox="${scene.draw === cold ? "0 -40 500 256" : "0 0 500 216"}" role="img" aria-label="${scene.labels[i]} · ${result}">${svg}</svg>
             <div class="metric"><strong>${result}</strong><span>${state}</span></div><p>${note}</p>
             <div class="traffic">${scope} · ${tx.length} uplink${tx.length === 1 ? "" : "s"} · ${(airtime*1000).toFixed(1)} ms on air</div>`;
    });
    if ($("#events").open) {
        const current = events.findLastIndex(e => e[0] <= time);
        const log = $(".log");
        log.querySelector("[aria-current]")?.removeAttribute("aria-current");
        log.children[current]?.setAttribute("aria-current", "true");
    }
}
function pause() {
    cancelAnimationFrame(animation);
    animation = null;
    $("#play").textContent = "Play";
}
function jump(t) {
    pause();
    render(t);
}
function start() {
    if (animation) return pause();
    if (time >= +slider.max || time === scene.focus) render(0);
    let previous = performance.now();
    $("#play").textContent = "Pause";
    function frame(now) {
        const end = +slider.max;
        // The second survey is the busy part of the three-hour shift.
        const step = scene.draw === bins ? (time >= 10800 ? 25 : 1800) : end / 22;
        const limit = scene.draw === bins && time < 10800 ? 10800 : end;
        const t = Math.min(limit, time + Math.max(0, now-previous) * step / 1000);
        previous = now;
        render(t);
        if (t >= end) pause();
        else animation = requestAnimationFrame(frame);
    }
    animation = requestAnimationFrame(frame);
}
function selectScene() {
    const key = Object.hasOwn(scenes, location.hash.slice(1)) ? location.hash.slice(1) : "water";
    scene = scenes[key];
    for (const a of document.querySelectorAll("nav a"))
        if (a.hash === "#" + key) a.setAttribute("aria-current", "page");
        else a.removeAttribute("aria-current");
    $("h1").textContent = scene.title;
    $("#intro").textContent = scene.intro;
    $("#legend").textContent = scene.legend;
    $("#captures").innerHTML = scene.packets.map(([file, note], i) =>
        `<figure><figcaption><strong>${scene.names[i]}</strong> · ${note}</figcaption>
         <a href="../../../_static/lorawan/packets/${file}.png"><img loading="lazy" src="../../../_static/lorawan/packets/${file}.png"
         alt="Qtenv packet table for ${scene.names[i]}"></a></figure>`).join("");
    $("#guide").href = `../doc/${key}.${$("#exchange").dataset.guide}`;
    slider.max = runs[scene.names[0]].end;
    events = [];
    scene.names.forEach((name, j) => runs[name].sites.forEach((site, i) => {
        const label = (j ? "B" : "A") + " · Site " + i;
        for (const [t, end, hz, dr] of site.tx)
            events.push([t, label + " · TX on " + hz/1e6 + " MHz · DR" + dr + " · " + ((end-t)*1000).toFixed(3) + " ms"]);
        for (const [t, v, action] of site.rx) {
            const value = key === "cold" ? temp(v) : v + (key === "water" ? " L" : "%");
            events.push([t, label + " · Delivered " + value + (action ? " · Action" : "")]);
        }
    }));
    events.sort((a,b) => a[0]-b[0]);
    times = [...new Set([0, ...events.map(e => e[0]), +slider.max])];
    $(".log").replaceChildren(...events.map(([t, label]) => {
        const button = document.createElement("button");
        button.textContent = clock(t) + " · " + label;
        button.onclick = () => jump(t);
        return button;
    }));
    jump(scene.focus);
}
$("#play").onclick = start;
$("#prev").onclick = () => jump(times.findLast(t => t < time) ?? 0);
$("#next").onclick = () => jump(times.find(t => t > time) ?? +slider.max);
$("#key").onclick = () => jump(scene.focus);
slider.oninput = () => jump(+slider.value);
$("#events").ontoggle = () => render(time);
window.onhashchange = selectScene;
selectScene();
