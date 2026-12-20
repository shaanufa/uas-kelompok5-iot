# Project Audit Report — IoT Elephant Early Warning System

**Tanggal Audit:** 2026-12-20  
**Scope:** Root `UAS-v2/` dan subdirektori `iot-elephant-early-warning/`

---

## 1. Ringkasan Eksekutif

Proyek **Prototipe Sistem Peringatan Dini Gajah Liar Berbasis IoT dengan Notifikasi Telegram Menggunakan Dua ESP32 dan MQTT** saat ini berada pada **tahap awal (initial setup)**. Struktur repositori baru berisi dokumen akademik revisi (`laporan/`), konfigurasi instruksi dan skills agen (`.github/`), serta `README.md` minimal. Belum ada implementasi hardware, firmware ESP32, konfigurasi MQTT, flow Node-RED, integrasi Telegram, dashboard website, maupun dokumentasi pengujian.

---

## 2. Inventaris File dan Folder

| Path | Status | Keterangan |
|---|---|---|
| `README.md` | Tersedia (Minimal) | Hanya berisi `# uas-kelompok5-iot` (2 baris). |
| `laporan/Laporan_UAS_IoT_Judul_dan_Ringkasan_Kelompok5_Revisi.docx` | Tersedia | Dokumen revisi 7 halaman; menjadi acuan utama rancangan sistem. |
| `laporan/Referensi_UAS_IoT_Kelompok5.ris` | Tersedia | File referensi bibliografi. |
| `iot-elephant-early-warning/.github/copilot-instructions.md` | Tersedia | Aturan proyek & daftar 8 skills. |
| `iot-elephant-early-warning/.github/instructions/iot-safety-and-architecture.instructions.md` | Tersedia | Aturan keselamatan sensor, secrets, enkripsi, dan Node-RED. |
| `iot-elephant-early-warning/.github/skills/*` | Tersedia (8 skills) | `create-readme`, `esp32-debugging`, `esp32-wifi-reliability`, `frontend-design`, `git-commit`, `mqtt-development`, `telegram-bot-builder`, `use-railway`. |
| `iot-elephant-early-warning/hardware/` | Belum tersedia | Belum ada BOM, diagram blok, wiring, pin mapping, maupun assembly guide. |
| `iot-elephant-early-warning/firmware/` | Belum tersedia | Belum ada kode untuk `sensor-node` maupun `alert-node`. |
| `iot-elephant-early-warning/communication/mqtt/` | Belum tersedia | Belum ada kontrak topik, payload JSON, atau konfigurasi broker. |
| `iot-elephant-early-warning/integrations/` | Belum tersedia | Belum ada integrasi Telegram maupun flow Node-RED JSON. |
| `iot-elephant-early-warning/monitoring/website/` | Belum tersedia | Belum ada dashboard website pendukung. |
| `iot-elephant-early-warning/deployment/` | Belum tersedia | Belum ada konfigurasi deployment. |
| `iot-elephant-early-warning/testing/` | Belum tersedia | Belum ada test plan maupun test report. |
| `.gitignore` / `.env.example` | Belum tersedia | **Temuan kritis keamanan**: belum ada proteksi file rahasia sebelum pengembangan dimulai. |

---

## 3. Gap Utama

1. **Ketiadaan Artefak Hardware**: Belum ada BOM, desain kelistrikan (khususnya pembagi tegangan 5V ke 3,3V untuk pin ECHO HC-SR04), pin mapping final, dan panduan perakitan.
2. **Ketiadaan Firmware & Integrasi**: Firmware kedua ESP32, kontrak MQTT, bot Telegram, dan Node-RED belum dibuat.
3. **Ketiadaan Proteksi Repositori**: Belum ada `.gitignore` dan `.env.example`.
4. **Kesenjangan Dokumentasi Akademik**: Dokumen revisi masih berupa Judul dan Ringkasan (belum menjadi laporan lengkap BAB I–VI) serta masih memiliki placeholder `[Nama Mahasiswa] / [NIM]`, `[Program Studi]`, dan `[Tulis konfigurasi final: ...]`.
