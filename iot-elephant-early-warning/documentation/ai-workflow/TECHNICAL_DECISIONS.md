# Technical Decisions

> [!NOTE]
> Distinguish **Confirmed**, **Proposed**, **Needs User Confirmation**, and **Superseded** decisions. Never treat proposals as implemented facts. Never overwrite a decision without recording the reason.

| Decision | Reason | Status | Reference |
|---|---|---|---|
| Use two ESP32 nodes (Sensor Node + Alert Node) communicating via MQTT | Decouples ultrasonic sensing from local LED/buzzer alerting and enables remote monitoring | Confirmed | [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md) |
| HC-SR04 used strictly for distance measurement (no elephant recognition) | Ultrasonic sensors only measure distance; toy elephant (*boneka gajah*) simulates proximity | Confirmed | [.github/copilot-instructions.md](../../.github/copilot-instructions.md) |
| Store secrets in gitignored `secrets.h` / `.env` using `.example` templates | Prevents accidental commit of Wi-Fi, MQTT, or Telegram credentials | Confirmed | [.github/copilot-instructions.md](../../.github/copilot-instructions.md) |
| Use JavaScript (`index.html`, `app.js`, `style.css`) for the web dashboard | Keeps frontend lightweight and aligned with project rules | Confirmed | [monitoring/website/app.js](../../monitoring/website/app.js) |
| Use Node-RED for flow monitoring, CSV logging, and Telegram forwarding | Visual IoT orchestration with built-in MQTT, file I/O, and HTTP/Telegram nodes | Confirmed | [integrations/node-red/elephant_ews_flow.json](../../integrations/node-red/elephant_ews_flow.json) |
| Evaluate Railway as hosting candidate for web dashboard / services | Documented as hosting candidate pending deployment confirmation | Proposed | [deployment/RAILWAY_EVALUATION.md](../../deployment/RAILWAY_EVALUATION.md) |
| Single Source of Truth AI instructions via root `AGENTS.md` -> `.github/copilot-instructions.md` + `documentation/ai-workflow/` | Minimizes token usage and prevents duplicate or conflicting AI rules | Confirmed | [PERMANENT_AI_INSTRUCTIONS.md](PERMANENT_AI_INSTRUCTIONS.md) |
