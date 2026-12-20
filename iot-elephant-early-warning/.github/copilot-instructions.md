# Copilot Instructions — `iot-elephant-early-warning`

## Mandatory Pre-Task Protocol
Before starting any task:
1. Read this primary instruction file completely before any task. From the repository root, its path is `iot-elephant-early-warning/.github/copilot-instructions.md`; from the `iot-elephant-early-warning/` project directory, its path is `.github/copilot-instructions.md`.
2. Load only relevant existing documentation, skills, source files, and previous task results.
3. Check the current implementation and continue from the latest verified state.
4. Avoid repeated investigation, unnecessary file reads, duplicated work, and unrelated changes.
5. Reuse existing project patterns, decisions, and completed outputs.
6. If essential context is missing, ask before making assumptions.

Work incrementally, preserve existing functionality, and optimize token usage.

## Context Loading Rules
Read project context in this order (do not load every document automatically):
1. `.github/copilot-instructions.md` (this file)
2. `documentation/ai-workflow/TASK_CONTEXT.md`
3. `documentation/ai-workflow/PROJECT_CONTEXT.md`
4. `documentation/ai-workflow/TECHNICAL_DECISIONS.md` (only when relevant)
5. Specific technical documents and source files required by the task.

Read `documentation/ai-workflow/TASK_LOG.md` only when historical information is needed.

## Context Update Rules
At the end of each meaningful task:
- Update `documentation/ai-workflow/TASK_CONTEXT.md` with the latest verified state.
- Record important decisions in `documentation/ai-workflow/TECHNICAL_DECISIONS.md` (never overwrite previous decisions without recording the reason).
- Add a concise entry to `documentation/ai-workflow/TASK_LOG.md`.
- Update `documentation/ai-workflow/PROJECT_CONTEXT.md` only when stable project facts change.
- Never mark a task complete without verification.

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
