#include "FingerprintManager.h"
#include "config.h"
#include <Adafruit_Fingerprint.h>

HardwareSerial fingerSerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&fingerSerial);

void FingerprintManager::init() {
  fingerSerial.begin(57600, SERIAL_8N1, FP_RX_PIN, FP_TX_PIN);
  if (finger.verifyPassword()) {
    Serial.println("Found fingerprint sensor!");
  } else {
    Serial.println("Did not find fingerprint sensor :(");
  }
}

int FingerprintManager::scan() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK)  return -1; // No finger or error

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK)  return -1; // Error

  p = finger.fingerSearch();
  if (p == FINGERPRINT_OK) {
    return finger.fingerID; // Match found
  } else {
    return 0; // Finger read but no match
  }
}
