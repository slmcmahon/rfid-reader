#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

#include <Wire.h>
// If you're still on LiquidCrystal_I2C, keep these 2 lines.
// If you switched to hd44780 I2Cexp, see the alt snippet below.
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- RC522 pins on Nano ---
constexpr uint8_t SS_PIN  = 10;   // RC522 SDA/SS → D10
constexpr uint8_t RST_PIN = 9;    // RC522 RST    → D9
MFRC522 mfrc522(SS_PIN, RST_PIN);

String uidToHex(const MFRC522::Uid &uid) {
  String s;
  for (byte i = 0; i < uid.size; i++) {
    if (uid.uidByte[i] < 0x10) s += "0";
    s += String(uid.uidByte[i], HEX);
    if (i < uid.size - 1) s += ":";
  }
  s.toUpperCase();
  return s;
}

void setup() {
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("RFID Reader");
  lcd.setCursor(0, 1); lcd.print("Scan a tag...");

  SPI.begin();
  mfrc522.PCD_Init();

  Serial.println(F("{\"event\":\"startup\",\"msg\":\"RFID ready\"}"));
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  String uid = uidToHex(mfrc522.uid);
  MFRC522::PICC_Type t = mfrc522.PICC_GetType(mfrc522.uid.sak);
  const __FlashStringHelper* typeNameF = MFRC522::PICC_GetTypeName(t);
  String typeName(typeNameF);

  // ---- Show on LCD ----
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("UID:");
  lcd.setCursor(4, 0);
  int firstLine = min(12, (int)uid.length());
  lcd.print(uid.substring(0, firstLine));
  lcd.setCursor(0, 1);
  if ((int)uid.length() > firstLine) lcd.print(uid.substring(firstLine));
  else {
    if (typeName.length() > 16) typeName = typeName.substring(0, 16);
    lcd.print(typeName);
  }

  // ---- Send to Mac as one JSON line ----
  // Example: {"event":"scan","uid":"04:3A:12:9B","type":"MIFARE 1KB"}
  Serial.print(F("{\"event\":\"scan\",\"uid\":\""));
  Serial.print(uid);
  Serial.print(F("\",\"type\":\""));
  Serial.print(typeName);
  Serial.println(F("\"}"));   // newline ends the record

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  delay(500);
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("RFID Reader");
  lcd.setCursor(0, 1); lcd.print("Scan a tag...");
}

/*** If you switched to hd44780:
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
hd44780_I2Cexp lcd;
... in setup(): lcd.begin(16,2);
***/
