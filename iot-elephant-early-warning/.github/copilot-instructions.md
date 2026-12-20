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

## Context Update & Task Completion Protocol
### Task Lifecycle
Use these statuses accurately:
- `NOT STARTED`
- `IN PROGRESS`
- `BLOCKED`
- `NEEDS USER CONFIRMATION`
- `COMPLETED` (work finished, not yet validated)
- `VERIFIED` (backed by actual validation evidence; never mark `VERIFIED` without it)

### End-of-Task Checklist
At the end of every meaningful task:
1. Review all changes and confirm the requested scope was fulfilled.
2. Run relevant tests or validation and record actual results (never invent or extrapolate).
3. Identify any unresolved issues or blockers.
4. Update `documentation/ai-workflow/TASK_CONTEXT.md` with the latest verified state.
5. Update `documentation/ai-workflow/TECHNICAL_DECISIONS.md` if a meaningful decision was made (never overwrite previous decisions without recording the reason).
6. Add a concise entry to `documentation/ai-workflow/TASK_LOG.md`.
7. Update `documentation/ai-workflow/PROJECT_CONTEXT.md` only when stable project facts change.
8. Update `documentation/ai-workflow/LATEST_HANDOVER.md` with Current State, Work Completed, Validation, Remaining Work, Next Action, and Continuation Instructions.

### Git Awareness
If Git is available:
- Check `git status` to identify modified and untracked files.
- Do not discard user changes.
- Do not commit or push without explicit user authorization, and never claim changes are committed unless verified.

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
