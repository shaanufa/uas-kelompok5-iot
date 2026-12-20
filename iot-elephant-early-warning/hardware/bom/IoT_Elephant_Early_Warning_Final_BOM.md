# Final Bill of Materials (BOM) — IoT Elephant Early Warning System

**Versi:** 1.0 (Final Baseline)  
**Tanggal:** 20 Desember 2026  
**Bahasa:** Indonesia  
**Status Dokumen:** Siap Pengadaan (dengan beberapa item *Needs Verification* sebelum perakitan fisik)

---

## 1. Ringkasan Proyek & Arsitektur Sistem

Sistem **IoT Elephant Early Warning** adalah prototipe sistem peringatan dini berbasis IoT untuk mendeteksi jarak objek simulasi (**boneka gajah** / *plush elephant*) menggunakan sensor ultrasonik dan mengirimkan peringatan lokal maupun jarak jauh.

> **Catatan Penting Semantik Sensor:** Sensor HC-SR04 hanya mengukur **jarak** (*distance*), bukan mengenali atau mengklasifikasikan gajah secara visual/AI. Boneka gajah digunakan sebagai objek simulasi fisik.

### Keputusan Perangkat Keras Final
- **Motor Servo:** **DIHAPUS** (*Removed*) — tidak digunakan dan tidak masuk daftar belanja.
- **Indikator Lokal (Node 2):** LED Merah, LED Kuning, LED Hijau, dan Active Buzzer.
- **Notifikasi Jarak Jauh:** Telegram Bot.
- **Komunikasi Antar-Node:** Protokol **MQTT** (melalui MQTT Broker seperti Mosquitto).
- **Monitoring & Pemrosesan:** **Node-RED** & **Node-RED Dashboard**.
- **Objek Simulasi:** Boneka gajah (*plush elephant*) — **belum dibeli**, wajib masuk daftar belanja.

