---
applyTo: "**/*"
---

# IoT Safety, Secrets & Architecture Rules

- **Distance-Only Detection**: Treat HC-SR04 readings strictly as distance measurements (cm/m) against a threshold; do not label them as computer-vision or species recognition.
- **Secrets Management**: Keep `TELEGRAM_BOT_TOKEN`, `MQTT_USER`, `MQTT_PASS`, and `WIFI_PASSWORD` out of source control. Use `.env` (gitignored) or Railway environment variables.
- **Encryption Honesty**: Do not state that MQTT or HTTP traffic is encrypted unless TLS/SSL is explicitly configured and verified.
- **Node-RED & CSV**: Keep Node-RED flows modular and ensure CSV export paths and schemas are documented without hardcoding local machine paths.
