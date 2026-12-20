# Electrical Design and Safety — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20

---

## 1. Tegangan Kerja & Logika

| Komponen | Tegangan Catu (VCC) | Tegangan Logika I/O | Catatan Keselamatan |
|---|---|---|---|
| **ESP32 DevKit** | 5V (via USB atau pin `VIN`) | **3,3V** | Pin GPIO ESP32 **tidak** 5V-tolerant. Tegangan > 3,6V berisiko merusak chip ESP32. |
| **HC-SR04** | **5V** (via pin `VIN`/5V ESP32 atau sumber 5V eksternal) | TRIG: 3,3V (diterima baik)<br>ECHO: **5V** | Sinyal `ECHO` 5V **wajib** diturunkan ke ~3,3V sebelum masuk ke GPIO ESP32. |
| **LED Hijau & Merah** | 3,3V (dari GPIO ESP32) | 3,3V | Wajib menggunakan resistor seri 220Ω–330Ω untuk membatasi arus (~4–6 mA, aman di bawah batas 12–20 mA per GPIO). |
| **Piezo Buzzer** | 3,3V (dari GPIO ESP32) | 3,3V | Gunakan buzzer 3,3V–5V berarus rendah (< 15 mA). Jika buzzer menarik arus > 20 mA, gunakan driver transistor NPN (mis. 2N2222) + resistor basis 1 kΩ. |

---

## 2. Desain Pembagi Tegangan (Voltage Divider) untuk ECHO HC-SR04

Untuk menurunkan sinyal `ECHO` dari **5V** menjadi **≤ 3,33V**:
- **R1 (seri dari ECHO ke GPIO):** `1 kΩ`
- **R2 (dari GPIO ke GND):** `2 kΩ` (atau dua resistor `1 kΩ` dirangkai seri)

Perhitungan:
$$V_{out} = V_{in} \times \frac{R_2}{R_1 + R_2} = 5\text{V} \times \frac{2\text{ k}\Omega}{1\text{ k}\Omega + 2\text{ k}\Omega} = 3,33\text{V}$$

Tegangan 3,33V berada tepat pada batas aman logika HIGH ESP32 (3,3V).

---

## 3. Ground Bersama (Common Ground)

- Seluruh komponen pada **ESP32 #1** (pin `GND` ESP32, `GND` HC-SR04, dan kaki bawah `R2` pembagi tegangan) **wajib** terhubung ke jalur `GND` yang sama.
- Seluruh komponen pada **ESP32 #2** (pin `GND` ESP32, katoda LED Hijau, katoda LED Merah, dan pin `-` Buzzer) **wajib** terhubung ke jalur `GND` yang sama.

---

## 4. Proteksi & Stabilitas Daya

- Gunakan kabel USB data yang baik atau power supply 5V ≥ 1A agar tidak terjadi **Brownout Reset** (`RTCWDT_BROWN_OUT_RESET`) saat Wi-Fi ESP32 aktif memancar.
- **Jangan pernah** menghubungkan pin `5V`/`VIN` langsung ke pin `3V3` atau pin GPIO mana pun.
- Pastikan rangkaian **tidak dalam keadaan menyala** saat memasang atau mengubah kabel jumper.
