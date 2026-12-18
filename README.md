# Sistem-Tertanam-Final-Project
## Identitas Kelompok
- **Mata Kuliah / Kelas:** Ssitem Tertanam — Kelas A
- **Dosen Pengampu:** Dr. Muhtadin

| No | Nama Lengkap | NRP |
| :---: | :--- | :--- |
| 1 | Reidita Eirene Anastasia Katampuge | 5024241001 |
| 2 | Aisyah Nuurii W. | 5024241008 |
# Node Sensor Hemat Energi — Alternatif C (Pengukur Jarak HC-SR04)

Repositori ini berisi kode program dan dokumentasi **Tugas Final: Node Sensor Hemat Energi (Alternatif C)** berbasis **ESP32** dan sensor ultrasonik **HC-SR04** untuk pengukuran jarak menggunakan kombinasi mode **Deep-Sleep** dan **Light-Sleep**.

## Deskripsi Tugas
- **Platform:** ESP32 DevKit (Arduino-ESP32 Core 3.x)
- **Sensor & Antarmuka:** Ultrasonik HC-SR04 (pulsa ECHO, timer)
- **Mode Hemat Daya:**
  - **Deep-Sleep (120 detik / 2 menit):** Jeda antar-siklus pengukuran. Daya sensor diputus total menggunakan rangkaian sakelar transistor.
  - **Light-Sleep (60 ms):** Jeda wajib antar-ping (di antara 5 kali sampel pengukuran dalam satu siklus) agar gema ultrasonik sebelumnya hilang tanpa membuang daya CPU.

## Skema Pin & Rangkaian
| Pin ESP32 | Fungsi | Keterangan |
| :--- | :--- | :--- |
| `GPIO5` | `TRIG` | Sinyal pemicu HC-SR04 |
| `GPIO18` | `ECHO` | Melalui pembagi tegangan (`R3` 1kΩ, `R4a` 1kΩ, `R4b` 1kΩ) agar turun dari 5V ke ~3,3V |
| `GPIO19` | `PWR` | Kontrol daya VCC HC-SR04 lewat *high-side switch* `BC547` (NPN) + `BC557` (PNP) |

**Resistor yang digunakan:**
- `R1`, `R2`, `R3`, `R4a`, `R4b`: masing-masing **1 kΩ**
- `R5`: **2 kΩ**
- `R6`: **3 kΩ**

## Alur Kerja Program
Seluruh logika berjalan di dalam `setup()` karena ESP32 selalu mengalami *reset* (booting ulang) setiap kali bangun dari *deep-sleep*. Variabel `hitungSiklus` disimpan di memori RTC (`RTC_DATA_ATTR`) agar nilainya tidak hilang.

1. **Bangun & Lepas Hold:** Melepas kunci pin (`gpio_hold_dis`) sisa *deep-sleep* sebelumnya.
2. **Nyalakan Sensor & Warm-Up:** Mengaktifkan `GPIO19` (`HIGH`) dan menunggu **800 ms** agar tegangan serta osilator internal HC-SR04 stabil setelah dinyalakan lewat transistor.
3. **Pengukuran 5x Ping + Light-Sleep:** Melakukan 5 kali pengukuran jarak berturut-turut. Di antara tiap ping, ESP32 masuk ke **Light-Sleep 60 ms** sambil menahan `GPIO19` tetap `HIGH`.
4. **Rata-rata & Matikan Sensor:** Menghitung rata-rata dari ping yang valid, lalu mengubah `GPIO19` dan `GPIO5` menjadi `LOW` serta menguncinya dengan `gpio_hold_en()`.
5. **Deep-Sleep:** Masuk ke **Deep-Sleep selama 120 detik** (2 menit) sebelum mengulang siklus berikutnya.

## Contoh Output Serial Monitor (`115200 baud`)
```text
=== Siklus #1 (Bangun dari Deep-Sleep) ===
  Ping 1: 24.3 cm
  Ping 2: 24.5 cm
  Ping 3: 24.4 cm
  Ping 4: 24.3 cm
  Ping 5: 24.5 cm
>> Rata-rata Jarak: 24.4 cm (5/5 valid)
Masuk Deep-Sleep selama 120 detik...
