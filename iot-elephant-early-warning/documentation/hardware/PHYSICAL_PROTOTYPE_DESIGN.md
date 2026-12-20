# Physical Prototype Design — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20  
**Acuan:** `documentation/audit/HARDWARE_ARCHITECTURE_AUDIT.md`, `hardware/assembly-guide/ASSEMBLY_GUIDE.md`

Dokumen ini mengevaluasi kebutuhan pemasangan fisik prototipe. Ukuran dan bahan boneka gajah serta dimensi komponen fisik yang belum diketahui **tidak diasumsikan** dan ditandai untuk konfirmasi.

---

## 1. Peran Boneka Gajah dalam Prototipe

- Boneka gajah digunakan **murni sebagai media demonstrasi** objek fisik yang bergerak mendekati atau menjauhi area pantauan.
- Sensor HC-SR04 hanya mengukur jarak permukaan terdekat menggunakan gelombang ultrasonik (40 kHz, sudut ukur ~15°) dan **tidak** mengenali bentuk atau jenis objek.

---

## 2. Pertimbangan Posisi & Arah Sensor HC-SR04

- **Posisi Sensor:** HC-SR04 ditempatkan pada posisi statis (misalnya di tepi lintasan/area demonstrasi, menghadap lurus ke jalur gerak boneka gajah), **bukan** ditempel pada boneka yang bergerak jika sensor terhubung ke Node #1 via breadboard.
- **Arah Pengukuran:** Permukaan pemancar/penerima ultrasonik harus menghadap tegak lurus ke arah datangnya boneka gajah agar pantulan gelombang maksimal.
- **Tantangan Bahan Lunak (Perlu Uji Fisik):** Boneka berbahan kain/bulu lunak dapat menyerap sebagian gelombang ultrasonik. Jika pantulan lemah, perlu penyesuaian jarak uji atau penempatan bidang pantul datar kecil pada sisi depan boneka saat demonstrasi.

---

## 3. Penempatan ESP32, LED, dan Buzzer

- **ESP32 #1 (Sensor Node) & Breadboard 1:** Ditempatkan di dekat posisi sensor HC-SR04 agar panjang kabel `TRIG`/`ECHO` tidak berlebihan dan sinyal tetap stabil.
- **ESP32 #2 (Alert Node) & Breadboard 2:** Dapat ditempatkan terpisah (di area "pos pemantauan" demonstrasi) karena komunikasi antarnode menggunakan Wi-Fi & MQTT.
- **Posisi LED & Buzzer:** LED Hijau, LED Merah, dan Piezo Buzzer dipasang pada Breadboard 2 di posisi yang terlihat jelas dan terdengar jelas saat demonstrasi.

---

## 4. Pengaturan Kabel & Akses Pemeliharaan

- **Keamanan Kabel:** Gunakan kabel jumper yang pas (tidak terlalu panjang atau longgar) pada breadboard. Jika HC-SR04 dipasang pada dudukan terpisah, ikat atau rapikan kabel jumper agar tidak mudah tertarik saat boneka digerakkan.
- **Akses Daya & Pemeliharaan:** Pastikan port USB kedua ESP32 menghadap ke sisi luar breadboard agar kabel USB data (untuk upload firmware, serial monitor, atau power bank) mudah dipasang dan dilepas tanpa mengganggu rangkaian jumper.

---

## 5. Hal yang Perlu Dikonfirmasi Terkait Prototipe Fisik

1. Ukuran (tinggi dan lebar) serta bahan permukaan boneka gajah yang akan digunakan.
2. Ketersediaan dudukan/penyangga untuk menahan posisi HC-SR04 tetap lurus dan stabil.
3. Jarak lintasan demonstrasi yang tersedia di ruangan (apakah mencukupi untuk menguji rentang `AMAN` > 200 cm, `WASPADA` 101–200 cm, dan `BAHAYA` ≤ 100 cm).
