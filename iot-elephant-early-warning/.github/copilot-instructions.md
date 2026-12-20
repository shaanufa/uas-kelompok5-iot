# Copilot Instructions — `iot-elephant-early-warning`

## Project Context
- **Hardware**: Two ESP32 microcontrollers, HC-SR04 ultrasonic distance sensors, LED and buzzer indicators.
- **Simulation Object**: Toy/plush elephant (*boneka gajah*) used to simulate proximity events.
- **Messaging & Monitoring**: MQTT for telemetry/alerts, Node-RED for flow monitoring and CSV logging, Telegram Bot API for notifications.
- **Frontend & Hosting**: JavaScript-based website dashboard, with Railway as the hosting candidate.

## Strict Project Rules
1. **Sensor Semantics**: HC-SR04 measures distance only. Never assume or claim that the sensor recognizes or classifies elephants.
2. **Security & Secrets**: Never claim encryption (TLS/MQTT auth) is enabled unless explicitly configured. Never hardcode Wi-Fi credentials, MQTT passwords, or Telegram Bot tokens; use environment variables or gitignored config files.
3. **No Invented Hardware Configs**: Never invent GPIO pin mappings, broker URLs, or credentials—always ask or read from existing project files.
4. **Frontend Stack**: Use JavaScript for the website dashboard unless explicitly instructed otherwise.

## Agent Skills (Progressive Disclosure)
Before starting a task, check `.github/skills/` and load only the relevant `SKILL.md`:
- **ESP32-WROOM 30-Pin Pinout & Hardware**: `.github/skills/esp32-wroom-30pin/SKILL.md`
- **ESP32 Wi-Fi & Reliability**: `.github/skills/esp32-wifi-reliability/SKILL.md`
- **ESP32 Debugging & Testing**: `.github/skills/esp32-debugging/SKILL.md`
- **Systematic Debugging (Root Cause)**: `.github/skills/systematic-debugging/SKILL.md`
- **MQTT & IoT Messaging**: `.github/skills/mqtt-development/SKILL.md`
- **Telegram Bot API**: `.github/skills/telegram-bot-builder/SKILL.md`
- **Frontend Dashboard & UI/UX**: `.github/skills/frontend-design/SKILL.md`
- **Railway Deployment**: `.github/skills/use-railway/SKILL.md`
- **README & Documentation**: `.github/skills/create-readme/SKILL.md`
- **Technical Documentation (Diátaxis)**: `.github/skills/documentation-writer/SKILL.md`
- **Git Workflow & Commits**: `.github/skills/git-commit/SKILL.md`
