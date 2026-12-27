// Selected Diamond run 0 events, with transmission starts from the radio log.
// The drawing advances by event, not at simulation speed.
(() => {
  const events = [
    ["6.761616", "A", "Reading 15 reaches the gateway through A."],
    ["7.000000", "break", "The sensor loses its link to A. Reading 16 is ready."],
    ["7.001280", "attempt", "The sensor sends reading 16 toward A."],
    ["7.005296", "break", "The first attempt goes unacknowledged."],
    ["7.006336", "attempt", "First retry of reading 16."],
    ["7.011712", "attempt", "Second retry. The link is still down."],
    ["7.016128", "attempt", "Last retry. Reading 16 never reaches the gateway."],
    ["7.020144", "parent", "The sensor selects B. The gateway still has reading 15."],
    ["7.251920", "send", "The sensor transmits reading 17, generated at 7.250000 s."],
    ["7.258800", "relay", "B forwards reading 17 to the gateway."],
    ["7.262256", "B", "Reading 17 arrives. The outage ends after 262.256 ms."],
  ];
  const paths = {
    A: "M92 122L320 40 548 122", attempt: "M92 122L206 81",
    parent: "M92 122L320 204", send: "M92 122L320 204",
    relay: "M320 204L548 122", B: "M92 122L320 204 548 122",
  };
  const path = document.getElementById("route-path");
  const play = document.getElementById("route-play");
  const back = document.getElementById("route-back");
  const next = document.getElementById("route-next");
  let step = 0;
  let timer;

  function pause() {
    clearInterval(timer);
    timer = null;
    play.textContent = step === events.length - 1 ? "Replay" : "Play";
  }

  function show() {
    const [time, action, text] = events[step];
    for (const animation of path.getAnimations()) animation.cancel();
    path.setAttribute("d", paths[action] || "");
    path.setAttribute("stroke-dasharray", action === "parent" ? ".06 .04" : "none");
    document.getElementById("route-break").style.display = step ? "" : "none";
    document.getElementById("route-event").textContent = time + " s · " + text;
    back.disabled = step === 0;
    next.disabled = step === events.length - 1;
    if (next.disabled) pause();
    if (["attempt", "send", "relay"].includes(action) &&
        !matchMedia("(prefers-reduced-motion: reduce)").matches)
      path.animate([{strokeDasharray: "0 1"}, {strokeDasharray: "1 0"}], 600);
  }

  back.onclick = () => { step--; pause(); show(); };
  next.onclick = () => { step++; pause(); show(); };
  play.onclick = () => {
    if (timer) return pause();
    if (next.disabled) step = 0;
    show();
    play.textContent = "Pause";
    timer = setInterval(() => { step++; show(); }, 2300);
  };
  show();
  document.getElementById("route-replay").hidden = false;
})();
