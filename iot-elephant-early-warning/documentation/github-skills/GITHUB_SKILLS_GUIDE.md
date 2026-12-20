# Panduan GitHub Agent Skills untuk Sistem Peringatan Dini Gajah Berbasis IoT

## 1. Pendahuluan

Dokumen ini merupakan panduan resmi penggunaan **GitHub Agent Skills** pada proyek **IoT Elephant Early Warning System**. Agent Skills adalah paket instruksi modular berbasis standar terbuka (`SKILL.md`) yang memberikan kemampuan spesifik kepada coding agent (seperti GitHub Copilot, VS Code Agent, Claude Code, dan agent kompatibel lainnya) tanpa perlu menulis ulang prompt yang panjang setiap kali bekerja.

### Tujuan Penggunaan GitHub Skills
1. **Standardisasi Pengembangan:** Menjaga konsistensi arsitektur firmware ESP32, komunikasi MQTT, dashboard frontend, dan alur kerja Git.
2. **Pencegahan Kesalahan Kritis:** Menghindari bug umum pada sistem embedded (seperti *reconnect storm* Wi-Fi, *blocking delay* yang memicu *watchdog reset*, atau kesalahan pinout GPIO).
3. **Efisiensi Kolaborasi:** Mempercepat onboarding developer dan memastikan dokumentasi teknis selalu rapi.

---

## 2. Metodologi Pencarian dan Evaluasi

Pemilihan skills dilakukan melalui tahapan berikut:
1. **Identifikasi Kebutuhan Proyek:** Pemetaan domain proyek meliputi *Hardware & Embedded* (ESP32), *IoT Communication* (MQTT, Wi-Fi), *Monitoring & Integration* (Telegram Bot, Frontend Dashboard), serta *Engineering Support* (Debugging, Deployment Railway, Git, Dokumentasi).
2. **Riset Repository Publik:** Penelusuran pada repository terpercaya:
   - `https://github.com/anthropics/skills` (Lisensi: Apache-2.0 / Custom)
   - `https://github.com/github/awesome-copilot` (Lisensi: MIT)
   - `https://github.com/obra/superpowers` (Lisensi: MIT)
   - `https://github.com/alexex1993/mcu-skills` (Lisensi: MIT)
   - `https://github.com/Mindrally/skills`
3. **Verifikasi Kualitas:** Setiap kandidat `SKILL.md` diperiksa metadata YAML (`name`, `description`), kejelasan instruksi, kompatibilitas dengan standar Agent Skills, lisensi, dan relevansi terhadap proyek IoT.
4. **Audit Skills Eksisting:** Delapan skill yang sudah ada di `.github/skills/` diaudit untuk menentukan apakah dipertahankan, diperbaiki, atau dilengkapi dengan skill publik baru.

---

## 3. Daftar Repository Sumber

| Repository | URL | Lisensi | Fokus Utama |
|---|---|---|---|
| **anthropics/skills** | https://github.com/anthropics/skills | Apache-2.0 / LICENSE.txt | Frontend design, dokumen, dan template Agent Skills |
| **github/awesome-copilot** | https://github.com/github/awesome-copilot | MIT | Koleksi resmi skill komunitas GitHub Copilot (`git-commit`, `create-readme`, `documentation-writer`) |
| **obra/superpowers** | https://github.com/obra/superpowers | MIT | Metodologi engineering & debugging (`systematic-debugging`) |
| **alexex1993/mcu-skills** | https://github.com/alexex1993/mcu-skills | MIT | Pengembangan mikrokontroler ESP32, pinout, dan hardware (`esp32-wroom-30pin`) |
| **Mindrally/skills** | https://github.com/Mindrally/skills | Tercantum di metadata | Pengembangan protokol MQTT (`mqtt-development`) |

---

## 4. Hasil Audit dan Daftar Skills Terpilih

Total terdapat **11 skills** di direktori `.github/skills/` (8 skill eksisting yang dipertahankan + 3 skill baru hasil riset GitHub):

### A. Hardware & Embedded
1. **`esp32-wroom-30pin`** *(Baru - dari `alexex1993/mcu-skills`, MIT)*: Panduan pinout, batasan GPIO, ADC/PWM, dan keselamatan hardware untuk board ESP32-WROOM 30-pin.
2. **`esp32-debugging`** *(Dipertahankan, MIT)*: Dekode *Guru Meditation Error*, analisis *backtrace* dengan `addr2line`, konfigurasi `esp32_exception_decoder`, dan penanganan *watchdog/brownout*.
3. **`systematic-debugging`** *(Baru - dari `obra/superpowers`, MIT)*: Metodologi 4 fase untuk investigasi *root cause* pada sistem multi-komponen sebelum melakukan perbaikan kode.

