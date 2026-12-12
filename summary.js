const run = async body => (await fetch("/api/run", { method: "POST", body })).text();
const $ = id => document.getElementById(id);

function card(title, value) {
  const c = document.createElement("section");
  const p = document.createElement("p"), h = document.createElement("h2");
  c.className = "card";
  p.textContent = title; h.textContent = value;
  c.append(p, h);
  return c;
}

async function campusAnalysis() {
  const [total, highest, advice] = await Promise.all([run("campus 4"), run("energy 3"), run("energy 4")]);
  const kw = total.match(/([\d.]+) kW/)?.[1];
  const top = highest.match(/Building: (.+)\nHighest Connected Load: ([\d.]+) kW/);
  const over = [...advice.matchAll(/OVERLOAD DETECTED!\nBuilding: (.+)\nSuggestion: (.+)\nActual Load: ([\d.]+) kW\nRated Capacity: ([\d.]+) kW\nExcess Load: ([\d.]+) kW/g)];
  if (!kw || !top) throw new Error("no data");

  $("stats").replaceChildren(
    card("Total active load", kw + " kW"),
    card("Highest load", top[1] + " (" + top[2] + " kW)"),
    card("Buildings overloaded", over.length + " of 5"));

  const names = over.map(m => m[1]).join(", ");
  $("conclusionText").textContent = over.length === 0
    ? `All 5 buildings are within their rated capacity. The total active load is ${kw} kW, and ${top[1]} uses the most (${top[2]} kW).`
    : `${over.length} of 5 buildings exceed their rated capacity: ${names}. The total active load is ${kw} kW, and ${top[1]} uses the most (${top[2]} kW). Action is needed to bring the overloaded buildings back within limits.`;

  $("tips").replaceChildren(...over.map(m => {
    const li = document.createElement("li");
    li.textContent = `${m[1]} is ${m[5]} kW over its ${m[4]} kW rating. ${m[2]}`;
    return li;
  }));
}

function recentResults() {
  const names = { dc: "DC circuit", ac: "AC circuit", transformer: "Transformer", energy: "Energy management" };
  const cards = Object.entries(names).map(([key, title]) => {
    let saved = null;
    try { saved = JSON.parse(sessionStorage.getItem("last_" + key)); } catch {}
    const c = card(title, saved ? saved.op : "Not used yet");
    if (saved) {
      const pre = document.createElement("p");
      pre.className = "saved";
      pre.textContent = saved.text;
      c.append(pre);
    }
    return c;
  });
  $("recent").replaceChildren(...cards);
}

async function refresh() {
  $("conclusionText").textContent = "Loading…";
  try { await campusAnalysis(); }
  catch {
    $("conclusionText").textContent = "Could not load campus data. Is the server running?";
    $("stats").replaceChildren(); $("tips").replaceChildren();
  }
  recentResults();
}
$("refresh").addEventListener("click", refresh);
refresh();
