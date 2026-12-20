# Hardware Architecture Audit

**Tanggal Audit:** 2026-12-20  
**Acuan:** `laporan/Laporan_UAS_IoT_Judul_dan_Ringkasan_Kelompok5_Revisi.docx`

---

## 1. Validasi Arsitektur Sistem

Rancangan revisi pada dokumen akademik **konsisten** dengan arsitektur target:
- **Objek Simulasi**: Boneka gajah (bukan gajah sungguhan). Sensor HC-SR04 hanya mengukur jarak permukaan terdekat (gelombang ultrasonik 40 kHz, sudut ukur ~15°, rentang 2–400 cm) dan **tidak** mengenali jenis objek.
- **ESP32 #1 (Sensor Node / Unit Input)**: Membaca HC-SR04, mengklasifikasikan jarak (`AMAN` > 200 cm, `WASPADA` > 100–200 cm, `BAHAYA` ≤ 100 cm), dan mempublikasikan jarak + status ke broker MQTT.
- **ESP32 #2 (Alert Node / Unit Output)**: Berlangganan topik MQTT, mengendalikan LED (hijau & merah) dan piezo buzzer, serta mengirim notifikasi ke Telegram Bot API saat status `WASPADA` atau `BAHAYA` (dibatasi saat perubahan status untuk mencegah spam).
- **Perubahan dari Rancangan Awal**: Aktuator servo **tidak digunakan** pada rancangan revisi dan digantikan oleh notifikasi Telegram.
- **Sistem Pendukung**: Node-RED menampilkan dasbor monitoring secara langsung dan menyimpan riwayat ke berkas CSV. Website dashboard merupakan monitoring tambahan.

---

## 2. Status Kesiapan Komponen

| Komponen | Status | Catatan Teknis & Keselamatan |
|---|---|---|
| **ESP32 DevKit (x2)** | Ditentukan, belum diverifikasi fisik | Logika GPIO 3,3V. Model/varian board (30-pin vs 38-pin) belum ditentukan. |
| **Sensor Ultrasonik HC-SR04 (x1)** | Ditentukan, belum diverifikasi fisik | Bekerja pada 5V. **KRITIS:** Pin ECHO menghasilkan 5V; wajib menggunakan pembagi tegangan (mis. 1kΩ + 2kΩ) atau level shifter sebelum masuk ke GPIO ESP32 (3,3V). |
| **LED Hijau & Merah** | Ditentukan, belum diverifikasi fisik | Wajib menggunakan resistor pembatas arus (mis. 220Ω–330Ω). |
| **Piezo Buzzer** | Ditentukan, belum diverifikasi fisik | Perlu dipastikan tipe aktif (DC) atau pasif (PWM) serta kebutuhan arus agar aman bagi GPIO ESP32. |
| **Breadboard & Kabel Jumper** | Belum tercantum eksplisit di tabel laporan, wajib untuk perakitan | Diperlukan untuk prototyping dan pembagian jalur VCC/GND bersama. |
| **Power Supply & Kabel USB** | Belum ditentukan spesifikasinya | Perlu sumber 5V stabil (adaptor/power bank/USB) untuk HC-SR04 dan kedua ESP32, serta common ground. |
| **Boneka Gajah** | Ditentukan, konfigurasi belum final | Laporan meminta pengisian konfigurasi final: tinggi sensor, ukuran/bahan boneka (bahan lunak dapat melemahkan pantulan ultrasonik), dan jalur gerak. |

---

## 3. Hal yang Harus Diselesaikan Sebelum Perakitan (Phase 2)

1. Menetapkan **Pin Mapping** resmi untuk ESP32 #1 dan ESP32 #2 (menghindari pin strapping/input-only yang bermasalah).
2. Merancang **Voltage Divider** untuk pin ECHO HC-SR04 (5V → 3,3V).
3. Menyusun **BOM lengkap** dengan spesifikasi, jumlah, dan harga terverifikasi.
4. Membuat **Wiring Diagram** dan **Checklist Keselamatan** sebelum menyalakan rangkaian.