### B. IoT Communication
4. **`esp32-wifi-reliability`** *(Dipertahankan, MIT)*: Praktik terbaik menjaga koneksi Wi-Fi ESP32 tetap stabil di lapangan (*reconnect backoff*, `WiFi.persistent(false)`, *power save*, dan analisis RSSI).
5. **`mqtt-development`** *(Dipertahankan - dari `Mindrally/skills`)*: Desain topik hierarkis, pemilihan QoS (0/1/2), *clean/persistent sessions*, dan *keep-alive* untuk telemetri IoT.

### C. Monitoring & Integration
6. **`telegram-bot-builder`** *(Dipertahankan)*: Panduan membangun bot Telegram untuk notifikasi peringatan dini (webhook/polling, inline keyboard, keamanan token). *Catatan perbaikan: penyesuaian `name` pada frontmatter agar menggunakan format kebab-case dan penambahan atribut sumber.*
7. **`frontend-design`** *(Dipertahankan - dari `anthropics/skills`)*: Panduan desain UI/UX dashboard monitoring yang intentional, tipografi, dan tata letak visual.

### D. Engineering Support
8. **`use-railway`** *(Dipertahankan)*: Operasional infrastruktur Railway untuk deployment layanan backend/broker/dashboard, manajemen environment variables, dan log.
9. **`git-commit`** *(Dipertahankan - dari `github/awesome-copilot`, MIT)*: Pembuatan pesan commit sesuai standar *Conventional Commits 1.0.0*.
10. **`create-readme`** *(Dipertahankan - dari `github/awesome-copilot`, MIT)*: Pembuatan `README.md` proyek yang terstruktur dan informatif.
11. **`documentation-writer`** *(Baru - dari `github/awesome-copilot`, MIT)*: Penulisan dokumentasi teknis menggunakan kerangka kerja **Diátaxis** (*Tutorials, How-to Guides, Reference, Explanation*).

---

## 5. Struktur Direktori `.github/skills/`

```text
.github/
└── skills/
    ├── create-readme/
    │   └── SKILL.md
    ├── documentation-writer/
    │   └── SKILL.md
    ├── esp32-debugging/
    │   └── SKILL.md
    ├── esp32-wifi-reliability/
    │   └── SKILL.md
    ├── esp32-wroom-30pin/
    │   └── SKILL.md
    ├── frontend-design/
    │   └── SKILL.md
    ├── git-commit/
    │   └── SKILL.md
    ├── mqtt-development/
    │   └── SKILL.md
    ├── systematic-debugging/
    │   └── SKILL.md
    ├── telegram-bot-builder/
    │   └── SKILL.md
    └── use-railway/
        └── SKILL.md
```

---

## 6. Panduan Instalasi dan Penggunaan

### Instalasi
Skills sudah terpasang secara lokal di dalam repository pada folder `.github/skills/`. Untuk menambahkan skill lain dari GitHub di masa depan menggunakan GitHub CLI (v2.90.0+):
```bash
gh skills install github/awesome-copilot <skill-name>
```

### Cara Penggunaan
1. **VS Code & GitHub Copilot:** Pastikan pengaturan Agent Skills aktif. Saat Anda membuka chat Copilot dalam mode Agent dan menyebutkan topik terkait (misalnya *"ESP32 Wi-Fi sering putus"* atau *"buat commit"*), Copilot akan otomatis memuat `SKILL.md` yang relevan.
2. **Coding Agent Kompatibel (Claude Code / Antigravity):** Agent akan membaca direktori `.github/skills/` secara otomatis sesuai konteks tugas yang diberikan.

---

## 7. Aturan Pemeliharaan, Lisensi, dan Atribusi

- **Lisensi:** Seluruh skill publik yang diintegrasikan tetap mempertahankan lisensi aslinya (mayoritas **MIT License**).
- **Atribusi:** Setiap skill yang berasal dari repository publik wajib mencantumkan sumber repository asal dan lisensinya.
- **Pemeliharaan:** Lakukan sinkronisasi berkala jika terdapat pembaruan pada repository sumber, dan hindari duplikasi instruksi antar skill.

---

## 8. Rekomendasi Penggunaan untuk Proyek IoT

1. Gunakan **`esp32-wroom-30pin`** sebelum merangkai sensor getar/PIR/ultrasonik ke pin GPIO ESP32.
2. Kombinasikan **`esp32-wifi-reliability`** dan **`mqtt-development`** saat mengimplementasikan pengiriman data telemetri deteksi gajah ke broker.
3. Gunakan **`systematic-debugging`** bersama **`esp32-debugging`** ketika terjadi crash atau kegagalan komunikasi antar node.
4. Gunakan **`documentation-writer`** untuk menyusun panduan pengguna dan referensi API sistem.
