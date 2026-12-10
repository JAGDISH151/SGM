// Each entry: [menu name, input labels, fixed numbers sent first]
// A label starting with * is a comma-separated list (its count is sent too)
const R = "*Resistors (ohm)", V = "Voltage (V)", I = "Current (A)", Rs = "Resistance (ohm)";
const pf = "Power factor (0 to 1)";
const OPS = {
  campus: [
    ["Display buildings", [], "1"],
    ["Change building load", ["Building number (1-5)", "New load (kW)"], "2"],
    ["Switch building ON/OFF", ["Building number (1-5)"], "3"],
    ["Calculate total load", [], "4"]
  ],
  dc: [
    ["Ohm’s law: find voltage", [I, Rs], "1 1"],
    ["Ohm’s law: find current", [V, Rs], "1 2"],
    ["Ohm’s law: find resistance", [V, I], "1 3"],
    ["Series circuit", [R, V], "2"],
    ["Parallel circuit", [R, V], "3"],
    ["KCL", ["*Entering currents (A)", "*Leaving currents (A)"], "4"],
    ["KVL", ["*Voltage drops (V)", "Supply voltage (V)"], "5"],
    ["Equivalent resistance: series", [R], "6 1"],
    ["Equivalent resistance: parallel", [R], "6 2"],
    ["Voltage source", [Rs, V], "7 1"],
    ["Current source", [Rs, I], "7 2"],
    ["RL step response", [V, Rs, "Inductance (H)"], "8"],
    ["RC charging response", [V, Rs, "Capacitance (F)"], "9"],
    ["Building load and energy", ["Load (W)", V, "Hours", "Rate (Rs/kWh)"], "10"],
    ["Analyse saved campus building", ["Supply voltage (V)", "Hours", "Building number (1-5)"], "11"]
  ],
  ac: [
    ["RMS value", ["Peak value"], "1"],
    ["Average value", ["Peak value"], "2"],
    ["Single phase power", [V, I, pf], "3"],
    ["Three phase power", ["Line voltage (V)", "Line current (A)", pf], "4"],
    ["Compare single and three phase", ["1-phase voltage", "1-phase current", "3-phase line voltage", "3-phase line current", pf], "5"]
  ],
  energy: [
    ["Energy consumption", ["Power (kW)", "Hours"], "1"],
    ["Overload detection", ["Actual load (kW)", "Rated capacity (kW)"], "2"],
    ["Highest connected load", [], "3"],
    ["Energy saving suggestions", [], "4"]
  ]
}[MODULE];

const op = document.getElementById("op");
const box = document.getElementById("fields");
const output = document.getElementById("output");
OPS.forEach(([name], i) => op.add(new Option(name, i)));

function showFields() {
  output.textContent = "";
  box.replaceChildren(...OPS[op.value][1].map(text => {
    const label = document.createElement("label");
    const input = document.createElement("input");
    const list = text.startsWith("*");
    label.textContent = list ? text.slice(1) + ", separated by commas" : text;
    input.type = list ? "text" : "number";
    if (list) input.dataset.list = "1"; else input.step = "any";
    input.required = !["KCL", "KVL"].includes(OPS[op.value][0]) || !list;
    label.append(input);
    return label;
  }));
}
op.addEventListener("change", showFields);
showFields();

document.getElementById("calc").addEventListener("submit", async e => {
  e.preventDefault();
  const values = [...box.querySelectorAll("input")].map(input => {
    if (!input.dataset.list) return input.value;
    const items = input.value.split(/[,\s]+/).filter(Boolean);
    return [items.length, ...items].join(" ");
  });
  try {
    const res = await fetch("/api/run", { method: "POST", body: [MODULE, OPS[op.value][2], ...values].join(" ") });
    let text = (await res.text()).trim();
    // After a campus change, show the message and the updated list
    if (res.ok && MODULE === "campus" && ["2", "3"].includes(OPS[op.value][2])) {
      const list = await fetch("/api/run", { method: "POST", body: "campus 1" });
      text = text.split("\n").pop() + "\n\n" + (await list.text()).trim();
    }
    output.textContent = text;
    if (res.ok && MODULE !== "campus") {
      try { sessionStorage.setItem("last_" + MODULE, JSON.stringify({ op: OPS[op.value][0], text })); } catch {}
    }
  } catch {
    output.textContent = "Could not reach the server. Is it running?";
  }
});
