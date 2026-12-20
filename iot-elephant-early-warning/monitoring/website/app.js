const BROKER_WSS = "wss://broker.hivemq.com:8884/mqtt";
const TOPIC = "uas/kelompok5/elephant-ews/telemetry";

const connBadge = document.getElementById("conn-badge");
const statusEl = document.getElementById("status-value");
const distanceEl = document.getElementById("distance-value");
const deviceEl = document.getElementById("device-value");
const timeEl = document.getElementById("time-value");
const simBanner = document.getElementById("sim-banner");
const historyBody = document.getElementById("history-body");
const btnSim = document.getElementById("btn-sim");

function updateUI(data, isSimulation = false) {
  const status = data.status || "INVALID";
  statusEl.textContent = status;
  statusEl.className = `status-text ${status}`;
  distanceEl.textContent = typeof data.distance_cm === "number" ? `${data.distance_cm.toFixed(1)} cm` : "-- cm";
  deviceEl.textContent = data.device_id || "--";
  const now = new Date().toLocaleTimeString("id-ID");
  timeEl.textContent = now;

  simBanner.classList.toggle("hidden", !isSimulation);

  const row = document.createElement("tr");
  row.innerHTML = `
    <td>${now}</td>
    <td>${data.device_id || "--"}</td>
    <td>${typeof data.distance_cm === "number" ? data.distance_cm.toFixed(1) : "--"}</td>
    <td class="${status}">${status}</td>
    <td>${isSimulation ? "SIMULATION" : "LIVE MQTT"}</td>
  `;
  historyBody.prepend(row);
  if (historyBody.children.length > 15) {
    historyBody.removeChild(historyBody.lastChild);
  }
}

const client = mqtt.connect(BROKER_WSS, {
  clientId: "web-kelompok5-" + Math.random().toString(16).slice(2, 8),
  clean: true
});

client.on("connect", () => {
  connBadge.textContent = "MQTT: Terhubung";
  connBadge.className = "badge connected";
  client.subscribe(TOPIC);
});

client.on("close", () => {
  connBadge.textContent = "MQTT: Terputus";
  connBadge.className = "badge disconnected";
});

client.on("message", (_topic, message) => {
  try {
    const data = JSON.parse(message.toString());
    updateUI(data, false);
  } catch (e) {
    console.error("Payload tidak valid:", e);
  }
});

btnSim.addEventListener("click", () => {
  const samples = [
    { device_id: "sim-ui", distance_cm: 245.0, status: "AMAN" },
    { device_id: "sim-ui", distance_cm: 150.0, status: "WASPADA" },
    { device_id: "sim-ui", distance_cm: 75.0, status: "BAHAYA" }
  ];
  const pick = samples[Math.floor(Math.random() * samples.length)];
  updateUI(pick, true);
});
