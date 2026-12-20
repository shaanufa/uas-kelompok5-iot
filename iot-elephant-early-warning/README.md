# IoT Elephant Early Warning System

Prototipe sistem peringatan dini kedekatan objek berbasis IoT menggunakan **dua ESP32**, sensor ultrasonik **HC-SR04**, protokol **MQTT**, indikator **LED & piezo buzzer**, notifikasi **Telegram Bot**, serta monitoring **Node-RED (CSV)** dan **Website Dashboard**.

> [!NOTE]
> Proyek ini menggunakan **boneka gajah** sebagai objek simulasi fisik. Sensor HC-SR04 hanya mengukur jarak permukaan terdekat dan tidak mampu mengenali jenis atau spesies objek. Komunikasi MQTT 3.1.1 standar pada prototipe ini belum menggunakan enkripsi TLS.

## Struktur Proyek

- `hardware/` — BOM, desain kelistrikan (pembagi tegangan 5V→3,3V), pin mapping, diagram, dan panduan perakitan.
- `firmware/` — Kode Arduino/ESP32 untuk `sensor-node` (ESP32 #1) dan `alert-node` (ESP32 #2 + Telegram).
- `communication/mqtt/` — Spesifikasi topik dan kontrak payload JSON.
- `integrations/node-red/` — Flow JSON Node-RED untuk monitoring dan pencatatan CSV.
- `monitoring/website/` — Dashboard web pendukung berbasis JavaScript (MQTT over WebSocket).
- `deployment/` — Evaluasi deployment (Railway vs lokal).
- `testing/` — Rencana pengujian fisik (13 skenario) dan checklist bukti screenshot.
- `documentation/` — Laporan audit (Phase 1) dan draf laporan akademik.

## Cara Memulai

1. Rakit rangkaian sesuai [ASSEMBLY_GUIDE.md](hardware/assembly-guide/ASSEMBLY_GUIDE.md) dan pastikan pembagi tegangan ECHO terpasang.
2. Salin `secrets.h.example` menjadi `secrets.h` di masing-masing folder `firmware/sensor-node/` dan `firmware/alert-node/`, lalu isi kredensial Wi-Fi dan Telegram.
3. Upload firmware ke kedua ESP32.
4. Impor `integrations/node-red/elephant_ews_flow.json` ke Node-RED untuk pencatatan CSV.
5. Buka `monitoring/website/index.html` di browser untuk melihat dashboard pendukung.
