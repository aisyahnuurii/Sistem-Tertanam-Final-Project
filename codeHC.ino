#include <Arduino.h>
#include "esp_sleep.h"
#include "driver/gpio.h"


const uint8_t PIN_TRIG = 5;
const uint8_t PIN_ECHO = 18;
const uint8_t PIN_PWR  = 19;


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
}

void loop() {
  // Tidak dipakai
}
