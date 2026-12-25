document.addEventListener("DOMContentLoaded", () => {
  const root = document.documentElement;
  const sidebar = document.querySelector(".sidebar-drawer");
  const toggle = document.getElementById("miot-sidebar-toggle");
  const handle = document.getElementById("miot-sidebar-resizer");
  if (!sidebar || !toggle || !handle) return;

  const read = (key) => {
    try { return localStorage.getItem(key); } catch { return null; }
  };
  const save = (key, value) => {
    try { localStorage.setItem(key, value); } catch { /* Storage is optional. */ }
  };
  const desktop = window.matchMedia("(min-width: 63.001em)");
  const updateToggle = () => {
    const expanded = !root.classList.contains("miot-sidebar-hidden");
    toggle.setAttribute("aria-expanded", String(expanded));
    toggle.setAttribute("aria-label", expanded ? "Hide navigation" : "Show navigation");
  };
  sidebar.id = "miot-navigation";
  toggle.setAttribute("aria-controls", sidebar.id);
  root.classList.toggle("miot-sidebar-hidden", read("miot-sidebar") === "hidden");
  updateToggle();
  toggle.addEventListener("click", () => {
    const hidden = root.classList.toggle("miot-sidebar-hidden");
    save("miot-sidebar", hidden ? "hidden" : "visible");
    updateToggle();
  });

  const setWidth = (width) => {
    const maximum = Math.max(200, Math.min(460, Math.floor(window.innerWidth * 0.45)));
    const value = Math.round(Math.max(200, Math.min(maximum, width)));
    root.style.setProperty("--miot-sidebar-width", `${value}px`);
    handle.setAttribute("aria-valuemax", String(maximum));
    handle.setAttribute("aria-valuenow", String(value));
    save("miot-sidebar-width", String(value));
  };
  const savedWidth = Number(read("miot-sidebar-width"));
  if (Number.isFinite(savedWidth) && savedWidth >= 200 && savedWidth <= 460) setWidth(savedWidth);
  handle.addEventListener("pointerdown", (event) => {
    if (event.button !== 0) return;
    handle.setPointerCapture(event.pointerId);
    setWidth(event.clientX);
  });
  handle.addEventListener("pointermove", (event) => {
    if (handle.hasPointerCapture(event.pointerId)) setWidth(event.clientX);
  });
  handle.addEventListener("dblclick", () => setWidth(300));
  handle.addEventListener("keydown", (event) => {
    if (event.key !== "ArrowLeft" && event.key !== "ArrowRight") return;
    event.preventDefault();
    setWidth(sidebar.getBoundingClientRect().width + (event.key === "ArrowLeft" ? -10 : 10));
  });
  window.addEventListener("resize", () => {
    if (desktop.matches && root.style.getPropertyValue("--miot-sidebar-width"))
      setWidth(sidebar.getBoundingClientRect().width || Number(handle.getAttribute("aria-valuenow")));
  });
});
