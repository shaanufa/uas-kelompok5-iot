# Project Context — IoT Elephant Early Warning System

> [!NOTE]
> This file stores concise, relatively stable project facts and links to authoritative documents. Do not duplicate full technical specifications here.

## 1. Project Objective

Prototype an IoT-based Wild Elephant Early Warning System using two ESP32 microcontrollers, HC-SR04 ultrasonic distance sensors, MQTT messaging, Node-RED monitoring with CSV logging, Telegram Bot API notifications, and a JavaScript web dashboard. A toy/plush elephant (*boneka gajah*) is used to simulate proximity events.

## 2. System Architecture

- **Sensor Node (`firmware/sensor-node/`)**: ESP32 + HC-SR04 ultrasonic sensor measures distance and publishes telemetry/alerts over MQTT.
- **Alert Node (`firmware/alert-node/`)**: ESP32 + LED and buzzer indicators subscribes to MQTT alert topics and triggers local visual/audio warnings.
- **MQTT Broker (`communication/mqtt/MQTT_SPEC.md`)**: Central message broker connecting Sensor Node, Alert Node, Node-RED, and the web dashboard.
- **Node-RED (`integrations/node-red/elephant_ews_flow.json`)**: Subscribes to MQTT topics, logs telemetry/events to CSV, and forwards alert notifications to Telegram.
- **Telegram Bot**: Delivers real-time proximity alert notifications to users.
- **Web Dashboard (`monitoring/website/`)**: JavaScript-based (`index.html`, `app.js`, `style.css`) monitoring interface; Railway (`deployment/RAILWAY_EVALUATION.md`) is the hosting candidate.

## 3. Hardware & Pin Mapping

- **Microcontrollers**: Two ESP32-WROOM (30-pin) boards.
- **Sensor**: HC-SR04 ultrasonic distance sensor (measures distance only; does **not** recognize or classify elephants).
- **Indicators**: LEDs and buzzer on the Alert Node.
- **Authoritative Hardware Docs**:
  - [hardware/wiring/PIN_MAPPING.md](../../hardware/wiring/PIN_MAPPING.md)
  - [hardware/wiring/ELECTRICAL_DESIGN_AND_SAFETY.md](../../hardware/wiring/ELECTRICAL_DESIGN_AND_SAFETY.md)
  - [hardware/bom/BOM.md](../../hardware/bom/BOM.md)
  - [hardware/assembly-guide/ASSEMBLY_GUIDE.md](../../hardware/assembly-guide/ASSEMBLY_GUIDE.md)

## 4. Confirmed Technical Constraints & Rules

- **Sensor Semantics**: HC-SR04 measures distance only. Never claim it recognizes or classifies elephants.
- **Security & Secrets**: Never hardcode Wi-Fi credentials, MQTT passwords, or Telegram Bot tokens. Use `secrets.h` (gitignored, based on `secrets.h.example`) or `.env` (based on `.env.example`). Never claim TLS/MQTT encryption is enabled unless explicitly configured.
- **No Invented Configs**: Always read GPIO pin mappings, broker URLs, and credentials from existing project files or ask the user.
- **Frontend Stack**: Use JavaScript for the monitoring website unless explicitly instructed otherwise.

## 5. Authoritative References

- Primary AI Instructions: [.github/copilot-instructions.md](../../.github/copilot-instructions.md)
- Safety & Architecture Rules: [.github/instructions/iot-safety-and-architecture.instructions.md](../../.github/instructions/iot-safety-and-architecture.instructions.md)
- MQTT Specification: [communication/mqtt/MQTT_SPEC.md](../../communication/mqtt/MQTT_SPEC.md)
- Node-RED Flow: [integrations/node-red/elephant_ews_flow.json](../../integrations/node-red/elephant_ews_flow.json)
- Testing Plan: [testing/HARDWARE_TEST_PLAN.md](../../testing/HARDWARE_TEST_PLAN.md)
- AI Instruction Architecture: [PERMANENT_AI_INSTRUCTIONS.md](PERMANENT_AI_INSTRUCTIONS.md)
