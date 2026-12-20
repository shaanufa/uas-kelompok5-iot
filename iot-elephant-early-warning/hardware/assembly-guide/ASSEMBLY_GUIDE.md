# Physical Assembly Guide — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20

---

## Urutan Perakitan dari Nol

1. **Persiapan Komponen:** Siapkan 2x ESP32, 1x HC-SR04, 1x LED Hijau, 1x LED Merah, 1x Piezo Buzzer, resistor (`1kΩ`, `2kΩ` atau 2x `1kΩ`, 2x `220Ω/330Ω`), 2x breadboard, kabel jumper, dan 2x kabel USB data.
2. **Pemeriksaan Komponen:** Pastikan kaki LED tidak terbalik (kaki panjang = anoda `+`, kaki pendek = katoda `-`), dan cek nilai resistor menggunakan kode warna atau multimeter.
3. **Persiapan ESP32 #1 (Sensor Node):** Pasang ESP32 #1 di atas Breadboard 1. Pastikan **tidak** terhubung ke USB/daya.
4. **Pemasangan HC-SR04:** Pasang HC-SR04 pada Breadboard 1 atau dudukan menghadap keluar. Hubungkan `VCC` ke `VIN` (5V) dan `GND` ke `GND` ESP32 #1. Hubungkan `TRIG` ke `GPIO 5`.
5. **Pemasangan Pembagi Tegangan (Voltage Divider):** Hubungkan `ECHO` HC-SR04 ke salah satu kaki `R1 (1kΩ)`. Kaki lain `R1` dihubungkan ke `GPIO 18` ESP32 #1 **dan** ke salah satu kaki `R2 (2kΩ)`. Kaki lain `R2` dihubungkan ke `GND`.
6. **Perakitan ESP32 #2 (Alert Node):** Pasang ESP32 #2 di atas Breadboard 2 (dalam keadaan mati).
7. **Pemasangan LED:**
   - Hubungkan `GPIO 25` → Resistor `220Ω/330Ω` → Anoda (`+`) LED Hijau; Katoda (`-`) → `GND`.
   - Hubungkan `GPIO 26` → Resistor `220Ω/330Ω` → Anoda (`+`) LED Merah; Katoda (`-`) → `GND`.
8. **Pemasangan Buzzer:** Hubungkan pin `+` Piezo Buzzer ke `GPIO 27`, dan pin `-` ke `GND`.
9. **Penyusunan Breadboard:** Rapikan kabel jumper agar tidak ada kabel longgar atau saling bersentuhan (short circuit).
10. **Pengaturan Power Supply:** Siapkan kabel USB data untuk menghubungkan kedua ESP32 ke laptop (untuk upload firmware dan serial monitor).
11. **Pemasangan Sensor pada Boneka Gajah (Area Demonstrasi):** Tempatkan HC-SR04 pada posisi tetap menghadap lurus ke jalur gerak boneka gajah.
12. **Pemeriksaan Wiring:** Lakukan pemeriksaan visual menggunakan **Checklist Sebelum Dinyalakan** di bawah ini.
13. **Pengujian Awal Tanpa MQTT:** Upload sketch uji lokal untuk memastikan HC-SR04 membaca jarak di Serial Monitor, serta LED & buzzer menyala sesuai perintah.
14. **Pengujian Integrasi Kedua ESP32:** Lanjutkan ke Phase 3 & 4 setelah pengujian lokal berhasil.

---

## Checklist Keselamatan Sebelum Perangkat Dinyalakan

- [ ] Tidak ada kabel USB atau power supply yang tercolok selama proses perakitan.
- [ ] Pin `ECHO` HC-SR04 **sudah** melalui pembagi tegangan (`1kΩ` + `2kΩ`) sebelum masuk ke `GPIO 18`.
- [ ] Pin `5V`/`VIN` tidak terhubung langsung ke pin `3V3` atau GPIO mana pun.
- [ ] Kedua LED sudah dilengkapi resistor pembatas arus (`220Ω` atau `330Ω`).
- [ ] `GND` semua komponen pada masing-masing breadboard sudah terhubung menjadi common ground.
- [ ] Tidak ada kaki komponen atau kabel jumper yang bersentuhan dan berpotensi menyebabkan korsleting.
