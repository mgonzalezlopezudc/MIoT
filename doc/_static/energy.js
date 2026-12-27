// Reclassify the 15 energy.ini release runs described in lab-energy.
// For each deadline, count arrival - sent[sequence] <= deadline, pooling
// seeds 0 through 4. Pair energy in mJ is pooled.csv pair_J times 1000.
(() => {
  const deadlines = [0, 50, 100, 150, 200, 250, 500, 1000, 2000, 3000, 4000, 5000, 6000];
  const schedules = [
    ["Fixed", 328.265536046, [0, 0, 0, 0, 5, 5, 9, 11, 20, 25, 29, 39, 119]],
    ["Hopping", 336.943226855, [0, 5, 5, 5, 5, 5, 26, 54, 125, 180, 200, 200, 200]],
    ["Adaptive", 358.822829857, [0, 85, 145, 195, 200, 200, 200, 200, 200, 200, 200, 200, 200]],
  ];
  const limit = document.getElementById("energy-limit");
  const bars = document.getElementById("energy-bars");
  for (const ms of deadlines) limit.add(new Option(ms, ms, ms === 250, ms === 250));

  function update() {
    bars.replaceChildren();
    for (const [name, energy, counts] of schedules) {
      const count = counts[limit.selectedIndex];
      const label = document.createElement("strong");
      label.textContent = name;
      const bar = document.createElement("meter");
      bar.max = 200;
      bar.value = count;
      bar.setAttribute("aria-label", name + " timely deliveries");
      const value = document.createElement("span");
      value.textContent = count + " · " + (count ? (energy / count).toFixed(3) + " mJ" : "undefined");
      bars.append(label, bar, value);
    }
  }
  limit.addEventListener("change", update);
  update();
  document.getElementById("energy-budget").hidden = false;
})();
