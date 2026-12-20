# Git and Security Audit

**Tanggal Audit:** 2026-12-20

---

## 1. Kondisi Repositori Git

- **Branch aktif:** `main` (terhubung ke `origin/main` di `https://github.com/shaanufa/uas-kelompok5-iot.git`).
- **Riwayat commit:** 2 commit (`546f6fa first commit`, `2caa7fc Initial project setup`).
- **Status working tree:** Bersih sebelum audit ini dibuat.

---

## 2. Audit Keamanan

| Aspek Keamanan | Status Saat Ini | Risiko & Rekomendasi |
|---|---|---|
| **`.gitignore`** | **Belum tersedia** | Risiko tinggi: file `.env`, kredensial Wi-Fi, atau file sementara dapat tidak sengaja ter-commit ke repositori publik. **Wajib dibuat sebelum coding.** |
| **`.env.example`** | **Belum tersedia** | Diperlukan sebagai template variabel lingkungan (`WIFI_SSID`, `WIFI_PASSWORD`, `MQTT_BROKER`, `MQTT_USER`, `MQTT_PASS`, `TELEGRAM_BOT_TOKEN`, `TELEGRAM_CHAT_ID`). |
| **Enkripsi MQTT / TLS** | **Belum diterapkan** | Sesuai dokumen revisi, MQTT 3.1.1 standar belum menggunakan TLS. Dilarang mengklaim sistem terenkripsi. |
| **Kredensial di Source Code** | Belum ada source code | Pastikan seluruh kredensial dipisahkan ke `secrets.h` (gitignored) untuk ESP32 dan `.env` untuk Node-RED/website. |
| **Token Telegram** | Belum dikonfigurasi | Jangan pernah menaruh token bot di source code, laporan, maupun screenshot. |
