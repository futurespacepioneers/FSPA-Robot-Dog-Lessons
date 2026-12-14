const params = new URLSearchParams(window.location.search);
let targetHost = params.get("target") || "mysatellite.local";
const connEl = document.getElementById("dogConn");
const actEl = document.getElementById("dogActionLabel");

async function sendDogAction(action) {
  try {
    const res = await fetch(`http://${targetHost}/api/dog/action`, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ action }),
    });
    if (res.ok) {
      const data = await res.json();
      actEl.textContent = data.action || action;
      connEl.textContent = `Connected (${targetHost})`;
      connEl.classList.add("ok");
    }
  } catch (_) {
    connEl.textContent = "Disconnected";
    connEl.classList.remove("ok");
  }
}

document.querySelectorAll("[data-act]").forEach((btn) => {
  btn.addEventListener("click", () => sendDogAction(btn.dataset.act));
});
document.getElementById("btnEstop").addEventListener("click", () => sendDogAction("estop"));

window.addEventListener("message", (event) => {
  if (event.data && event.data.type === "FSPA_SET_TARGET" && event.data.target) {
    targetHost = event.data.target;
  }
});
