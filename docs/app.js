document.addEventListener("DOMContentLoaded", () => {
  const STORAGE_KEY = "catchit_tutorial_progress_v1";
  const panels = Array.from(document.querySelectorAll(".step-panel"));
  const navList = document.getElementById("step-nav");
  const prevBtn = document.getElementById("prev-btn");
  const nextBtn = document.getElementById("next-btn");
  const doneCheckbox = document.getElementById("step-done-checkbox");
  const progressText = document.getElementById("progress-text");
  const progressFill = document.getElementById("progress-fill");

  let currentStep = 0;
  let completedSteps = new Set(JSON.parse(localStorage.getItem(STORAGE_KEY) || "[]"));

  // Navigation aus den vorhandenen Step-Panels aufbauen
  panels.forEach((panel, index) => {
    const li = document.createElement("li");
    const btn = document.createElement("button");
    btn.type = "button";
    btn.dataset.index = index;
    btn.innerHTML = `<span>${panel.dataset.title}</span><span class="status-dot">○</span>`;
    btn.addEventListener("click", () => showStep(index));
    li.appendChild(btn);
    navList.appendChild(li);
  });

  // Copy-Buttons zu allen <pre>-Blöcken hinzufügen
  document.querySelectorAll("pre").forEach((pre) => {
    const wrapper = document.createElement("div");
    wrapper.className = "pre-wrapper";
    pre.parentNode.insertBefore(wrapper, pre);
    wrapper.appendChild(pre);

    const copyBtn = document.createElement("button");
    copyBtn.type = "button";
    copyBtn.className = "copy-btn";
    copyBtn.textContent = "Kopieren";
    copyBtn.addEventListener("click", async () => {
      await navigator.clipboard.writeText(pre.innerText);
      copyBtn.textContent = "Kopiert!";
      setTimeout(() => (copyBtn.textContent = "Kopieren"), 1500);
    });
    wrapper.appendChild(copyBtn);
  });

  function updateUI() {
    panels.forEach((p, idx) => p.classList.toggle("active", idx === currentStep));

    const navButtons = navList.querySelectorAll("button");
    navButtons.forEach((btn, idx) => {
      const isDone = completedSteps.has(idx);
      btn.classList.toggle("active", idx === currentStep);
      btn.classList.toggle("done", isDone);
      btn.querySelector(".status-dot").textContent = isDone ? "✔" : "○";
    });

    doneCheckbox.checked = completedSteps.has(currentStep);
    prevBtn.disabled = currentStep === 0;
    nextBtn.disabled = currentStep === panels.length - 1;

    const total = panels.length;
    const doneCount = completedSteps.size;
    progressText.textContent = `${doneCount} / ${total} Schritte erledigt`;
    progressFill.style.width = `${Math.round((doneCount / total) * 100)}%`;
  }

  function showStep(index) {
    currentStep = Math.max(0, Math.min(panels.length - 1, index));
    updateUI();
  }

  doneCheckbox.addEventListener("change", () => {
    if (doneCheckbox.checked) {
      completedSteps.add(currentStep);
    } else {
      completedSteps.delete(currentStep);
    }
    localStorage.setItem(STORAGE_KEY, JSON.stringify(Array.from(completedSteps)));
    updateUI();
  });

  prevBtn.addEventListener("click", () => showStep(currentStep - 1));
  nextBtn.addEventListener("click", () => showStep(currentStep + 1));

  showStep(0);
});