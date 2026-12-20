# MQTT Architecture & Data Contract

**Tanggal:** 2026-12-20

---

## 1. Konfigurasi Broker

- **Broker Default (Publik untuk Prototipe):** `broker.hivemq.com` (Port `1883`, TCP tanpa TLS).
- **Catatan Keamanan:** Komunikasi MQTT 3.1.1 standar ini **tidak terenkripsi** (tanpa TLS). Jangan mengirim data sensitif atau kredensial melalui payload MQTT.

---

## 2. Struktur Topik

- **Topik Telemetri & Status:** `uas/kelompok5/elephant-ews/telemetry`
- **QoS:** `1` (atau `0` pada `PubSubClient` ESP32; disarankan `1` untuk Node-RED subscriber).
- **Retained Message:** `false` (agar data lama/kedaluwarsa tidak langsung memicu alarm saat ESP32 #2 baru menyala).

---

## 3. Kontrak Payload JSON

```json
{
  "device_id": "esp32-sensor-01",
  "distance_cm": 145.5,
  "status": "WASPADA",
  "uptime_ms": 125400
}
```

### Aturan Status
| Status | Kondisi Jarak | Keterangan |
|---|---|---|
| `AMAN` | `distance_cm > 200.0` | Objek di luar zona peringatan |
| `WASPADA` | `100.0 < distance_cm <= 200.0` | Objek memasuki zona waspada |
| `BAHAYA` | `2.0 <= distance_cm <= 100.0` | Objek berada pada jarak bahaya |
| `INVALID` | `pulseIn == 0` atau di luar `2.0–400.0` | Sensor timeout / pantulan lemah; tidak memicu alarm |
