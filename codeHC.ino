#include <Arduino.h>
#include "esp_sleep.h"
#include "driver/gpio.h"

// Definisi Pin
const uint8_t PIN_TRIG = 5;
const uint8_t PIN_ECHO = 18;
const uint8_t PIN_PWR  = 19;

// Pengaturan Waktu & Sampel
const uint64_t WAKTU_DEEP_SLEEP_DETIK = 120ULL;
const uint64_t WAKTU_LIGHT_SLEEP_MS   = 60ULL;
const int      JUMLAH_SAMPEL          = 5;
RTC_DATA_ATTR uint32_t hitungSiklus = 0;

float bacaJarakCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  unsigned long durasi = pulseIn(PIN_ECHO, HIGH, 30000UL);
  if (durasi == 0) {
    return -1.0;
  }
  return (durasi * 0.0343) / 2.0;
}

void setup() {
  Serial.begin(115200);
  delay(50);

  hitungSiklus++;
  Serial.printf("\n=== Siklus #%lu (Bangun dari Deep-Sleep) ===\n", hitungSiklus);

  // 1. Konfigurasi pin & lepas hold SEGERA setelah bangun
  gpio_hold_dis((gpio_num_t)PIN_PWR);
  gpio_hold_dis((gpio_num_t)PIN_TRIG);
  gpio_deep_sleep_hold_dis();

  pinMode(PIN_PWR, OUTPUT);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  digitalWrite(PIN_TRIG, LOW);
  digitalWrite(PIN_PWR, HIGH);
  delay(800);

  // 2. Pengukuran multi-sampel dengan LIGHT-SLEEP ±60 ms antar-ping
  float totalJarak = 0.0;
  int sampelValid = 0;

  for (int i = 1; i <= JUMLAH_SAMPEL; i++) {
    float jarak = bacaJarakCm();
    if (jarak > 0) {
      Serial.printf("  Ping %d: %.1f cm\n", i, jarak);
      totalJarak += jarak;
      sampelValid++;
    } else {
      Serial.printf("  Ping %d: tidak ada echo\n", i);
    }

    if (i < JUMLAH_SAMPEL) {
      Serial.flush();
      // Pastikan PIN_PWR tetap HIGH saat light-sleep
      gpio_hold_en((gpio_num_t)PIN_PWR);
      esp_sleep_enable_timer_wakeup(WAKTU_LIGHT_SLEEP_MS * 1000ULL);
      esp_light_sleep_start();
      gpio_hold_dis((gpio_num_t)PIN_PWR);
      delay(5); // Beri jeda tipis setelah bangun dari light-sleep
    }
  }

  // 3. Tampilkan hasil rata-rata
  if (sampelValid > 0) {
    float rataJarak = totalJarak / sampelValid;
    Serial.printf(">> Rata-rata Jarak: %.1f cm (%d/%d valid)\n", rataJarak, sampelValid, JUMLAH_SAMPEL);
  } else {
    Serial.println(">> Gagal: semua ping tidak ada echo.");
  }

  // 4. Matikan sensor sebelum deep-sleep
  digitalWrite(PIN_TRIG, LOW);
  digitalWrite(PIN_PWR, LOW);
  delay(10);

  gpio_hold_en((gpio_num_t)PIN_PWR);
  gpio_hold_en((gpio_num_t)PIN_TRIG);
  gpio_deep_sleep_hold_en();

  // 5. Masuk DEEP-SLEEP selama 2 menit
  Serial.printf("Masuk Deep-Sleep selama %llu detik...\n", WAKTU_DEEP_SLEEP_DETIK);
  Serial.flush();

  esp_sleep_enable_timer_wakeup(WAKTU_DEEP_SLEEP_DETIK * 1000000ULL);
  esp_deep_sleep_start();
}

void loop() {
  // Tidak dipakai
}