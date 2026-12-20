# Draf Laporan Akhir UAS — Prototipe Sistem Peringatan Dini Gajah Liar Berbasis IoT

**Acuan:** `laporan/Laporan_UAS_IoT_Judul_dan_Ringkasan_Kelompok5_Revisi.docx`

## BAB I — Pendahuluan
- **Latar Belakang:** Pemantauan gajah liar di area kebun/permukiman masih mengandalkan pengamatan manual.
- **Tujuan:** Merancang prototipe sistem peringatan dini kedekatan objek berbasis IoT dengan dua ESP32, HC-SR04, MQTT, LED/buzzer, Telegram Bot, dan Node-RED menggunakan boneka gajah sebagai objek simulasi.
- **Batasan:** Sensor HC-SR04 hanya mengukur jarak (tidak mengenali spesies gajah), enkripsi MQTT/TLS belum diterapkan, dan pengujian dilakukan pada lingkungan simulasi terkendali.

## BAB II — Landasan Teori
- Mikrokontroler ESP32 (Espressif Systems, 2024)
- Sensor Ultrasonik HC-SR04 (Elec Freaks, n.d.)
- Protokol MQTT 3.1.1 (OASIS, 2014)
- Telegram Bot API & Node-RED (OpenJS Foundation)

## BAB III — Perancangan Sistem
- **Arsitektur 4 Bagian:** Objek Simulasi & HC-SR04 → ESP32 #1 (Sensor Node) → Broker MQTT → ESP32 #2 (Alert Node: LED, Buzzer, Telegram) & Node-RED (Dashboard + CSV).
- **Desain Kelistrikan & Pin Mapping:** Mengacu pada `hardware/wiring/ELECTRICAL_DESIGN_AND_SAFETY.md` dan `hardware/wiring/PIN_MAPPING.md` (termasuk pembagi tegangan ECHO 5V → 3,33V).

## BAB IV — Implementasi
- **Hardware:** Perakitan sesuai `hardware/assembly-guide/ASSEMBLY_GUIDE.md`.
- **Firmware:** `firmware/sensor-node/sensor_node.ino` dan `firmware/alert-node/alert_node.ino`.
- **Integrasi & Monitoring:** `integrations/node-red/elephant_ews_flow.json` dan `monitoring/website/`.

## BAB V — Pengujian dan Pembahasan
> **[BELUM DIISI — MENUNGGU HASIL PENGUJIAN FISIK]**  
> Isi bab ini berdasarkan hasil aktual pada `testing/HARDWARE_TEST_PLAN.md` dan bukti `testing/SCREENSHOT_CHECKLIST.md`.

## BAB VI — Kesimpulan dan Saran
> **[MENUNGGU HASIL PENGUJIAN FISIK]**
