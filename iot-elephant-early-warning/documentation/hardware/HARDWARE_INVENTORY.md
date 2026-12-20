# Hardware Inventory — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20  
**Acuan:** `documentation/audit/HARDWARE_ARCHITECTURE_AUDIT.md`, `hardware/bom/BOM.md`, `firmware/sensor-node/sensor_node.ino`, `firmware/alert-node/alert_node.ino`

Dokumen ini menginventarisasi seluruh kebutuhan perangkat keras untuk membangun prototipe fisik **Sistem Peringatan Dini Gajah Liar Berbasis IoT** menggunakan dua ESP32 dan MQTT. Status kepemilikan fisik tidak diasumsikan tersedia tanpa bukti verifikasi fisik.

---

## 1. Ringkasan Status Inventaris

| Kategori | Jumlah Item | Keterangan |
|---|---:|---|
| **Confirmed Available** | 0 | Belum ada bukti fisik/foto/konfirmasi kepemilikan komponen di repositori. |
| **Confirmed Unavailable** | 0 | Belum ada komponen yang dikonfirmasi tidak tersedia atau rusak. |
| **Needs User Confirmation** | 14 | Seluruh komponen utama, pendukung keselamatan, catu daya, dan media demonstrasi memerlukan konfirmasi ketersediaan fisik dari pengguna. |

---

## 2. Daftar Inventaris Komponen

### A. Confirmed Available
*Belum ada komponen yang dapat dikonfirmasi tersedia secara fisik berdasarkan dokumentasi saat ini.*

### B. Confirmed Unavailable
*Belum ada komponen yang dikonfirmasi tidak tersedia.*

### C. Needs User Confirmation

| No | Komponen | Kebutuhan | Alasan Membutuhkan Konfirmasi |
|---|---|---|---|
| 1 | **ESP32 #1 (Sensor Node)** | 1 unit | Perlu konfirmasi ketersediaan fisik, varian board (30-pin atau 38-pin), dan tipe port USB (Micro-USB atau USB-C). |
| 2 | **ESP32 #2 (Alert Node)** | 1 unit | Perlu konfirmasi ketersediaan fisik, varian board (30-pin atau 38-pin), dan tipe port USB (Micro-USB atau USB-C). |
| 3 | **Sensor Ultrasonik HC-SR04** | 1 unit | Perlu konfirmasi ketersediaan fisik dan kondisi operasional sensor (tegangan kerja 5V). |
| 4 | **LED Hijau (5mm)** | 1 unit | Perlu konfirmasi ketersediaan fisik untuk indikator status `AMAN`. |
| 5 | **LED Merah (5mm)** | 1 unit | Perlu konfirmasi ketersediaan fisik untuk indikator status `WASPADA` dan `BAHAYA`. |
| 6 | **Piezo Buzzer** | 1 unit | Perlu konfirmasi ketersediaan fisik serta jenisnya (**Aktif** DC atau **Pasif** PWM) dan kebutuhan arusnya. |
| 7 | **Resistor 1 kΩ (1/4W)** | 1 unit (atau 3 unit jika mengganti 2 kΩ) | Wajib untuk sisi atas voltage divider pin `ECHO` HC-SR04 (5V → 3,33V). |
| 8 | **Resistor 2 kΩ (1/4W)** | 1 unit (atau 2x 1 kΩ seri) | Wajib untuk sisi bawah voltage divider pin `ECHO` HC-SR04 ke `GND`. |
| 9 | **Resistor 220 Ω / 330 Ω (1/4W)** | 2 unit | Wajib sebagai pembatas arus seri untuk LED Hijau dan LED Merah. |
| 10 | **Breadboard (400 / 830 tie-points)** | 2 unit | Diperlukan untuk perakitan terpisah ESP32 #1 dan ESP32 #2 tanpa penyolderan permanen. |
| 11 | **Kabel Jumper (M-M, M-F)** | 1 set (min. 20–30 helai) | Diperlukan untuk koneksi antar-pin ESP32, sensor, voltage divider, LED, dan buzzer. |
| 12 | **Kabel USB Data (Micro-USB / USB-C)** | 2 unit | Wajib mendukung transfer **data** (bukan hanya charging) untuk upload firmware dan serial monitor. |
| 13 | **Catu Daya 5V (Adaptor / Power Bank)** | 1–2 unit (opsional saat demo) | Diperlukan jika demonstrasi dilakukan tanpa terhubung ke port USB laptop. |
| 14 | **Boneka Gajah** | 1 unit | Media demonstrasi objek fisik; perlu konfirmasi ukuran, bahan permukaan, dan kestabilan saat digerakkan. |
