document.addEventListener("DOMContentLoaded", () => {
  const STORAGE_KEY = "catchit_ms_progress_v1";
  const stepOrder = ["t01", "t02", "t03", "t04", "t05", "t06", "t07", "t08"];
  const pageMeta = {
    home:       { kicker: "WILLKOMMEN",                   title: "Marco Schweizer",              isCatchIt: false },
    "catch-it": { kicker: "DIY MAKER-KIT • ESP8266 & VVS", titleHTML: "Abfahrtsmonitor -<br />Tutorial", isCatchIt: true },
    t01:        { kicker: "Modul 1 • Hardware & Montage",    title: "T01 - Hardware-Aufbau",        isCatchIt: true },
    t02:        { kicker: "Modul 2 • Versionskontrolle",     title: "T02 - Git & Repo-Setup",       isCatchIt: true },
    t03:        { kicker: "Modul 3 • Software-Architektur",  title: "T03 - PlatformIO & Struktur",  isCatchIt: true },
    t04:        { kicker: "Modul 4 • Sensorik & Aktorik",    title: "T04 - Hardware-Tests",         isCatchIt: true },
    t05:        { kicker: "Modul 5 • Grafik & UI",           title: "T05 - Display & Design",       isCatchIt: true },
    t06:        { kicker: "Modul 6 • Live-Daten & JSON",     title: "T06 - VVS EFA-API",            isCatchIt: true },
    t07:        { kicker: "Modul 7 • DevOps & Funk-Updates", title: "T07 - GitHub Actions & OTA",   isCatchIt: true },
    t08:        { kicker: "Modul 8 • Endprodukt",            title: "T08 - Alles kombinieren",      isCatchIt: true }
  };

  // Bau-Stationen der Catch-It-Übersicht. Bilder erscheinen automatisch,
  // sobald die Datei unter docs/assets/ liegt (siehe docs/assets/README.md).
  const buildStages = [
    {
      id: 0, emoji: "🧩", label: "Einzelteile", module: "t01",
      img: "assets/M-01-einzelteile.jpg",
      title: "Bausatz in Einzelteilen",
      desc: "Gehäuse, ESP, Display, Taster, Piepser und LDR liegen frisch aus der Packung. Aus den Einzelteilen wird dein Desktop-Abfahrtsmonitor - los geht’s mit Löten und Montage.",
      cta: "Zur Etappe T01 - Hardware-Aufbau →",
    },
    {
      id: 1, emoji: "📦", label: "Montiert", module: "t02",
      img: "assets/M-02-montiert.jpg",
      title: "Zusammengebaut",
      desc: "Das Kit ist verdrahtet und verschraubt, die Test-Firmware läuft. Jetzt setzen wir das Repository auf.",
      cta: "Zur Etappe T02 - Git & Repo-Setup →",
    },
    {
      id: 2, emoji: "💻", label: "Repo & Code", module: "t03",
      img: "assets/M-03-repo.jpg",
      title: "Eigenes Lebenszeichen",
      desc: "Das Repository steht. Nun füllen wir es mit Leben und lassen das erste Hello World über den Seriell-Monitor laufen.",
      cta: "Zur Etappe T03 - PlatformIO & Struktur →",
    },
    {
      id: 3, emoji: "🔔", label: "Buzzer", module: "t04",
      img: "assets/M-04-buzzer.jpg",
      title: "Der Buzzer ist aktiv",
      desc: "GPIO- und Audio-Modul sind da: Ein Tastendruck löst einen kurzen Bestätigungston aus, der LDR-Wert ändert sich mit dem Licht. Erstes echtes Feedback aus der Hardware!",
      cta: "Zur Etappe T04 - Hardware-Tests →",
    },
    {
      id: 4, emoji: "🖥️", label: "Display", module: "t05",
      img: "assets/M-05-display.jpg",
      title: "Das Display leuchtet",
      desc: "Du bringst das Display zum Laufen: Farbtest, Bus- und Bahn-Symbole und zum Abschluss die erste statische Abfahrtsanzeige.",
      cta: "Zur Etappe T05 - Display & Design →",
    },
    {
      id: 5, emoji: "🚏", label: "Live (ETA)", module: "t06",
      img: "assets/M-06-eta.jpg",
      title: "Live-Abfahrten (ETA)",
      desc: "Über WLAN holt das Kit echte Abfahrten von der ÖPNV-API deiner Haltestelle - gefiltert nach Linie und Fahrtrichtung.",
      cta: "Zur Etappe T06 - VVS EFA-API →",
    },
    {
      id: 6, emoji: "📡", label: "OTA", module: "t07",
      img: "assets/M-07-ota.jpg",
      title: "Updates per Funk (OTA)",
      desc: "Der GitHub-Actions-Workflow baut die Firmware und veröffentlicht sie als Release - das Board prüft täglich auf neue Versionen und aktualisiert sich ohne USB-Kabel.",
      cta: "Zur Etappe T07 - GitHub Actions & OTA →",
    },
    {
      id: 7, emoji: "🌟", label: "Komplett", module: "t08",
      img: "assets/M-08-komplett.jpg",
      title: "Das komplette Kit",
      desc: "Du packst alles zusammen: Automatische Updates und Abfahrtschecks, Tastenfunktion und hast die Möglichkeit, weitere Ideen einfließen zu lassen!",
      cta: "Zur Etappe T08 - Alles kombinieren →",
    },
  ];
  let currentStage = 0;

  let completed = new Set(JSON.parse(localStorage.getItem(STORAGE_KEY) || "[]"));

  const container = document.getElementById("page-container");
  const heroTitle = document.getElementById("hero-title");
  const heroKicker = document.getElementById("hero-kicker");
  const progressStrip = document.getElementById("progress-strip");
  const progressLabel = document.getElementById("progress-label");
  const progressFill = document.getElementById("progress-fill");
  const dropdownWrapper = document.getElementById("catchit-dropdown-wrapper");
  const dropdownBtn = document.getElementById("catchit-menu-btn");
  const dropdownMenu = document.getElementById("catchit-dropdown");
  let dropdownCloseTimer = null;
  const catchitNavLink = document.querySelector('.nav-link[data-page="catch-it"]');

  // Dropdown per Klick auf Pfeil oder Hover öffnen
  dropdownBtn.addEventListener("click", (e) => {
    e.stopPropagation();
    dropdownMenu.classList.toggle("open");
  });
  dropdownWrapper.addEventListener("mouseenter", () => {
    clearTimeout(dropdownCloseTimer);
    dropdownMenu.classList.add("open");
  });
  dropdownWrapper.addEventListener("mouseleave", () => {
    // Kurze Verzoegerung: Cursor darf den Bereich kurz verlassen
    // (z. B. ueber die Luecke), ohne dass das Menue sofort zuklappt.
    dropdownCloseTimer = setTimeout(() => dropdownMenu.classList.remove("open"), 300);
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

    const prevId = idx > 0 ? stepOrder[idx - 1] : "catch-it";
    const nextId = idx < stepOrder.length - 1 ? stepOrder[idx + 1] : "catch-it";
    const nextLabel = idx < stepOrder.length - 1
      ? `Weiter zu ${stepOrder[idx + 1].toUpperCase()} →`
      : "Zurück zur Catch-It Übersicht ✓";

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

    // Etappen-Karten auf der Catch-It-Übersicht
    document.querySelectorAll(".module-card").forEach((card) => {
      const done = completed.has(card.dataset.module);
      card.classList.toggle("done", done);
      const status = card.querySelector(".module-status");
      if (status) status.textContent = done ? "erledigt ✓" : "offen";
    });

    // Stationen-Chips: Häkchen, wenn die verknüpfte Etappe erledigt ist
    document.querySelectorAll("#stage-track .stage-chip").forEach((chip) => {
      const stage = buildStages[Number(chip.dataset.stage)];
      if (stage) chip.classList.toggle("done", completed.has(stage.module));
    });
  }

  function renderStage(nextIndex) {
    const n = buildStages.length;
    currentStage = ((nextIndex % n) + n) % n;
    const s = buildStages[currentStage];

    const img = document.getElementById("stage-img");
    const placeholder = document.getElementById("stage-placeholder");
    const hint = document.getElementById("stage-placeholder-hint");
    const icon = document.getElementById("stage-icon");
    const caption = document.getElementById("stage-caption");
    const title = document.getElementById("stage-title");
    const desc = document.getElementById("stage-desc");
    const cta = document.getElementById("stage-cta");

    if (img && placeholder) {
      img.onerror = () => {
        img.style.display = "none";
        placeholder.style.display = "flex";
      };
      img.style.display = "block";
      placeholder.style.display = "none";
      img.alt = `Station: ${s.title}`;
      img.src = s.img;
    }
    if (hint) hint.textContent = `docs/${s.img}`;
    if (icon) icon.textContent = s.emoji;
    if (caption) caption.textContent = `Station ${currentStage + 1} von ${n} · ${s.emoji} ${s.label}`;
    if (title) title.textContent = s.title;
    if (desc) desc.textContent = s.desc;
    if (cta) {
      cta.textContent = s.cta;
      cta.dataset.page = s.module;
      cta.setAttribute("href", `#${s.module}`);
    }

    document.querySelectorAll("#stage-track .stage-chip").forEach((chip) => {
      const isActive = Number(chip.dataset.stage) === currentStage;
      chip.classList.toggle("active", isActive);
      chip.setAttribute("aria-selected", String(isActive));
    });
  }

  function progressStageIndex() {
    // Zeigt den letzten abgeschlossenen Stand: läuft die Stationen von vorn
    // durch und stoppt vor der ersten (noch) nicht abgeschlossenen Etappe.
    let idx = 0;
    while (idx < buildStages.length - 1 && completed.has(buildStages[idx].module)) idx++;
    return idx;
  }

  function initBuildDashboard() {
    currentStage = progressStageIndex();
    renderStage(currentStage);
    updateProgress();
    const showcase = document.getElementById("stage-showcase");
    if (showcase) {
      showcase.addEventListener("keydown", (e) => {
        if (e.key === "ArrowLeft") { renderStage(currentStage - 1); e.preventDefault(); }
        if (e.key === "ArrowRight") { renderStage(currentStage + 1); e.preventDefault(); }
      });
    }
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

    // Fortschrittsleiste nur auf Catch-It-Seiten anzeigen
    progressStrip.style.display = meta.isCatchIt ? "flex" : "none";

    document.querySelectorAll("[data-page]").forEach((el) => {
      el.classList.toggle("active", el.dataset.page === pageId);
    });
    if (catchitNavLink) {
      catchitNavLink.classList.toggle("active", meta.isCatchIt);
    }

    try {
      const response = await fetch(`pages/${pageId}.html`);
      if (!response.ok) throw new Error(`HTTP ${response.status}`);
      const html = await response.text();
      container.innerHTML = html + renderStepFooter(pageId);
      enhanceCodeBlocks(container);
      if (pageId === "catch-it") initBuildDashboard();
    } catch (err) {
      container.innerHTML = `
        <div class="task-card">
          <h3>Seite konnte nicht geladen werden</h3>
          <p>Die Datei <code>docs/pages/${pageId}.html</code> wurde nicht gefunden.</p>
        </div>
      `;
    }

    window.location.hash = pageId;
    window.scrollTo({ top: 0, behavior: "smooth" });
  }

  document.addEventListener("click", (e) => {
    // Stationen-Navigation auf der Catch-It-Übersicht
    const stageChip = e.target.closest("[data-stage]");
    const stageDir = e.target.closest("[data-stage-dir]");
    if (stageChip || stageDir) {
      e.preventDefault();
      if (stageChip) renderStage(Number(stageChip.dataset.stage));
      if (stageDir) renderStage(currentStage + Number(stageDir.dataset.stageDir));
      return;
    }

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