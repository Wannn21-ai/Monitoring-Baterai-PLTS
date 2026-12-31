# Monitoring Baterai PLTS

Firmware ESP8266 untuk memantau tegangan, arus, daya, persentase kapasitas, dan kondisi baterai sistem PLTS melalui INA219 serta Blynk.

## Fitur

- Pembacaan tegangan, arus, dan daya dengan sensor INA219
- Perhitungan estimasi kapasitas baterai 24 V
- Deteksi baterai tidak terhubung
- Peringatan deep discharge dan overcharge
- Peringatan menggunakan buzzer
- Pengiriman data ke dashboard Blynk
- Tampilan status sensor melalui Serial Monitor

## Teknologi

- ESP8266
- Arduino C++
- Adafruit INA219
- Blynk
- ESP8266WiFi

## Struktur Proyek

```text
.
└── monitoring_baterai.ino
```

## Konfigurasi

Sesuaikan kredensial dan parameter pada `monitoring_baterai.ino`:

```cpp
#define BLYNK_TEMPLATE_ID "EXAMPLE"
#define BLYNK_TEMPLATE_NAME "EXAMPLE"
#define BLYNK_AUTH_TOKEN "EXAMPLE"

char ssid[] = "SSID";
char pass[] = "PASS";
```

Nilai `minVolt`, `maxVolt`, `batasDeepDischarge`, dan `batasOvercharge` dapat disesuaikan dengan spesifikasi baterai yang digunakan.

## Koneksi Perangkat

| Komponen | ESP8266 |
|---|---|
| INA219 SDA | D2 / GPIO 4 |
| INA219 SCL | D1 / GPIO 5 |
| Buzzer | D5 / GPIO 14 |

Pasang INA219 pada jalur pengukuran tegangan dan arus sesuai polaritas yang aman.

## Library yang Dibutuhkan

Instal melalui Arduino IDE Library Manager:

- `Blynk`
- `Adafruit INA219`
- `Adafruit BusIO`
- `ESP8266WiFi`

## Penggunaan

1. Isi kredensial Wi-Fi dan Blynk pada source code.
2. Hubungkan perangkat sesuai tabel pin.
3. Pilih board ESP8266 yang sesuai pada Arduino IDE.
4. Unggah `monitoring_baterai.ino`.
5. Buka Serial Monitor pada 115200 baud.

Data dikirim ke Virtual Pin Blynk:

| Virtual Pin | Data |
|---|---|
| V0 | Tegangan |
| V1 | Arus |
| V2 | Daya |
| V4 | Persentase kapasitas |
| V5 | Status baterai |

## Lisensi

Proyek ini dilisensikan dengan lisensi MIT.
