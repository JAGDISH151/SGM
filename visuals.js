// Pictures for each page. They read the same C output the pages already use.
(() => {
  const box = document.getElementById("visual");
  if (!box) return;
  const $ = id => document.getElementById(id);
  const call = body => fetch("/api/run", { method: "POST", body }).then(r => r.text());
  const svg = (w, h, inner) => `<svg viewBox="0 0 ${w} ${h}" role="img">${inner}</svg>`;
  const text = (x, y, t, anchor = "middle") => `<text x="${x}" y="${y}" text-anchor="${anchor}" class="label">${t}</text>`;
  const watch = (el, fn) => el && new MutationObserver(fn).observe(el, { childList: true, characterData: true, subtree: true });
  const optionName = () => { const s = $("op"); return s.options[s.selectedIndex]?.text || ""; };

  // ---------- Campus: output of displayBuildings() in simplified.c ----------
  async function readBuildings() {
    const out = await call("campus 1");
    return [...out.matchAll(/^(\d+)\. (.+?) \| ([\d.]+) kW \| (ON|OFF)/gm)]
      .map(m => ({ n: +m[1], name: m[2], kw: +m[3], on: m[4] === "ON" }));
  }

  const icon = on => `<svg viewBox="0 0 80 80" class="bicon"><rect x="14" y="8" width="52" height="66" rx="6" class="wall"/>` +
    [0, 1].flatMap(r => [0, 1].map(c => `<rect x="${24 + c * 22}" y="${20 + r * 18}" width="14" height="10" rx="2" class="${on ? "lit" : "dark"}"/>`)).join("") +
    `<rect x="34" y="56" width="12" height="18" class="door"/></svg>`;

  async function drawCampus() {
    const [list, totalText] = await Promise.all([readBuildings(), call("campus 4")]);
    const total = totalText.match(/([\d.]+) kW/)?.[1] ?? "0";
    const max = Math.max(...list.map(b => b.kw), 1);
    box.innerHTML = `<p class="visual-total">Total active load: <strong>${total} kW</strong></p><div class="grid">` +
      list.map(b => `<section class="card building ${b.on ? "on" : "off"}">${icon(b.on)}
        <h2>${b.name}</h2><p>${b.kw.toFixed(2)} kW</p>
        <div class="bar"><span style="width:${b.on ? b.kw / max * 100 : 0}%"></span></div>
        <p class="badge">${b.on ? "ON" : "OFF"}</p><br>
        <button type="button" data-n="${b.n}">Switch ${b.on ? "OFF" : "ON"}</button></section>`).join("") + "</div>";
    box.querySelectorAll("button").forEach(btn => btn.onclick = async () => {
      await call("campus 3 " + btn.dataset.n);
      drawCampus();
    });
  }

  // ---------- Energy and Summary: actual load against rated capacity ----------
  async function drawLoads() {
    // displayLoadTable() in energy_management.c prints: name | actual kW | rated kW
    const out = await call("energy 5");
    const rows = [...out.matchAll(/^(.+) \| ([\d.]+) \| ([\d.]+)$/gm)].map(m => ({ name: m[1], actual: +m[2], rated: +m[3] }));
    const scale = Math.max(...rows.flatMap(r => [r.actual, r.rated]), 1);
    const over = rows.filter(r => r.actual > r.rated).length;
    box.innerHTML = rows.map(r => `<div class="row"><span>${r.name}</span>
      <div class="track"><i class="fill ${r.actual > r.rated ? "bad" : "good"}" style="width:${r.actual / scale * 100}%"></i>
      <b class="mark" style="left:${r.rated / scale * 100}%"></b></div>
      <span>${r.actual} / ${r.rated} kW</span></div>`).join("") +
      `<p class="legend">Bar = actual load. Black line = rated capacity. Red = overload (${over} of ${rows.length}).</p>`;
  }

  // ---------- DC: diagrams and RL / RC curves ----------
  const res = (x, y, label) => `<rect x="${x}" y="${y}" width="46" height="18" rx="3" class="part"/>${text(x + 23, y + 13, label)}`;
  const dcSeries = svg(320, 100, `<path d="M10 45H40M86 45H120M166 45H200M246 45H310" class="wire"/>${res(40, 36, "R1")}${res(120, 36, "R2")}${res(200, 36, "R3")}${text(160, 85, "Req = R1 + R2 + R3")}`);
  const dcParallel = svg(320, 135, `<path d="M10 60H40M280 60H310M40 25V95M280 25V95" class="wire"/>` +
    [25, 60, 95].map((y, i) => `<path d="M40 ${y}H117M163 ${y}H280" class="wire"/>${res(117, y - 9, "R" + (i + 1))}`).join("") +
    text(160, 125, "1/Req = 1/R1 + 1/R2 + 1/R3"));
  const dcOhm = svg(320, 110, `<polygon points="70,8 130,98 10,98" class="part"/><path d="M40 62H100M70 62V98" class="part"/>` +
    text(70, 52, "V") + text(40, 88, "I") + text(100, 88, "R") +
    text(170, 35, "V = I × R", "start") + text(170, 60, "I = V / R", "start") + text(170, 85, "R = V / I", "start"));

  const curve = (rows, label) => {
    const xm = Math.max(...rows.map(r => r[0])) || 1, ym = Math.max(...rows.map(r => r[1])) || 1;
    const pts = rows.map(r => `${35 + r[0] / xm * 265},${110 - r[1] / ym * 95}`).join(" ");
    return svg(320, 140, `<path d="M35 10V110H300" class="axis"/><polyline points="${pts}" class="curve"/>${text(167, 128, "Time (s)")}${text(167, 8, label)}`);
  };

  function drawDC() {
    const name = optionName();
    const rows = ($("output").textContent.match(/^[\d.eE+-]+\t+[\d.eE+-]+.*$/gm) || []).map(l => l.split(/\t+/).map(Number));
    box.innerHTML = /RL|RC/.test(name) && rows.length > 2
      ? curve(rows, /RC/.test(name) ? "Capacitor voltage (V)" : "Current (A)")
      : /series/i.test(name) ? dcSeries
      : /parallel/i.test(name) ? dcParallel
      : /Ohm/.test(name) ? dcOhm : "";
  }

  // ---------- AC: waveforms ----------
  const sine = (shift, cls) => {
    const pts = [];
    for (let x = 0; x <= 300; x += 5) pts.push(`${10 + x},${60 - 45 * Math.sin(2 * Math.PI * x / 150 + shift)}`);
    return `<polyline points="${pts.join(" ")}" class="${cls}"/>`;
  };

  function drawAC() {
    box.innerHTML = /three|compare/i.test(optionName())
      ? svg(320, 125, `<path d="M10 60H310" class="guide"/>${sine(0, "w0")}${sine(-2 * Math.PI / 3, "w1")}${sine(2 * Math.PI / 3, "w2")}${text(160, 120, "Three phases, 120° apart")}`)
      : svg(320, 140, `<path d="M10 60H310" class="guide"/>${sine(0, "w0")}<path d="M10 28.2H310" class="g-rms"/><path d="M10 31.4H310" class="g-avg"/>${text(160, 112, "RMS = 0.707 × peak (dashed pink)")}${text(160, 128, "Average = 0.637 × peak (dotted blue)")}`);
  }

  // ---------- Transformer: coils and gauges ----------
  const coil = x => [0, 1, 2, 3].map(i => `<circle cx="${x}" cy="${24 + i * 20}" r="10" class="coil"/>`).join("");
  const gauge = (label, v, shown, bad) => `<div class="row"><span>${label}</span><div class="track"><i class="fill ${bad ? "bad" : "good"}" style="width:${Math.max(0, Math.min(v, 100))}%"></i></div><span>${shown}</span></div>`;

  function drawTransformer() {
    const get = id => $(id).textContent, num = id => parseFloat(get(id));
    const ready = !isNaN(num("efficiency"));
    box.innerHTML = svg(320, 115, `<rect x="146" y="8" width="28" height="84" class="core"/>${coil(110)}${coil(210)}${text(55, 55, "Primary")}${text(265, 55, "Secondary")}${ready ? text(160, 110, "Ratio = " + get("ratio")) : ""}`) +
      (ready ? gauge("Efficiency", num("efficiency"), get("efficiency"), false) + gauge("Loading", num("loading"), get("loading"), num("loading") > 100) : "");
  }

  // ---------- Start ----------
  const kind = box.dataset.module;
  const draw = { campus: drawCampus, energy: drawLoads, summary: drawLoads, dc: drawDC, ac: drawAC, transformer: drawTransformer }[kind];
  if (!draw) return;
  const run = () => Promise.resolve().then(draw).catch(() => { box.textContent = "Could not load data. Is the server running?"; });
  run();
  if (kind === "dc" || kind === "ac") $("op").addEventListener("change", run);
  if (kind === "dc" || kind === "campus") watch($("output"), run);
  if (kind === "transformer") watch(document.querySelector(".grid"), run);
  if (kind === "summary") watch($("conclusionText"), run);
})();
