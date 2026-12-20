# ESP32 Pin Mapping Proposal — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20  
**Acuan:** `hardware/wiring/PIN_MAPPING.md`, `firmware/sensor-node/sensor_node.ino`, `firmware/alert-node/alert_node.ino`

> [!NOTE]
> **Status Konfirmasi Model Board:** Varian fisik board ESP32 (30-pin atau 38-pin) **belum dikonfirmasi**. Pin mapping di bawah ini menggunakan nomor GPIO yang sudah terdefinisi di firmware dan tersedia pada kedua varian umum ESP32 DevKit, serta menghindari pin strapping bermasalah (`GPIO 0, 2, 12, 15`) dan pin input-only (`GPIO 34–39`) untuk output.

---

## 1. ESP32 #1 — Sensor Node (Unit Input)

| Komponen | Pin Komponen | GPIO ESP32 | Fungsi | Alasan Pemilihan | Catatan Keselamatan |
|---|---|---|---|---|---|
| **HC-SR04** | `VCC` | `VIN` (5V) | Catu daya sensor 5V | HC-SR04 membutuhkan suplai 5V DC agar bekerja stabil. | Jangan hubungkan ke `3V3`. Pastikan sumber USB/5V stabil. |
| **HC-SR04 & R2** | `GND` | `GND` | Referensi ground | Diperlukan sebagai common ground sensor dan pembagi tegangan. | Wajib terhubung sebelum rangkaian dinyalakan. |
| **HC-SR04** | `TRIG` | `GPIO 5` | Output pulsa trigger 10 µs | Pin I/O umum yang aman dan sudah sesuai dengan `sensor_node.ino`. | Output 3,3V ESP32 terbaca valid sebagai HIGH oleh HC-SR04. |
| **HC-SR04** | `ECHO` | `GPIO 18` | Input durasi pantulan | Pin I/O umum yang aman, mendukung `pulseIn()`, sesuai `sensor_node.ino`. | **WAJIB** melalui voltage divider ($R_1=1\text{ k}\Omega$, $R_2=2\text{ k}\Omega$) agar 5V turun ke 3,33V. |

---

## 2. ESP32 #2 — Alert Node (Unit Output)

| Komponen | Pin Komponen | GPIO ESP32 | Fungsi | Alasan Pemilihan | Catatan Keselamatan |
|---|---|---|---|---|---|
| **LED Hijau** | Anoda (`+`) | `GPIO 25` | Indikator status `AMAN` | Pin output aman (bukan strapping/input-only), sesuai `alert_node.ino`. | **WAJIB** pasang resistor seri 220Ω–330Ω sebelum ke LED. |
| **LED Merah** | Anoda (`+`) | `GPIO 26` | Indikator `WASPADA` & `BAHAYA` | Pin output aman, berdekatan dengan `GPIO 25` untuk kerapian breadboard. | **WAJIB** pasang resistor seri 220Ω–330Ω sebelum ke LED. |
| **Piezo Buzzer** | Positif (`+`) | `GPIO 27` | Peringatan suara (`WASPADA`/`BAHAYA`) | Pin output aman dan mendukung PWM/digital, sesuai `alert_node.ino`. | Jika arus buzzer > 20 mA, wajib gunakan transistor driver NPN. |
| **LED & Buzzer** | Katoda (`-`) / Negatif (`-`) | `GND` | Referensi ground | Common ground seluruh aktuator indikator pada Node #2. | Pastikan polaritas LED dan buzzer tidak terbalik. |
