# Pin Mapping — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20  
**Catatan:** Pemilihan GPIO menghindari pin strapping bermasalah (GPIO 0, 2, 12, 15) dan pin input-only (GPIO 34–39) untuk output.

---

## 1. ESP32 #1 — Sensor Node (Unit Input)

| Pin ESP32 | Komponen | Pin Komponen | Fungsi | Jenis Koneksi | Tegangan | Catatan Keselamatan |
|---|---|---|---|---|---|---|
| `VIN` (5V) | HC-SR04 | `VCC` | Catu daya sensor | Power | 5V DC | Pastikan sumber USB/5V cukup stabil. |
| `GND` | HC-SR04 & R2 | `GND` | Referensi ground | Ground | 0V | Common ground wajib terhubung. |
| `GPIO 5` | HC-SR04 | `TRIG` | Mengirim pulsa trigger 10 µs | Digital Output | 3,3V | Aman; 3,3V terbaca sebagai HIGH oleh HC-SR04. |
| `GPIO 18` | HC-SR04 (via Voltage Divider) | `ECHO` | Membaca durasi pantulan ultrasonik | Digital Input | **3,33V** (dari 5V) | **WAJIB** melalui pembagi tegangan R1=1kΩ, R2=2kΩ. |

---

## 2. ESP32 #2 — Alert Node (Unit Output)

| Pin ESP32 | Komponen | Pin Komponen | Fungsi | Jenis Koneksi | Tegangan | Catatan Keselamatan |
|---|---|---|---|---|---|---|
| `GPIO 25` | LED Hijau (via R 220Ω–330Ω) | Anoda (`+`) | Indikator status `AMAN` | Digital Output | 3,3V | Wajib pasang resistor pembatas arus seri. |
| `GPIO 26` | LED Merah (via R 220Ω–330Ω) | Anoda (`+`) | Indikator status `WASPADA` & `BAHAYA` | Digital Output | 3,3V | Wajib pasang resistor pembatas arus seri. |
| `GPIO 27` | Piezo Buzzer | Positif (`+`) | Peringatan suara (`WASPADA` & `BAHAYA`) | Digital / PWM Output | 3,3V | Jika arus buzzer > 20 mA, gunakan transistor driver. |
| `GND` | LED Hijau, LED Merah, Buzzer | Katoda (`-`) / Negatif (`-`) | Referensi ground | Ground | 0V | Common ground wajib terhubung. |
