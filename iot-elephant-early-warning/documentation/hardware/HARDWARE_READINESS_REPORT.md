# Hardware Readiness Report — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20  
**Status Keseluruhan:** **BELUM SIAP DIRAKIT (Menunggu Konfirmasi Ketersediaan Fisik & Spesifikasi Komponen)**

---

## 1. Ringkasan Audit Kesiapan

- **Desain & Firmware:** Rancangan arsitektur, pin mapping (`GPIO 5, 18` pada Node #1; `GPIO 25, 26, 27` pada Node #2), dan desain keselamatan kelistrikan (voltage divider `1kΩ + 2kΩ`, resistor LED `220Ω–330Ω`) sudah konsisten dengan firmware `sensor_node.ino` dan `alert_node.ino`.
- **Kesiapan Fisik:** Belum ada komponen yang dikonfirmasi tersedia secara fisik (*Confirmed Available = 0*). Perakitan fisik **tidak dapat dimulai** sebelum komponen wajib tersedia dan spesifikasi yang belum pasti dikonfirmasi.

---

## 2. Komponen Wajib Tersedia Sebelum Perakitan Dimulai

1. **2x ESP32 DevKit** (Varian 30-pin atau 38-pin)
2. **1x Sensor Ultrasonik HC-SR04**
3. **1x LED Hijau** & **1x LED Merah**
4. **1x Piezo Buzzer**
5. **Resistor Wajib:**
   - **1x Resistor 1 kΩ** + **1x Resistor 2 kΩ** (atau total **3x Resistor 1 kΩ**) untuk voltage divider `ECHO` HC-SR04.
   - **2x Resistor 220 Ω / 330 Ω** untuk pembatas arus LED.
6. **2x Breadboard** & **1 set Kabel Jumper** (Male-to-Male & Male-to-Female).
7. **2x Kabel USB Data** (sesuai port ESP32, wajib mendukung transfer data).
8. **1x Boneka Gajah** sebagai media demonstrasi.

---

## 3. Daftar Pertanyaan untuk Konfirmasi Pengguna

1. **Ketersediaan Komponen:** Komponen mana saja dari daftar BOM di atas yang sudah Anda miliki secara fisik saat ini, dan mana yang belum ada?
2. **Model Board ESP32:** Apakah kedua ESP32 Anda menggunakan varian **30-pin** atau **38-pin**, dan apa tipe port USB-nya (**Micro-USB** atau **USB-C**)?
3. **Jenis Piezo Buzzer:** Apakah buzzer yang Anda miliki bertipe **Aktif** (bunyi langsung saat diberi DC) atau **Pasif** (butuh sinyal PWM/nada)?
4. **Ketersediaan Resistor:** Apakah Anda memiliki resistor **1 kΩ**, **2 kΩ**, dan **220 Ω / 330 Ω** untuk proteksi `ECHO` HC-SR04 dan LED?
5. **Boneka Gajah & Area Uji:** Berapa perkiraan ukuran boneka gajah, apa bahan permukaannya, dan apakah tersedia ruang uji sepanjang > 200 cm untuk menguji status `AMAN`?
