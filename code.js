// "View C code" button: shows the C file used by this page
(() => {
  const file = document.currentScript.dataset.source;
  const bar = document.createElement("div");
  const view = document.createElement("button");
  const copy = document.createElement("button");
  const box = document.createElement("pre");
  bar.className = "code-tools";
  view.type = copy.type = "button";
  view.textContent = "View C code";
  copy.textContent = "Copy code";
  copy.hidden = box.hidden = true;
  box.className = "code";
  bar.append(view, copy);
  document.querySelector("main").append(bar, box);

  view.addEventListener("click", async () => {
    if (!box.hidden) { box.hidden = copy.hidden = true; view.textContent = "View C code"; return; }
    if (!box.textContent) {
      try { box.textContent = await (await fetch(file)).text(); }
      catch { box.textContent = "Could not load the C file."; }
    }
    box.hidden = copy.hidden = false;
    view.textContent = "Hide C code";
  });
  copy.addEventListener("click", async () => {
    try { await navigator.clipboard.writeText(box.textContent); copy.textContent = "Copied!"; }
    catch { copy.textContent = "Copy failed"; }
    setTimeout(() => copy.textContent = "Copy code", 1500);
  });
})();
