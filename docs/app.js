document.addEventListener("DOMContentLoaded", () => {
  const STORAGE_KEY = "catchit_ms_progress_v1";
  const stepOrder = ["t00", "t01", "t02", "t03", "t04", "t05", "t06", "t07"];
  const pageMeta = {
    home: { kicker: "DIY MAKER-KIT • ESP8266 & VVS", titleHTML: "Abfahrtsmonitor -<br />Tutorial" },
    t00:  { kicker: "Modul 0 • Hardware & Montage",   title: "T00 – Hardware-Aufbau" },
    t01:  { kicker: "Modul 1 • Versionskontrolle",    title: "T01 – Git & Repo-Setup" },
    t02:  { kicker: "Modul 2 • Software-Architektur", title: "T02 – PlatformIO & Struktur" },
    t03:  { kicker: "Modul 3 • Sensorik & Aktorik",   title: "T03 – Hardware-Tests" },
    t04:  { kicker: "Modul 4 • Grafik & UI",          title: "T04 – Display & Design" },
    t05:  { kicker: "Modul 5 • Live-Daten & JSON",    title: "T05 – VVS EFA-API" },
    t06:  { kicker: "Modul 6 • DevOps & Funk-Updates",title: "T06 – GitLab CI & OTA" },
    t07:  { kicker: "Modul 7 • Endprodukt",           title: "T07 – Alles kombinieren" }
  };

  let completed = new Set(JSON.parse(localStorage.getItem(STORAGE_KEY) || "[]"));

  const container = document.getElementById("page-container");
  const heroTitle = document.getElementById("hero-title");
  const heroKicker = document.getElementById("hero-kicker");
  const progressLabel = document.getElementById("progress-label");
  const progressFill = document.getElementById("progress-fill");
  const dropdownBtn = document.getElementById("catchit-menu-btn");
  const dropdownMenu = document.getElementById("catchit-dropdown");

  dropdownBtn.addEventListener("click", (e) => {
    e.stopPropagation();
    dropdownMenu.classList.toggle("open");
  });
  document.addEventListener("click", () => dropdownMenu.classList.remove("open"));

  function enhanceCodeBlocks(scope) {
    scope.querySelectorAll("pre").forEach((pre) => {
      if (pre.parentElement.classList.contains("pre-wrap")) return;
      const wrap = document.createElement("div");
      wrap.className = "pre-wrap";
      pre.parentNode.insertBefore(wrap, pre);
      wrap.appendChild(pre);

      const btn = document.createElement("button");
      btn.type = "button";
      btn.className = "copy-btn";
      btn.textContent = "Kopieren";
      btn.addEventListener("click", async () => {
        await navigator.clipboard.writeText(pre.innerText);
        btn.textContent = "Kopiert!";
        setTimeout(() => (btn.textContent = "Kopieren"), 1500);
      });
      wrap.appendChild(btn);
    });
  }

  function renderStepFooter(stepId) {
    const idx = stepOrder.indexOf(stepId);
    if (idx === -1) return "";

    const prevId = idx > 0 ? stepOrder[idx - 1] : "home";
    const nextId = idx < stepOrder.length - 1 ? stepOrder[idx + 1] : "home";
    const nextLabel = idx < stepOrder.length - 1
      ? `Weiter zu ${stepOrder[idx + 1].toUpperCase()} →`
      : "Zurück zur Startseite ✓";

    return `
      <div class="step-nav-bar">
        <button type="button" class="btn-outline" data-go="${prevId}">← Zurück</button>
        <label class="done-label">
          <input type="checkbox" class="step-check" data-step="${stepId}" ${completed.has(stepId) ? "checked" : ""} />
          <span>Modul als erledigt markieren</span>
        </label>
        <button type="button" class="btn-magenta" data-go="${nextId}">${nextLabel}</button>
      </div>
    `;
  }

  function updateProgress() {
    const count = completed.size;
    progressLabel.textContent = `Lernfortschritt: ${count} von ${stepOrder.length} Modulen abgeschlossen`;
    progressFill.style.width = `${Math.round((count / stepOrder.length) * 100)}%`;

    document.querySelectorAll("#catchit-dropdown a").forEach((link) => {
      link.classList.toggle("done", completed.has(link.dataset.page));
    });
  }

  async function showPage(pageId) {
    if (!pageMeta[pageId]) pageId = "home";

    const meta = pageMeta[pageId];
    heroKicker.textContent = meta.kicker;
    if (meta.titleHTML) {
      heroTitle.innerHTML = meta.titleHTML;
    } else {
      heroTitle.textContent = meta.title;
    }

    document.querySelectorAll("[data-page]").forEach((el) => {
      el.classList.toggle("active", el.dataset.page === pageId);
    });
    dropdownBtn.classList.toggle("active", pageId !== "home");

    try {
      const response = await fetch(`pages/${pageId}.html`);
      if (!response.ok) throw new Error(`HTTP ${response.status}`);
      const html = await response.text();
      container.innerHTML = html + renderStepFooter(pageId);
      enhanceCodeBlocks(container);
    } catch (err) {
      container.innerHTML = `
        <div class="task-card">
          <h3>Seite konnte nicht geladen werden</h3>
          <p>Die Datei <code>docs/pages/${pageId}.html</code> wurde nicht gefunden.
          Falls du die Seite lokal testest, starte einen lokalen Webserver (z. B. <code>python3 -m http.server 8000 -d docs</code>).</p>
        </div>
      `;
    }

    window.location.hash = pageId;
    window.scrollTo({ top: 0, behavior: "smooth" });
  }

  document.addEventListener("click", (e) => {
    const target = e.target.closest("[data-page], [data-go]");
    if (!target) return;
    e.preventDefault();
    const dest = target.dataset.page || target.dataset.go;
    dropdownMenu.classList.remove("open");
    showPage(dest);
  });

  document.addEventListener("change", (e) => {
    if (!e.target.classList.contains("step-check")) return;
    const stepId = e.target.dataset.step;
    if (e.target.checked) {
      completed.add(stepId);
    } else {
      completed.delete(stepId);
    }
    localStorage.setItem(STORAGE_KEY, JSON.stringify(Array.from(completed)));
    updateProgress();
  });

  updateProgress();
  const initialHash = window.location.hash.replace("#", "") || "home";
  showPage(initialHash);
});