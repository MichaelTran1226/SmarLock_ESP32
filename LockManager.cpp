#include "LockManager.h"
#include "config.h"
#include <Arduino.h>

static bool unlockedState = false;
static unsigned long unlockStartTime = 0;

void LockManager::init() {
  pinMode(RELAY_PIN, OUTPUT);
  // Assume HIGH trigger relay. If LOW trigger, change this to HIGH.
  // Step 3 unit test says: HIGH = ON = UNLOCK, LOW = OFF = LOCK
  digitalWrite(RELAY_PIN, LOW); 
  unlockedState = false;
}

void LockManager::update() {
  if (unlockedState) {
    // Normal auto-lock after specified duration
    if (millis() - unlockStartTime >= DOOR_OPEN_DURATION_MS) {
      lock();
    }
    // Hard safety limit: Never leave solenoid powered for >= 10 seconds
    else if (millis() - unlockStartTime >= 10000) {
      lock();
    }
  }
}

void LockManager::unlock() {
  digitalWrite(RELAY_PIN, HIGH);
  unlockedState = true;
  unlockStartTime = millis();
}

void LockManager::lock() {
  digitalWrite(RELAY_PIN, LOW);
  unlockedState = false;
}

bool LockManager::isUnlocked() {
  return unlockedState;
}
