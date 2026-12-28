// SPDX-License-Identifier: LGPL-3.0-or-later
(() => {
  const data = JSON.parse(document.getElementById("qualification-data").textContent);
  const root = document.getElementById("qualification");
  const get = id => root.querySelector("#q-" + id);
  const view = get("view"), edition = get("edition"), status = get("status"), query = get("query");
  const files = "https://github.com/mgonzalezlopezudc/MIoT/blob/main/";
  const pages = "tests/reports/black-box/";
  function add(parent, tag, text, cls) {
    const node = document.createElement(tag);
    if (text) node.textContent = text;
    if (cls) node.className = cls;
    parent.append(node);
    return node;
  }
  function link(parent, text, path) {
    add(parent, "a", text).href = files + path;
  }
  const snapshot = get("snapshot");
  link(snapshot, "Qualification " + data.qualification, pages + data.qualification + "/README.md");
  snapshot.append(" · Tested revision ");
  add(snapshot, "a", data.revision.slice(0, 7)).href = files.replace("blob/main/", "tree/" + data.revision);
  if (data.latestRegister && Number(data.latestRegister) > Number(data.qualification)) {
    snapshot.append(" · Updated since this audit in ");
    link(snapshot, "review " + data.latestRegister, pages + data.latestRegister + "/README.md");
  }
  const claims = Object.values(data.claims);
  const examples = data.catalog.filter(row => row.examples);
  const hasClearExample = r => ids(r.examples).some(id => !data.claims[id].finding);
  const native = Object.values(data.results);
  const issues = claims.filter(row => row.finding);
  const stats = root.querySelector(".q-stats");
  for (const [title, value] of [
    ["With unflagged evidence", examples.filter(hasClearExample).length + " / " + data.catalog.length],
    ["Debug passes", native.filter(pair => pair[0] === "PASS").length + " / " + native.length],
    ["Release passes", native.filter(pair => pair[1] === "PASS").length + " / " + native.length],
    ["Flagged claims", issues.length.toString()]
  ]) {
    const item = add(stats, "div");
    add(item, "strong", value);
    add(item, "span", title);
  }

  const labels = {
    mqtt311: "MQTT 3.1.1", mqtt5: "MQTT 5.0", "mqtt-sn-v1.2": "MQTT-SN 1.2",
    ble54: "Bluetooth Core 5.4", ieee802154: "IEEE 802.15.4-2024", lorawan104: "LoRaWAN 1.0.4",
    sixtisch: "6TiSCH", tsch: "TSCH · IEEE 802.15.4-2024", rpl: "RPL", lwm2m122: "LwM2M 1.2.2"
  };
  const names = key => labels[key] || key.replace(/^rfc/, "RFC ");
  function ids(text) { return text.trim() ? text.trim().split(/\s+/) : []; }
  function source(body, row) {
    const pair = data.results[row.file];
    const p = add(body, "p");
    add(p, "a", row.file).href = files.replace("main/", data.revision + "/") + row.file;
    if (pair) add(p, "small", "Debug " + pair[0] + " · Release " + pair[1]);
  }
  function observation(body, row) {
    add(body, "strong", row.id + " · " + row.verdict);
    if (view.value !== "Test claims" && view.value !== "Review flags") add(body, "p", row.claim);
    add(body, "p", row.reference);
    add(body, "p", row.evidence);
    if (row.finding) add(body, "p", "Priority " + row.priority + " — " + row.finding, "q-flag");
    source(body, row);
  }
  function entry(group, state, title, caption, flagged, row, detail) {
    return {group, state, title, caption, flagged, detail, priority: row.priority,
      terms: [group, state, title, caption, ...Object.values(row)].join(" ").toLowerCase()};
  }
  const topics = data.catalog.map(row => {
    const direct = ids(row.examples).map(id => data.claims[id]);
    const item = entry(names(row.catalog), row.scope, row.topic, row.catalog_locator,
      direct.some(r => r.finding), row, body => {
        add(body, "strong", row.requirement);
        add(body, "p", row.basis);
        direct.forEach(r => observation(body, r));
        if (row.related) add(body, "p", "Related leads only — " + row.related);
      });
    item.clear = hasClearExample(row);
    item.terms += " " + direct.map(r => r.file.toLowerCase()).join(" ");
    return item;
  });
  const evidence = claims.map(row => entry(row.file.slice(0, row.file.lastIndexOf("/")),
    row.verdict, row.claim, row.finding ? row.id + " · P" + row.priority : row.id, !!row.finding, row, body => observation(body, row)));
  const byClause = data.locations.map(row => entry(row.profile + " · " + row.edition, row.scope,
    "Section " + row.clause + " · " + row.count + " modal " + (row.count === 1 ? "occurrence" : "occurrences"),
    row.owner, false, row, body => {
      add(body, "p", row.boundary);
      add(body, "p", row.clause_leads ? "Clause leads to check — " + row.clause_leads : "No exact locator match.");
    }));
  const mqtt = data.mqtt.map(row => entry(row.owner, row.applicability, row.statement + " · " + row.force,
    "MQTT 5.0 · " + row.clause, false, row, body => {
      if (row.exception) add(body, "p", row.exception);
      add(body, "p", row.work);
      add(body, "p", row.evidence || "No example assigned.");
    }));
  const challenged = topics.filter(row => row.flagged);
  const peers = data.peers.map(row => entry(row.protocol, row.method || "offline", row.observation, row.reference,
    false, row, body => {
      add(body, "p", row.limit);
      source(body, row);
      if (row.harness) source(body, {file: row.harness});
    }));
  const questions = (data.questions || []).map(row => entry(row.edition, "design prompt", row.trigger,
    row.focus + " · " + row.role, false, row, body => {
      add(body, "strong", "Counterexample to investigate");
      add(body, "p", row.counterexample);
      add(body, "p", row.qualification);
      link(body, "How to check the original text", "doc/project/evidence/conformance/README.md");
    }));
  const views = {
    "Requirements": [topics, "Protocol or edition", "Examples link to reviewed claims. A flag means at least one linked claim needs follow-up."],
    "Only flagged examples": [challenged.filter(r => !r.clear), "Protocol or edition", "Every direct claim on these entries has a review flag. Check the finding before using the result."],
    "Flagged requirements": [challenged, "Protocol or edition", "One or more direct claims need follow-up. Expand a row to distinguish challenged evidence from independent examples."],
    "Profile gaps": [topics.filter(r => r.state !== "example"), "Protocol or edition", "These decisions have no direct example. Open each row for the implementation limitation, exclusion or remaining question."],
    "Test claims": [evidence, "Test area", "Choose regression for local behavior. Use the review flags view for independent challenges."],
    "Review flags": [evidence.filter(r => r.flagged).sort((a, b) => a.priority - b.priority), "Test area", "Search P1 for findings that leave a requirement without unchallenged evidence. P2 has other direct evidence, P3 affects supporting claims and P4 affects regressions."],
    "Packet comparisons": [peers, "Protocol", "Offline comparisons use recorded packets. Loopback exchanges use a running peer. Build results refer to the native fixture."],
    "Test design": [questions, "Edition", "Select an edition for a proposed trigger and counterexample. These prompts include excluded operations and do not count as evidence."],
    "Clause index": [byClause, "Protocol and edition", "Screening only. Rows group modal occurrences by clause and proposed scope. Check conditions in the original text."],
    "MQTT 5 statements": [mqtt, "Owner", "Static scope decisions for printed OASIS identifiers. Implemented describes a code path. Open a row for the next check."]
  };
  function options(select, choices, first) {
    select.replaceChildren();
    if (first) select.add(new Option(first, ""));
    for (const text of choices) select.add(new Option(text, text));
  }
  let limit;
  function show(more = false) {
    const [rows] = views[view.value];
    const words = query.value.toLowerCase().trim().split(/\s+/);
    const matches = rows.filter(r => (!edition.value || r.group === edition.value) &&
      (!status.value || status.value === r.state) && words.every(w => r.terms.includes(w)));
    const list = get("list");
    if (!more) {
      list.replaceChildren();
      limit = 0;
    }
    const start = limit;
    limit = Math.min(matches.length, start + 30);
    for (const r of matches.slice(start, limit)) {
      const item = add(list, "details");
      const summary = add(item, "summary");
      const info = add(summary, "small", r.group + " · " + r.caption);
      add(info, "span", r.state, "q-label");
      if (r.flagged) add(info, "span", "Review flag", "q-flag");
      add(summary, "span", r.title);
      item.addEventListener("toggle", () => r.detail(add(item, "div")), {once: true});
    }
    let count = matches.length + (matches.length === 1 ? " match · " : " matches · ") + limit + " shown";
    if (rows === topics) {
      count += " · " + matches.filter(r => r.state === "example").length + " with examples";
      count += " · " + matches.filter(r => r.flagged).length + " flagged";
    }
    get("count").textContent = count;
    get("next").hidden = limit >= matches.length;
  }
  function reset() {
    const [rows, caption, guide] = views[view.value];
    const unique = field => Array.from(new Set(rows.map(r => r[field]))).sort();
    edition.parentNode.firstChild.nodeValue = caption;
    options(edition, unique("group"), "All");
    options(status, unique("state"), "All");
    get("guide").textContent = guide;
    query.value = "";
    show();
  }
  options(view, Object.keys(views));
  view.onchange = get("reset").onclick = reset;
  query.oninput = status.onchange = edition.onchange = () => show();
  get("next").onclick = () => show(true);
  reset();
  const coverage = add(get("catalogs"), "table");
  const heading = add(coverage, "tr");
  for (const label of ["Protocol", "Total", "Example", "Clear", "Gap"]) add(heading, "th", label);
  const groups = Array.from(new Set(topics.map(item => item.group))).sort();
  for (const group of [...groups, "All"]) {
    const rows = group === "All" ? topics : topics.filter(r => r.group === group);
    const direct = rows.filter(r => r.state === "example").length;
    const tr = add(coverage, "tr");
    const button = add(add(tr, "td"), "button", group);
    button.onclick = () => {
      view.value = "Requirements";
      reset();
      edition.value = group === "All" ? "" : group;
      show();
      get("catalogs").open = false;
      edition.focus();
    };
    for (const n of [rows.length, direct, rows.filter(r => r.clear).length, rows.length - direct])
      add(tr, "td", String(n));
  }
  const table = add(get("history"), "table");
  const header = add(table, "tr");
  for (const label of ["Review", "Entries", "With examples", "Without"]) add(header, "th", label);
  for (const [number, total, direct] of data.history.slice().reverse()) {
    const tr = add(table, "tr");
    link(add(tr, "td"), number, pages + number + "/requirements.csv");
    for (const n of [total, direct, total - direct]) add(tr, "td", String(n));
  }
})();
