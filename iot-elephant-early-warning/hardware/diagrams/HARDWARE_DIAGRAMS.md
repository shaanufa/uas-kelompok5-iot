# Hardware Diagrams — IoT Elephant Early Warning System

**Tanggal:** 2026-12-20

---

## 1. Diagram Blok Sistem Keseluruhan

```text
+-------------------+       40 kHz        +-------------------+
|   Boneka Gajah    | <--- Ultrasonik --> |   Sensor HC-SR04  |
| (Objek Simulasi)  |                     +---------+---------+
+-------------------+                               | TRIG (GPIO 5) & ECHO (GPIO 18 via 5V->3.3V)
                                                    v
                                          +-------------------+
                                          |     ESP32 #1      |
                                          |   (Sensor Node)   |
                                          +---------+---------+
                                                    | Wi-Fi + MQTT Publish
                                                    v
                                          +-------------------+
                                          |    MQTT Broker    |
                                          +----+---------+----+
                                               |         |
                  MQTT Subscribe               |         | MQTT Subscribe
        +--------------------------------------+         +--------------------------------------+
        v                                                                                         v
+-------------------+      +-------------------+                                        +-------------------+
|     ESP32 #2      | ---> | LED Hijau & Merah |                                        |     Node-RED      |
|   (Alert Node)    | ---> |   Piezo Buzzer    |                                        | Dashboard & CSV   |
+---------+---------+      +-------------------+                                        +-------------------+
          | HTTPS (Telegram Bot API)
          v
+-------------------+
|   Telegram Bot    |
|   (Notifikasi)    |
+-------------------+
```

---

## 2. Diagram Koneksi ESP32 #1 (Sensor Node + Voltage Divider)

```text
ESP32 #1                         HC-SR04
+--------+                      +---------+
|    VIN |--------------------->| VCC (5V)|
| GPIO 5 |--------------------->| TRIG    |
|        |                      |         |
|        |   +---[ R1: 1kΩ ]----| ECHO    |
| GPIO 18|<--+                  |         |
|        |   |                  |         |
|        |  [R2: 2kΩ]           |         |
|        |   |                  |         |
|    GND |---+----------------->| GND     |
+--------+                      +---------+
```

---

## 3. Diagram Koneksi ESP32 #2 (Alert Node)

```text
ESP32 #2
+---------+
| GPIO 25 |---[ R: 220Ω/330Ω ]--->(+) LED Hijau (-)---+
| GPIO 26 |---[ R: 220Ω/330Ω ]--->(+) LED Merah (-)---+
| GPIO 27 |---------------------->(+) Piezo Buzzer (-)+
|     GND |<------------------------------------------+
+---------+
```

---

## 4. Diagram Posisi Sensor pada Demonstrasi Boneka Gajah

```text
[Dudukan Tetap]                         [Jalur Gerak Manual]
+-------------+
|  HC-SR04    |  =================>   (Boneka Gajah)
| (Sumbu 15°) |     0 cm      100 cm      200 cm      >200 cm
+-------------+     |         BAHAYA      WASPADA       AMAN
```

- **Posisi Sensor:** Dipasang tetap menghadap lurus ke jalur gerak boneka gajah.
- **Catatan:** Tinggi pemasangan dan jarak efektif pantulan pada bahan boneka dicatat saat pengujian fisik.
