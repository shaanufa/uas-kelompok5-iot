# Evaluasi Deployment — Railway vs Alternatif

**Tanggal:** 2026-12-20

---

## 1. Evaluasi Kebutuhan Proyek

| Komponen | Kebutuhan Hosting | Keterangan |
|---|---|---|
| **Website Dashboard** | Static HTML/CSS/JS | Dapat dijalankan lokal atau di-host gratis (GitHub Pages, Vercel, Railway). |
| **Node-RED & CSV** | Runtime Node.js + Persistent Storage | Disarankan dijalankan **lokal** saat demonstrasi agar file CSV mudah diakses langsung. |
| **MQTT Broker** | TCP Port 1883 & WSS Port 8884 | Railway **tidak** menyediakan MQTT broker bawaan; harus memakai broker eksternal (HiveMQ / EMQX Cloud) atau container Mosquitto dengan TCP proxy. |

## 2. Kesimpulan

- **Untuk Demonstrasi UAS:** Menjalankan Node-RED secara lokal + menggunakan HiveMQ Public Broker + membuka Website Dashboard secara lokal/static adalah opsi **paling stabil dan gratis**.
- **Railway:** Cocok jika ingin menghosting Node-RED atau website secara daring, namun memerlukan volume persisten untuk CSV dan tidak menggantikan fungsi broker MQTT tanpa konfigurasi tambahan.
