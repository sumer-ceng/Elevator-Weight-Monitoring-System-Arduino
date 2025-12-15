#include <EEPROM.h>

#define LED_PIN 8 // kullanılmıyor ama dursun istersen

float emptyWeight = 0.0;
float calibrationFactor = 1.0;  // kg/digit — simülasyonda kullanılmaz
int alarm1 = 0, alarm2 = 0, alarm3 = 0;

unsigned long lastSendTime = 0;
const unsigned long sendInterval = 5000; // 5 saniye

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A0)); // rastgelelik başlatma

  // EEPROM’dan kayıtları al
  EEPROM.get(0, emptyWeight);
  EEPROM.get(4, calibrationFactor);
  EEPROM.get(8, alarm1);
  EEPROM.get(10, alarm2);
  EEPROM.get(12, alarm3);
}

void loop() {
  // Flutter'dan gelen komutlar
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "EGET") {
      emptyWeight = 0.0; // simülasyonda boş değer hep 0 gibi kabul edilebilir
      EEPROM.put(0, emptyWeight);
      Serial.print("E"); Serial.println(emptyWeight, 1);
    }

    else if (cmd.startsWith("UK")) {
      float userKg = cmd.substring(2).toFloat();
      float raw = random(1000, 5000); // rastgele örnek sayı
      float diff = raw - emptyWeight;

      if (diff != 0) {
        calibrationFactor = userKg / diff;
        EEPROM.put(4, calibrationFactor);
        Serial.print("F"); Serial.println(calibrationFactor, 4);
      } else {
        Serial.println("HATA: diff=0");
      }
    }

    else if (cmd.startsWith("A")) {
      int val = cmd.substring(1).toInt();
      if (val != alarm1) {
        alarm1 = val;
        EEPROM.put(8, alarm1);
      }
      Serial.print("A_OK\n");
    }

    else if (cmd.startsWith("B")) {
      int val = cmd.substring(1).toInt();
      if (val != alarm2) {
        alarm2 = val;
        EEPROM.put(10, alarm2);
      }
      Serial.print("B_OK\n");
    }

    else if (cmd.startsWith("C")) {
      int val = cmd.substring(1).toInt();
      if (val != alarm3) {
        alarm3 = val;
        EEPROM.put(12, alarm3);
      }
      Serial.print("C_OK\n");
    }

    else if (cmd == "GET_ALARMS") {
      Serial.print("A"); Serial.println(alarm1);
      Serial.print("B"); Serial.println(alarm2);
      Serial.print("C"); Serial.println(alarm3);
    }
  }

  // 5 saniyede bir rastgele ağırlık üret ve gönder (100–300 kg arası)
  if (millis() - lastSendTime >= sendInterval) {
    lastSendTime = millis();

    float simulatedKg = random(100, 301); // 100 ile 300 arası rastgele kg
    Serial.println(simulatedKg, 1); // Flutter uygulamasına gönder
  }
}