### Arsitektur Sistem
1. **Node 1 — Sensor Node (ESP32 #1):** Membaca jarak dari sensor ultrasonik HC-SR04 dan mempublikasikan data jarak/status melalui MQTT.
2. **MQTT Broker (Mosquitto / terverifikasi):** Menjembatani komunikasi pesan antara Node 1, Node 2, dan Node-RED.
3. **Node 2 — Receiver / Alert Controller (ESP32 #2):** Menerima pesan MQTT dan mengendalikan indikator lokal (LED Hijau, LED Kuning, LED Merah, dan Active Buzzer).
4. **Node-RED & Dashboard:** Memantau telemetri, mencatat log CSV, dan meneruskan notifikasi peringatan ke **Telegram Bot**.

---

## 2. Ringkasan BOM (Total Entri)

| Kategori | Jumlah Entri | Keterangan |
|---|---|---|
| 1. Komponen Elektronik Utama | 7 | Wajib dibeli |
| 2. Resistor dan Komponen Driver | 5 | Wajib dibeli (termasuk cadangan) |
| 3. Kabel, Konektor, dan Catu Daya | 6 | 5 Wajib dibeli, 1 Opsional |
| 4. Boneka Gajah dan Material Perakitan | 8 | Wajib dibeli |
| 5. Peralatan dan Pendukung | 4 | Beli atau Pinjam |
| **Total Entri Fisik** | **30** | **Tidak termasuk 8 item Software/Layanan** |
| 6. Software, Layanan, & Perangkat Pendukung | 8 | Bukan pembelian hardware |

---

## 3. Spesifikasi Komponen Detail

### 3.1 Komponen Elektronik Utama

| No | Nama Komponen | Jumlah | Spesifikasi Rekomendasi | Fungsi dalam Proyek | Node | Catatan Pembelian |
|---|---|---|---|---|---|---|
| 1 | **ESP32 DevKit V1 (ESP-WROOM-32)** | 2 unit | 30-pin, Wi-Fi 802.11 b/g/n, logika GPIO 3,3V, input 5V via USB/VIN | Mikrokontroler utama pengolah sensor & kontroler aktuator | Node 1 & Node 2 | Pastikan **pinout sama** (30-pin) dan header **sudah tersolder** (*pre-soldered*). |
| 2 | **Sensor Ultrasonik HC-SR04** | 1 unit | Tegangan kerja 5V DC, frekuensi 40 kHz, jarak 2–400 cm | Mengukur jarak objek simulasi (boneka gajah) | Node 1 | Pin ECHO 5V **wajib** diturunkan ke 3,3V via pembagi tegangan. |
| 3 | **LED Merah 5 mm** | 1 unit | 5 mm, *forward voltage* ~1,8–2,0V, maks ~20 mA | Indikator status `BAHAYA` | Node 2 | Gunakan resistor seri 220Ω. |
| 4 | **LED Kuning 5 mm** | 1 unit | 5 mm, *forward voltage* ~2,0–2,1V, maks ~20 mA | Indikator status `WASPADA` | Node 2 | **Needs Verification:** Pin GPIO belum ditetapkan di `PIN_MAPPING.md` & `alert_node.ino`. |
| 5 | **LED Hijau 5 mm** | 1 unit | 5 mm, *forward voltage* ~2,0–2,2V, maks ~20 mA | Indikator status `AMAN` | Node 2 | Gunakan resistor seri 220Ω. |
| 6 | **Active Piezo Buzzer 5V** | 1 unit | Active buzzer 5V DC (berbunyi saat diberi tegangan HIGH) | Peringatan suara lokal | Node 2 | Cek arus kerja; jika >20 mA wajib pakai driver transistor NPN. |
| 7 | **Breadboard 830-point** | 2 unit | *Solderless breadboard* 830 titik | Media perakitan rangkaian tanpa solder | Node 1 & Node 2 | 1 breadboard per node agar rangkaian rapi dan mudah diuji. |

### 3.2 Resistor dan Komponen Driver

| No | Nama Komponen | Jumlah Total | Kebutuhan Rangkaian | Cadangan | Fungsi |
|---|---|---|---|---|---|
| 1 | **Resistor 220Ω (1/4W)** | 5 unit | 3 unit (untuk LED Merah, Kuning, Hijau) | 2 unit | Pembatas arus LED agar tidak merusak LED dan GPIO ESP32 (3,3V). |
| 2 | **Resistor 1kΩ (1/4W)** | 5 unit | 1 unit (pembagi tegangan ECHO) + 1 unit (basis transistor jika dipakai) | 3 unit | Bagian atas *voltage divider* 5V→3,33V & resistor basis NPN. |
| 3 | **Resistor 2kΩ (1/4W)** | 2 unit | 1 unit (pembagi tegangan ECHO ke GND) | 1 unit | Bagian bawah *voltage divider* 5V→3,33V. |
| 4 | **Resistor 10kΩ (1/4W)** | 2 unit | 0–1 unit (*pull-down* opsional) | 1–2 unit | Resistor *pull-down* untuk stabilitas sinyal/basis transistor. |
| 5 | **Transistor NPN (2N2222 / S8050)** | 2 unit | 1 unit (driver buzzer jika arus >20 mA) | 1 unit | Saklar elektronik agar GPIO ESP32 tidak terbebani arus buzzer. |

---

## 4. Kabel, Konektor, dan Catu Daya

| No | Item | Jumlah | Spesifikasi & Kompatibilitas | Status | Catatan |
|---|---|---|---|---|---|
| 1 | **Kabel Jumper Male-to-Male** | 1 pack | *Assortment pack* (10–20 cm) | Wajib | Koneksi antar titik pada breadboard & ke pin ESP32. |
| 2 | **Kabel Jumper Male-to-Female** | 1 pack | *Assortment pack* (10–20 cm) | Wajib | Menghubungkan pin HC-SR04/komponen ke breadboard/ESP32. |
| 3 | **Kabel Jumper Female-to-Female** | 1 pack | *Assortment pack* (10–20 cm) | Wajib | Koneksi langsung antar pin header jika diperlukan. |
| 4 | **Kabel Data USB ESP32** | 2 unit | **Needs Verification:** Micro-USB atau USB-C sesuai varian board | Wajib | **Wajib kabel data**, bukan kabel *charging-only*, untuk upload firmware & Serial Monitor. |
| 5 | **Adaptor Daya USB 5V 2A** | 2 unit | Output 5V DC ≥ 2A | Wajib | Catu daya stabil untuk demonstrasi *standalone* tanpa laptop. |
| 6 | **Power Bank** | 1 unit | Output 5V DC ≥ 1A–2A | Opsional | Alternatif portabel saat demo di luar ruangan/tanpa stopkontak. |

**Catatan Sumber Daya:**
- **Saat Pengembangan (Development):** ESP32 disuplai melalui port USB laptop/PC sekaligus untuk upload kode dan debugging Serial Monitor.
- **Saat Demonstrasi Standalone:** ESP32 disuplai melalui Adaptor USB 5V 2A (atau Power Bank opsional).

---

## 5. Boneka Gajah dan Material Perakitan

| No | Item | Jumlah | Spesifikasi | Catatan |
|---|---|---|---|---|
| 1 | **Boneka Gajah (*Plush Elephant*)** | 1 unit | Ukuran rekomendasi ±30–40 cm | **Belum dibeli.** Permukaan kain lunak dapat meredam pantulan ultrasonik; uji jarak efektifnya. |
| 2 | **Kotak Elektronik Plastik (*Enclosure*)** | 2 unit | Disesuaikan dengan dimensi ESP32 + breadboard | Melindungi rangkaian Node 1 & Node 2. |
| 3 | **Velcro** | 1 pack | Perekat lepas-pasang | Memudahkan pemasangan & pelepasan modul. |
| 4 | **Double-Sided Foam Tape** | 1 roll | Perekat busa dua sisi | Menempelkan enclosure/komponen secara rapi. |
| 5 | **Isolasi Listrik (*Electrical Tape*)** | 1 roll | Isolasi PVC | Mengamankan sambungan kabel terbuka. |
| 6 | **Kabel Ties (*Cable Ties*)** | 1 pack | Ukuran kecil-sedang | Merapikan jalur kabel. |
| 7 | **Heat-Shrink Tubing** | 1 pack | *Assorted pack* | Pelindung sambungan kabel. |
| 8 | **Kain Flanel (*Felt Fabric*)** | 1 lembar | Lembaran | Pelapis/penutup estetika agar rapi. |

**Persyaratan Pemasangan (*Mounting Requirements*):**
1. Transduser sensor HC-SR04 **harus menghadap keluar** dan tidak terhalang.
2. **Jangan menutupi** sensor ultrasonik dengan kain boneka atau kapas isian (*stuffing*).
3. Elektronik harus dapat dilepas (*removable*) dan terlindungi di dalam *enclosure*.
4. LED indikator pada Node 2 harus tetap terlihat jelas dari luar.
5. Suara active buzzer tidak boleh teredam oleh *enclosure*.
6. Komponen harus mudah diakses untuk perawatan dan pengujian.
7. **Hindari menjahit permanen** komponen elektronik ke dalam boneka.

---

## 6. Peralatan dan Pendukung (Beli atau Pinjam)

| No | Peralatan | Jumlah | Status | Keterangan |
|---|---|---|---|---|
| 1 | **Multimeter Digital** | 1 unit | **Beli atau Pinjam** | Mengukur tegangan 5V/3,3V, kontinuitas, dan nilai resistor. |
| 2 | **Wire Stripper / Cutter** | 1 set | **Beli atau Pinjam** | Mengupas dan memotong kabel. |
| 3 | **Set Obeng Kecil** | 1 set | **Beli atau Pinjam** | Membuka/mengencangkan sekrup *enclosure*. |
| 4 | **Gunting** | 1 unit | **Beli atau Pinjam** | Memotong kain flanel, isolasi, dan kabel ties. |

> **Catatan Solder:** *Soldering iron* **tidak wajib** jika ESP32 DevKit V1 yang dibeli sudah memiliki pin header tersolder (*pre-soldered*) dan rangkaian dirakit di atas breadboard. Jika nanti diperlukan penyolderan permanen, siapkan solder, timah, dan *flux* secara terpisah.

---

## 7. Software, Layanan, dan Perangkat Pendukung (Non-Pembelian Fisik)

Item berikut adalah perangkat lunak, layanan, atau perangkat yang sudah tersedia, **bukan** komponen belanja fisik:
1. **Arduino IDE** — Lingkungan pengembangan untuk menulis & mengunggah firmware ESP32.
2. **MQTT Broker (Mosquitto)** — Broker pesan untuk komunikasi antar-node.
3. **Node-RED** — Platform alur kerja IoT untuk pemrosesan & logging CSV.
4. **Node-RED Dashboard** — Antarmuka pemantauan visual.
5. **Telegram Bot** — Layanan notifikasi peringatan jarak jauh.
6. **GitHub Repository** — Penyimpanan kode sumber & dokumentasi proyek.
7. **Laptop / PC** — Perangkat untuk pemrograman, menjalankan Node-RED/Broker, dan monitoring.
8. **Koneksi Wi-Fi / Internet** — Jaringan komunikasi untuk ESP32, MQTT, dan Telegram API.

---

## 8. Verifikasi Kelistrikan & Catatan Keselamatan

1. **Tegangan Kerja HC-SR04 (5V):** HC-SR04 beroperasi normal pada 5V DC (pin `VIN` ESP32).
2. **Proteksi Pin ECHO (5V ke 3,3V):** Output `ECHO` HC-SR04 bernilai ~5V dan **tidak boleh** dihubungkan langsung ke GPIO ESP32 (3,3V).
3. **Rangkaian Pembagi Tegangan (*Voltage Divider*):** Menggunakan **R1 = 1kΩ** (dari `ECHO` ke `GPIO 18`) dan **R2 = 2kΩ** (dari `GPIO 18` ke `GND`), menghasilkan tegangan aman `5V × (2 / (1+2)) = 3,33V`.
4. **Arus Buzzer & Driver NPN:** Buzzer tidak boleh disuplai langsung dari GPIO ESP32 jika arusnya melebihi batas aman GPIO (~20 mA). Gunakan **transistor NPN (2N2222 / S8050)** + resistor basis 1kΩ jika arus buzzer > 20 mA (**Needs Verification** pada datasheet/pengukuran buzzer yang dibeli).
5. **Common Ground (GND):** Semua `GND` (ESP32, HC-SR04, pembagi tegangan, LED, buzzer/transistor, dan catu daya) **wajib terhubung bersama**.
6. **Pinout Transistor:** Jangan mengasumsikan urutan kaki (*Emitter-Base-Collector*) 2N2222 dan S8050 identik di semua pabrikan; selalu cek *datasheet* atau ukur dengan multimeter.
7. **Verifikasi Pin GPIO Aktual:**
   - **Node 1 (`sensor_node.ino` & `PIN_MAPPING.md`):** `TRIG = GPIO 5`, `ECHO = GPIO 18`.
   - **Node 2 (`alert_node.ino` & `PIN_MAPPING.md`):** `LED Hijau = GPIO 25`, `LED Merah = GPIO 26`, `Buzzer = GPIO 27`.
   - **LED Kuning:** **Needs Verification** — belum ditetapkan di `PIN_MAPPING.md` maupun `alert_node.ino`.
8. **Konektor USB:** **Needs Verification** — pastikan tipe port USB pada ESP32 DevKit V1 yang dibeli (Micro-USB atau USB-C) sebelum membeli kabel data.

---

## 9. Daftar Periksa Belanja Final (*Final Shopping Checklist*)

### A. Wajib Dibeli (*Wajib*)
- [ ] ESP32 DevKit V1 (30-pin, pre-soldered) — 2 unit
- [ ] Sensor Ultrasonik HC-SR04 — 1 unit
- [ ] LED Merah 5 mm — 1 unit
- [ ] LED Kuning 5 mm — 1 unit
- [ ] LED Hijau 5 mm — 1 unit
- [ ] Active Piezo Buzzer 5V — 1 unit
- [ ] Breadboard 830-point — 2 unit
- [ ] Resistor 220Ω (1/4W) — 5 unit
- [ ] Resistor 1kΩ (1/4W) — 5 unit
- [ ] Resistor 2kΩ (1/4W) — 2 unit
- [ ] Resistor 10kΩ (1/4W) — 2 unit
- [ ] Transistor NPN 2N2222 / S8050 — 2 unit
- [ ] Kabel Jumper Male-to-Male — 1 pack
- [ ] Kabel Jumper Male-to-Female — 1 pack
- [ ] Kabel Jumper Female-to-Female — 1 pack
- [ ] Kabel Data USB (Micro-USB / USB-C sesuai board) — 2 unit
- [ ] Adaptor Daya USB 5V 2A — 2 unit
- [ ] Boneka Gajah (*Plush Elephant*, ±30–40 cm) — 1 unit
- [ ] Kotak Elektronik Plastik (*Enclosure*) — 2 unit
- [ ] Velcro — 1 pack
- [ ] Double-Sided Foam Tape — 1 roll
- [ ] Isolasi Listrik — 1 roll
- [ ] Kabel Ties — 1 pack
- [ ] Heat-Shrink Tubing — 1 pack
- [ ] Kain Flanel — 1 lembar

### B. Wajib Tersedia / Bisa Dipinjam
- [ ] Multimeter Digital — 1 unit
- [ ] Wire Stripper / Cutter — 1 set
- [ ] Set Obeng Kecil — 1 set
- [ ] Gunting — 1 unit

### C. Opsional
- [ ] Power Bank (5V ≥ 1A–2A) — 1 unit

### D. Software / Layanan (Non-Pembelian)
- [ ] Arduino IDE, MQTT Broker (Mosquitto), Node-RED & Dashboard, Telegram Bot, GitHub Repo, Laptop/PC, Wi-Fi/Internet.

---

## 10. Referensi & Catatan Verifikasi
- `hardware/wiring/PIN_MAPPING.md`
- `hardware/wiring/ELECTRICAL_DESIGN_AND_SAFETY.md`
- `firmware/sensor-node/sensor_node.ino`
- `firmware/alert-node/alert_node.ino`
- `communication/mqtt/MQTT_SPEC.md`
