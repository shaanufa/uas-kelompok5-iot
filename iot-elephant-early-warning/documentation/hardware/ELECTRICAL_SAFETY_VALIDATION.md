# Electrical Safety Validation — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20  
**Acuan:** `hardware/wiring/ELECTRICAL_DESIGN_AND_SAFETY.md`, `firmware/sensor-node/sensor_node.ino`, `firmware/alert-node/alert_node.ino`

Dokumen ini memvalidasi seluruh aspek keselamatan kelistrikan sebelum perakitan fisik dilakukan.

---

## 1. Tegangan Kerja & Kesesuaian Level Logika

| Komponen | Tegangan Catu (VCC) | Level Logika I/O | Status Keselamatan |
|---|---|---|---|
| **ESP32 DevKit (x2)** | 5V (via USB atau pin `VIN`) | **3,3V** | **KRITIS:** GPIO ESP32 **tidak** 5V-tolerant. Tegangan > 3,6V pada GPIO berisiko merusak pin atau chip ESP32 secara permanen. |
| **HC-SR04** | **5V DC** | `TRIG`: menerima 3,3V sebagai HIGH<br>`ECHO`: mengeluarkan **5V** | **BAHAYA JIKA LANGSUNG:** Pin `ECHO` 5V **dilarang** dihubungkan langsung ke GPIO ESP32. Wajib diturunkan ke ≤ 3,3V. |
| **LED Hijau & Merah** | 3,3V (dari GPIO ESP32) | 3,3V | Aman jika dipasang seri dengan resistor pembatas arus 220Ω–330Ω. |
| **Piezo Buzzer** | 3,3V–5V DC | 3,3V | Aman jika arus < 15–20 mA. Jika lebih besar, wajib menggunakan transistor driver NPN. |

---

## 2. Validasi Pin `ECHO` HC-SR04 (Voltage Divider)

- **Masalah:** HC-SR04 bekerja pada 5V dan menghasilkan sinyal logika HIGH sebesar **5V** pada pin `ECHO`.
- **Solusi Wajib:** Gunakan rangkaian pembagi tegangan (voltage divider) atau logic level shifter sebelum sinyal masuk ke `GPIO 18` ESP32 #1:
  - $R_1 = 1\text{ k}\Omega$ (seri antara pin `ECHO` HC-SR04 dan `GPIO 18`)
  - $R_2 = 2\text{ k}\Omega$ (atau dua resistor $1\text{ k}\Omega$ seri antara `GPIO 18` dan `GND`)
- **Perhitungan:**
  $$V_{out} = 5\text{V} \times \frac{2\text{ k}\Omega}{1\text{ k}\Omega + 2\text{ k}\Omega} = 3,33\text{V}$$
- **Kesimpulan:** Tegangan 3,33V aman untuk logika input 3,3V ESP32.

---

## 3. Kebutuhan Resistor LED

- Menghubungkan LED langsung ke GPIO ESP32 tanpa resistor dapat menarik arus berlebih dan merusak GPIO.
- Dengan resistor **220 Ω** atau **330 Ω** pada tegangan 3,3V (tegangan maju LED ~2,0V):
  $$I_{LED} \approx \frac{3,3\text{V} - 2,0\text{V}}{220\text{ }\Omega} \approx 5,9\text{ mA}$$
- Arus ~4–6 mA berada jauh di bawah batas aman arus per pin GPIO ESP32.

---

## 4. Jenis Buzzer (Aktif vs Pasif) & Batas Arus

- **Status:** Jenis buzzer yang dimiliki pengguna (**Aktif** atau **Pasif**) belum dikonfirmasi.
- **Risiko:** Jika buzzer menarik arus > 20 mA langsung dari `GPIO 27`, pin GPIO dapat mengalami overload atau rusak.
- **Rekomendasi:**
  - Pastikan buzzer berarus rendah (< 15 mA) jika dihubungkan langsung ke `GPIO 27`.
  - Jika menggunakan buzzer berarus tinggi atau modul 5V, gunakan driver transistor NPN (mis. 2N2222) + resistor basis $1\text{ k}\Omega$.
  - Pastikan firmware `alert_node.ino` sesuai dengan tipe buzzer (sinyal DC `digitalWrite` untuk buzzer aktif, atau PWM `tone()`/`ledcWrite()` untuk buzzer pasif).

---

## 5. Common Ground, Catu Daya & Risiko Kerusakan

1. **Common Ground (Wajib):**
   - Pada ESP32 #1: `GND` ESP32, `GND` HC-SR04, dan kaki bawah $R_2$ voltage divider wajib terhubung ke satu jalur `GND` yang sama.
   - Pada ESP32 #2: `GND` ESP32, katoda (`-`) kedua LED, dan pin `-` buzzer wajib terhubung ke satu jalur `GND` yang sama.
2. **Stabilitas Catu Daya & Arus:**
   - ESP32 membutuhkan arus puncak yang cukup tinggi saat Wi-Fi aktif memancar. Gunakan kabel USB data berkualitas baik atau adaptor/power bank 5V minimal **1A** untuk mencegah *Brownout Reset*.
3. **Larangan Keras:**
   - Jangan pernah menghubungkan pin `5V`/`VIN` ke pin `3V3` atau pin GPIO mana pun.
   - Jangan memasang atau mencabut kabel jumper saat rangkaian dalam keadaan menyala.
