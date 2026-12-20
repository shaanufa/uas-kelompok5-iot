# Bill of Materials (BOM) — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20  
**Acuan:** `hardware/bom/BOM.md`, `documentation/audit/HARDWARE_ARCHITECTURE_AUDIT.md`

Tabel berikut memvalidasi seluruh kebutuhan komponen untuk membangun prototipe fisik sistem peringatan dini gajah liar. Komponen tanpa alasan teknis tidak disertakan (termasuk servo yang sudah dihapus pada rancangan revisi).

---

## Tabel Bill of Materials (BOM)

| Komponen | Spesifikasi/Model | Jumlah | Fungsi | Status | Catatan |
|---|---|---:|---|---|---|
| **ESP32 DevKit** | ESP32-WROOM-32 (30-pin atau 38-pin), logika 3,3V, input 5V | 2 | Mikrokontroler Sensor Node (#1) & Alert Node (#2) | Needs User Confirmation | Varian pinout (30/38-pin) & port USB perlu dikonfirmasi. |
| **Sensor Ultrasonik** | HC-SR04 (5V DC, 40 kHz, jarak 2–400 cm) | 1 | Mengukur jarak objek simulasi | Needs User Confirmation | Pin `ECHO` 5V wajib diturunkan ke 3,3V sebelum masuk GPIO. |
| **LED Hijau** | LED 5mm standar (~2,0–2,2V, maks 20 mA) | 1 | Indikator status `AMAN` (> 200 cm) | Needs User Confirmation | Wajib dipasang seri dengan resistor 220Ω–330Ω. |
| **LED Merah** | LED 5mm standar (~1,8–2,0V, maks 20 mA) | 1 | Indikator status `WASPADA` & `BAHAYA` | Needs User Confirmation | Wajib dipasang seri dengan resistor 220Ω–330Ω. |
| **Piezo Buzzer** | Buzzer 3,3V–5V DC (Aktif atau Pasif) | 1 | Peringatan suara pada `WASPADA` & `BAHAYA` | Needs User Confirmation | Perlu konfirmasi tipe (Aktif/Pasif). Jika arus > 20 mA, butuh driver transistor. |
| **Resistor 1 kΩ** | 1/4 Watt, toleransi 1% atau 5% | 1 | Bagian atas voltage divider `ECHO` HC-SR04 | Needs User Confirmation | Wajib untuk keselamatan GPIO 18 ESP32 #1. |
| **Resistor 2 kΩ** | 1/4 Watt (atau 2x 1 kΩ dirangkai seri) | 1 | Bagian bawah voltage divider `ECHO` ke `GND` | Needs User Confirmation | Menghasilkan ~3,33V dari sinyal 5V `ECHO`. |
| **Resistor 220 Ω / 330 Ω** | 1/4 Watt, toleransi 1% atau 5% | 2 | Pembatas arus LED Hijau & LED Merah | Needs User Confirmation | Melindungi LED dan pin GPIO ESP32 #2. |
| **Breadboard** | Solderless breadboard 400 atau 830 tie-points | 2 | Media perakitan ESP32 #1 dan ESP32 #2 | Needs User Confirmation | 1 breadboard per node agar jalur VCC/GND rapi. |
| **Kabel Jumper** | Male-to-Male & Male-to-Female | 1 set | Koneksi antar-komponen di breadboard | Needs User Confirmation | Minimal 20–30 helai berbagai panjang. |
| **Kabel USB Data** | Micro-USB atau USB-C (sesuai board ESP32) | 2 | Upload firmware, serial monitor, catu daya 5V | Needs User Confirmation | Wajib mendukung transfer **data**, bukan kabel charger saja. |
| **Power Supply 5V** | Adaptor 5V / Power Bank (≥ 1A) | 1–2 | Catu daya saat demo tanpa laptop | Needs User Confirmation | Opsional jika pengujian awal menggunakan USB laptop. |
| **Boneka Gajah** | Boneka fisik (ukuran & bahan belum final) | 1 | Media demonstrasi objek simulasi | Needs User Confirmation | Bukan objek yang dikenali; bahan lunak perlu diuji pantulannya. |
