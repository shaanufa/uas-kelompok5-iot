# Bill of Materials (BOM) — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20  
**Catatan Harga:** Kolom estimasi harga dan tautan sumber belum diisi karena belum dilakukan pengecekan harga pasar daring secara langsung (sesuai aturan: tidak mengarang harga). Silakan isi setelah verifikasi di marketplace/toko komponen lokal.

---

## 1. Komponen Utama (Wajib)

| No | Nama Komponen | Spesifikasi Teknis | Jumlah | Satuan | Fungsi | Status | Estimasi Harga (Rp) | Subtotal (Rp) | Catatan Kompatibilitas |
|---|---|---|---|---|---|---|---|---|---|
| 1 | **ESP32 DevKit V1** | Wi-Fi 802.11 b/g/n, logika GPIO 3,3V, input daya 5V via USB/VIN | 2 | pcs | Unit Input (ESP32 #1) & Unit Output (ESP32 #2) | Wajib | *Belum diverifikasi* | - | Pastikan kedua board menggunakan pinout yang sama (umumnya 30-pin atau 38-pin). |
| 2 | **Sensor Ultrasonik HC-SR04** | Tegangan kerja 5V DC, frekuensi 40 kHz, jarak 2–400 cm, sudut ~15° | 1 | pcs | Mengukur jarak objek simulasi (boneka gajah) | Wajib | *Belum diverifikasi* | - | Pin ECHO menghasilkan sinyal 5V; **wajib** pembagi tegangan ke 3,3V untuk ESP32. |
| 3 | **LED Hijau 5mm** | Tegangan maju ~2,0–2,2V, arus maks ~20 mA | 1 | pcs | Indikator status `AMAN` (> 200 cm) | Wajib | *Belum diverifikasi* | - | Wajib dipasang seri dengan resistor 220Ω–330Ω. |
| 4 | **LED Merah 5mm** | Tegangan maju ~1,8–2,0V, arus maks ~20 mA | 1 | pcs | Indikator status `WASPADA` & `BAHAYA` | Wajib | *Belum diverifikasi* | - | Wajib dipasang seri dengan resistor 220Ω–330Ω. |
| 5 | **Piezo Buzzer** | Tegangan kerja 3,3V–5V DC (Aktif atau Pasif) | 1 | pcs | Peringatan suara pada status `WASPADA` & `BAHAYA` | Wajib | *Belum diverifikasi* | - | Jika arus > 20 mA, gunakan transistor NPN (mis. 2N2222) atau modul buzzer ber-driver. |
| 6 | **Breadboard 830 / 400 Tie-Points** | Solderless breadboard | 2 | pcs | Media perakitan rangkaian ESP32 #1 & #2 | Wajib | *Belum diverifikasi* | - | 1 breadboard per node agar rapi dan mudah diuji. |
| 7 | **Kabel Jumper** | Male-to-Male, Male-to-Female | 1 | set | Menghubungkan pin ESP32, sensor, LED, dan buzzer | Wajib | *Belum diverifikasi* | - | Minimal 20–30 helai berbagai tipe. |
| 8 | **Boneka Gajah** | Boneka fisik (media demonstrasi) | 1 | pcs | Objek simulasi pengganti gajah liar | Wajib | *Belum diverifikasi* | - | Permukaan lunak dapat melemahkan pantulan ultrasonik; perlu diuji jaraknya. |
| 9 | **Kabel Micro-USB / USB-C** | Kabel data + daya (sesuai port ESP32) | 2 | pcs | Upload firmware, serial monitor, dan catu daya 5V | Wajib | *Belum diverifikasi* | - | Pastikan kabel mendukung transfer **data**, bukan hanya charging. |

---

## 2. Komponen Pendukung (Wajib untuk Keselamatan & Opsional)

| No | Nama Komponen | Spesifikasi Teknis | Jumlah | Satuan | Fungsi | Status | Estimasi Harga (Rp) | Subtotal (Rp) | Catatan Kompatibilitas |
|---|---|---|---|---|---|---|---|---|---|
| 10 | **Resistor 1 kΩ** | 1/4 Watt, toleransi 5% atau 1% | 1 | pcs | Bagian atas pembagi tegangan ECHO HC-SR04 | **Wajib** | *Belum diverifikasi* | - | Menurunkan 5V ECHO ke ~3,33V bersama resistor 2 kΩ. |
| 11 | **Resistor 2 kΩ** (atau 2x 1 kΩ seri) | 1/4 Watt, toleransi 5% atau 1% | 1 | pcs | Bagian bawah pembagi tegangan ECHO HC-SR04 ke GND | **Wajib** | *Belum diverifikasi* | - | Jika tidak ada 2 kΩ, gunakan dua resistor 1 kΩ dirangkai seri. |
| 12 | **Resistor 220 Ω / 330 Ω** | 1/4 Watt | 2 | pcs | Pembatas arus LED Hijau dan LED Merah | **Wajib** | *Belum diverifikasi* | - | Melindungi LED dan pin GPIO ESP32 dari arus berlebih. |
| 13 | **Power Supply 5V / Power Bank** | Output 5V DC ≥ 1A | 1–2 | pcs | Catu daya saat demonstrasi tanpa laptop | Opsional | *Belum diverifikasi* | - | Dapat menggunakan port USB laptop saat pengujian awal. |
| 14 | **Dudukan / Bracket HC-SR04** | Akrilik / karton / tripod mini | 1 | pcs | Menjaga posisi sensor tetap stabil dan lurus | Opsional | *Belum diverifikasi* | - | Sangat membantu agar sudut 15° sensor konsisten saat demonstrasi. |
