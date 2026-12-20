# Recommended Action Plan (Roadmap Bertahap)

**Tanggal:** 2026-12-20

---

## Phase 1 — Audit (Selesai)
- **Output:** 6 dokumen audit di `documentation/audit/`.
- **Acceptance Criteria:** Seluruh resource, arsitektur, dan risiko keamanan terpetakan.

## Phase 2 — Hardware Design & Security Foundation
- **Dependency:** Phase 1 selesai.
- **Task:**
  1. Buat `.gitignore` dan `.env.example`.
  2. Susun BOM lengkap (`hardware/bom/`).
  3. Rancang kelistrikan, pembagi tegangan ECHO 5V→3,3V, dan Pin Mapping (`hardware/wiring/`).
  4. Buat diagram blok & diagram koneksi (`hardware/diagrams/`).
  5. Buat panduan perakitan fisik & checklist keselamatan (`hardware/assembly-guide/`).
- **Acceptance Criteria:** Desain rangkaian aman untuk GPIO 3,3V ESP32 dan siap dirakit.

## Phase 3 — Hardware Assembly & ESP32 Firmware
- **Dependency:** Phase 2 selesai (pin mapping & wiring tervalidasi).
- **Task:**
  1. Perakitan fisik ESP32 #1 (HC-SR04 + voltage divider) dan ESP32 #2 (LED + buzzer).
  2. Uji lokal sensor HC-SR04 serta uji lokal LED & buzzer tanpa MQTT.
  3. Implementasi firmware `firmware/sensor-node/` dan `firmware/alert-node/`.
- **Acceptance Criteria:** Sensor membaca jarak akurat dan indikator merespons ambang batas.

## Phase 4 — IoT Integration (Wi-Fi, MQTT, Telegram)
- **Dependency:** Phase 3 selesai.
- **Task:**
  1. Definisikan kontrak topik & payload JSON (`communication/mqtt/`).
  2. Integrasikan Wi-Fi & MQTT pada kedua ESP32.
  3. Implementasikan notifikasi Telegram anti-spam (`integrations/telegram/`).
- **Acceptance Criteria:** Perubahan status pada ESP32 #1 memicu ESP32 #2 dan mengirim notifikasi Telegram.

## Phase 5 — Monitoring (Node-RED, CSV, Website)
- **Dependency:** Phase 4 selesai.
- **Task:**
  1. Buat flow Node-RED JSON + CSV logging (`integrations/node-red/`).
  2. Buat website dashboard pendukung berbasis JavaScript (`monitoring/website/`).
- **Acceptance Criteria:** Data real-time tampil di Node-RED, tersimpan ke CSV, dan tampil di website.

## Phase 6 — Deployment Evaluation
- **Dependency:** Phase 5 selesai.
- **Task:** Evaluasi kebutuhan hosting (Railway vs alternatif) untuk dashboard/broker.

## Phase 7 — Physical Testing & Academic Report
- **Dependency:** Phase 3–6 selesai.
- **Task:** Eksekusi 13 skenario uji fisik, kumpulkan screenshot (`SS-01` s.d. `SS-23`), dan finalisasi laporan UAS BAB I–VI.
