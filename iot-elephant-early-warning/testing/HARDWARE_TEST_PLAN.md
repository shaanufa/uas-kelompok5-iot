# Hardware Test Plan — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20  
**Catatan:** Kolom *Actual Result* dan *Status* **wajib diisi setelah pengujian fisik langsung**. Jangan mengisi berdasarkan perkiraan.

---

## Tabel Skenario Pengujian Fisik

| No | Skenario | Expected Result | Actual Result | Status | Evidence |
|---|---|---|---|---|---|
| 1 | Sensor membaca jarak > 200 cm | Status `AMAN`, `distance_cm` > 200 | | | `SS-17` |
| 2 | Sensor membaca jarak 101–200 cm | Status `WASPADA`, `distance_cm` 101–200 | | | `SS-18` |
| 3 | Sensor membaca jarak ≤ 100 cm | Status `BAHAYA`, `distance_cm` ≤ 100 | | | `SS-19` |
| 4 | LED merespons kategori jarak | Hijau nyala (`AMAN`), Merah kedip lambat (`WASPADA`), Merah kedip cepat (`BAHAYA`) | | | `SS-06` |
| 5 | Buzzer merespons kategori jarak | Mati (`AMAN`), bunyi lambat (`WASPADA`), bunyi cepat (`BAHAYA`) | | | `SS-06` |
| 6 | ESP32 #1 mengirim MQTT | Payload JSON terkirim ke topik `uas/kelompok5/elephant-ews/telemetry` | | | `SS-10` |
| 7 | ESP32 #2 menerima MQTT | ESP32 #2 subscribe & memproses payload dari ESP32 #1 | | | `SS-11` |
| 8 | Sensor mengalami timeout | Firmware menghasilkan status `INVALID`, tidak memicu alarm palsu | | | |
| 9 | Wi-Fi terputus | ESP32 melakukan auto-reconnect tanpa crash/reboot | | | `SS-21` |
| 10 | MQTT broker tidak tersedia | ESP32 mencoba reconnect tiap 5 detik tanpa freeze | | | `SS-21` |
| 11 | Telegram mengirim notifikasi | Bot mengirim pesan saat transisi ke `WASPADA` atau `BAHAYA` | | | `SS-16` |
| 12 | Node-RED menerima data | Node-RED menampilkan payload pada debug/dashboard | | | `SS-12`, `SS-13` |
| 13 | Data tercatat ke CSV | Baris baru tertulis di `data/elephant_ews_log.csv` | | | `SS-14` |
