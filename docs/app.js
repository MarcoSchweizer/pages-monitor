document.addEventListener("DOMContentLoaded", () => {
  const STORAGE_KEY = "catchit_ms_progress_v1";
  const stepOrder = ["t00", "t01", "t02", "t03", "t04", "t05", "t06", "t07"];
  let completed = new Set(JSON.parse(localStorage.getItem(STORAGE_KEY) || "[]"));

  const heroTitle = document.getElementById("hero-title");
  const heroKicker = document.getElementById("hero-kicker");
  const progressLabel = document.getElementById("progress-label");
  const progressFill = document.getElementById("progress-fill");
  const dropdownBtn = document.getElementById("catchit-menu-btn");
  const dropdownMenu = document.getElementById("catchit-dropdown");

  // Dropdown-Menü (Catch-It) öffnen/schließen
  dropdownBtn.addEventListener("click", (e) => {
    e.stopPropagation();
    dropdownMenu.classList.toggle("open");
  });
  document.addEventListener("click", () => dropdownMenu.classList.remove("open"));

  // Copy-Buttons an allen <pre>-Codeblöcken einfügen
  document.querySelectorAll("pre").forEach((pre) => {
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

  // Footer-Navigation für T00 bis T07 dynamisch generieren
  stepOrder.forEach((stepId, idx) => {
    const article = document.getElementById(`page-${stepId}`);
    const footer = article.querySelector(".page-footer");
    const prevId = idx > 0 ? stepOrder[idx - 1] : "home";
    const nextId = idx < stepOrder.length - 1 ? stepOrder[idx + 1] : "home";
    const nextLabel = idx < stepOrder.length - 1 ? `Weiter zu ${stepOrder[idx + 1].toUpperCase()} →` : "Zurück zur Startseite ✓";

    footer.innerHTML = `
      <div class="step-nav-bar">
        <button type="button" class="btn-outline" data-go="${prevId}">← Zurück</button>
        <label class="done-label">
          <input type="checkbox" class="step-check" data-step="${stepId}" ${completed.has(stepId) ? "checked" : ""} />
          <span>Modul als erledigt markieren</span>
        </label>
        <button type="button" class="btn-magenta" data-go="${nextId}">${nextLabel}</button>
      </div>
    `;
  });

  function updateProgress() {
    const count = completed.size;
    progressLabel.textContent = `Lernfortschritt: ${count} von ${stepOrder.length} Modulen abgeschlossen`;
    progressFill.style.width = `${Math.round((count / stepOrder.length) * 100)}%`;

    document.querySelectorAll("#catchit-dropdown a").forEach((link) => {
      link.classList.toggle("done", completed.has(link.dataset.page));
    });
  }

  function showPage(pageId) {
    if (!document.getElementById(`page-${pageId}`)) pageId = "home";

    document.querySelectorAll(".page").forEach((p) => p.classList.remove("active"));
    const activePage = document.getElementById(`page-${pageId}`);
    activePage.classList.add("active");

    if (pageId === "home") {
      heroKicker.textContent = "DIY MAKER-KIT • ESP8266 & VVS";
      heroTitle.innerHTML = "Abfahrtsmonitor -<br />Tutorial";
    } else {
      heroKicker.textContent = activePage.dataset.kicker || "Catch-It Tutorial";
      heroTitle.textContent = activePage.dataset.title || pageId.toUpperCase();
    }

    document.querySelectorAll("[data-page]").forEach((el) => {
      el.classList.toggle("active", el.dataset.page === pageId);
    });
    dropdownBtn.classList.toggle("active", pageId !== "home");

    window.location.hash = pageId;
    window.scrollTo({ top: 0, behavior: "smooth" });
  }

  // Klick-Events für Navigation & Buttons
  document.addEventListener("click", (e) => {
    const target = e.target.closest("[data-page], [data-go]");
    if (!target) return;
    e.preventDefault();
    const dest = target.dataset.page || target.dataset.go;
    dropdownMenu.classList.remove("open");
    showPage(dest);
  });

  // Checkbox-Events für Fortschritt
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