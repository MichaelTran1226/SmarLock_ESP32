#include "RFIDManager.h"
#include "config.h"
#include <SPI.h>
#include <MFRC522.h>

MFRC522 rfid(RFID_SS_PIN, -1); // RST pin is not connected to a GPIO (-1)

static unsigned long lastRfidTime = 0;
static String lastRfidUid = "";

void RFIDManager::init() {
  SPI.begin(RFID_SCK_PIN, RFID_MISO_PIN, RFID_MOSI_PIN, RFID_SS_PIN);
  rfid.PCD_Init();
}

String RFIDManager::scan() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return "";
  }

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  // Prevent multiple reads of the same card in a short time
  if (millis() - lastRfidTime < 2000 && uid == lastRfidUid) {
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    return "";
  }

  lastRfidTime = millis();
  lastRfidUid = uid;

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  return uid;
}
