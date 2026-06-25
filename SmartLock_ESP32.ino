#include <Arduino.h>
#include "config.h"
#include "LockManager.h"
#include "AuthManager.h"
#include "RFIDManager.h"
#include "KeypadManager.h"
#include "FingerprintManager.h"
#include "DisplayManager.h"
#include "SensorManager.h"
// #include "FirebaseManager.h"
// #include "BLEManager.h"

// State Machine
enum SystemState {
  STATE_IDLE,
  STATE_TYPING,
  STATE_UNLOCKED,
  STATE_ALARM,
  STATE_LOCKDOWN_LV1,
  STATE_LOCKDOWN_LV2,
  STATE_LOCKDOWN_PERM,
  STATE_CRUD_PASS,
  STATE_CRUD_RFID,
  STATE_CRUD_FP
};

SystemState currentState = STATE_IDLE;
unsigned long stateStartTime = 0;
unsigned long lastActivityTime = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("\n--- Smart Lock IoT v2 Initializing ---");
  
  DisplayManager::init();
  DisplayManager::showStatus("Initializing...");

  LockManager::init();
  AuthManager::init();
  RFIDManager::init();
  KeypadManager::init();
  FingerprintManager::init();
  SensorManager::init();
  
  // TODO: Initialize Firebase & BLE in Phase 2 & 3

  DisplayManager::showIdle();
  Serial.println("System Ready.");
}

void loop() {
  // Update managers
  SensorManager::update();
  LockManager::update();
  DisplayManager::update();
  
  unsigned long currentMillis = millis();

  // Handle Sensor Alarms (e.g. obstacle for > 5 mins)
  if (SensorManager::isObstacleAlarm() && currentState != STATE_ALARM && currentState != STATE_LOCKDOWN_PERM) {
    currentState = STATE_ALARM;
    stateStartTime = currentMillis;
    DisplayManager::showAlarm("Vat can cua!");
    // FirebaseManager::logEvent("alarm_obstacle", "system", "Phát hiện vật thể trước cửa > 5 phút");
  }

  // State Machine Logic
  switch(currentState) {
    case STATE_IDLE: {
      if (SensorManager::isWake()) {
        DisplayManager::setBacklight(true);
        lastActivityTime = currentMillis;
      } else if (currentMillis - lastActivityTime > SLEEP_TIMEOUT_MS) {
        DisplayManager::setBacklight(false);
      }

      // Check Keypad
      char key = KeypadManager::scan();
      if (key) {
        lastActivityTime = currentMillis;
        DisplayManager::setBacklight(true);
        currentState = STATE_TYPING;
        DisplayManager::showTyping(KeypadManager::getInputBuffer());
      }

      // Check RFID
      String rfidUid = RFIDManager::scan();
      if (rfidUid != "") {
        lastActivityTime = currentMillis;
        DisplayManager::setBacklight(true);
        handleAuthentication("rfid", rfidUid);
      }

      // Check Fingerprint
      int fpId = FingerprintManager::scan();
      if (fpId > 0) {
        lastActivityTime = currentMillis;
        DisplayManager::setBacklight(true);
        handleAuthentication("fingerprint", String(fpId));
      }

      break;
    }

    case STATE_TYPING: {
      lastActivityTime = currentMillis;
      char key = KeypadManager::scan();
      
      if (key) {
        if (key == '*') {
          KeypadManager::clearBuffer();
          currentState = STATE_IDLE;
          DisplayManager::showIdle();
        } else {
          DisplayManager::showTyping(KeypadManager::getInputBuffer());
          
          if (KeypadManager::isBufferFull()) {
            String pass = KeypadManager::getInputBuffer();
            KeypadManager::clearBuffer();
            handleAuthentication("keypad", pass);
          }
        }
      }

      if (currentMillis - lastActivityTime > SLEEP_TIMEOUT_MS) {
        KeypadManager::clearBuffer();
        currentState = STATE_IDLE;
        DisplayManager::showIdle();
      }
      break;
    }

    case STATE_UNLOCKED: {
      if (!LockManager::isUnlocked()) { // Auto-locked by manager after timeout
        currentState = STATE_IDLE;
        DisplayManager::showIdle();
      }
      break;
    }

    case STATE_ALARM: {
      // Alarm persists until system resets or condition clears (depends on implementation)
      // For now, let's keep it alarming
      if (!SensorManager::isObstacleAlarm()) {
        currentState = STATE_IDLE;
        DisplayManager::showIdle();
        DisplayManager::stopBuzzer();
      }
      break;
    }

    case STATE_LOCKDOWN_LV1: {
      if (currentMillis - stateStartTime >= LOCKDOWN_LV1_DURATION_MS) {
        currentState = STATE_IDLE;
        DisplayManager::showIdle();
      }
      break;
    }

    case STATE_LOCKDOWN_LV2: {
      if (currentMillis - stateStartTime >= LOCKDOWN_LV2_DURATION_MS) {
        currentState = STATE_IDLE;
        DisplayManager::showIdle();
      }
      break;
    }

    case STATE_LOCKDOWN_PERM: {
      // Only unlockable via remote Admin command (BLE or Firebase)
      break;
    }

    case STATE_CRUD_PASS:
    case STATE_CRUD_RFID:
    case STATE_CRUD_FP:
      // CRUD logic here
      break;
  }
}

void handleAuthentication(String method, String value) {
  AuthResult result = AuthManager::authenticate(method, value);

  if (result.granted) {
    AuthManager::resetFailCount();
    LockManager::unlock();
    currentState = STATE_UNLOCKED;
    DisplayManager::showGranted(result.userName);
    // FirebaseManager::logEvent("unlocked", method, "UID/ID: " + value);
  } else {
    DisplayManager::showDenied();
    DisplayManager::beepError();
    
    int failCount = AuthManager::incrementFailCount();
    // FirebaseManager::logEvent("denied", method, "Failed attempt: " + String(failCount));
    
    if (failCount >= LOCKDOWN_LV1_FAILS + LOCKDOWN_LV2_FAILS + LOCKDOWN_LV3_FAILS) {
      currentState = STATE_LOCKDOWN_PERM;
      stateStartTime = millis();
      DisplayManager::showLockdown(3, 0);
      // FirebaseManager::logEvent("lockdown_perm", "system", "Khóa vĩnh viễn");
    } else if (failCount >= LOCKDOWN_LV1_FAILS + LOCKDOWN_LV2_FAILS) {
      currentState = STATE_LOCKDOWN_LV2;
      stateStartTime = millis();
      DisplayManager::showLockdown(2, LOCKDOWN_LV2_DURATION_MS / 1000);
      // FirebaseManager::logEvent("lockdown_lv2", "system", "Khóa 5 phút");
    } else if (failCount >= LOCKDOWN_LV1_FAILS) {
      currentState = STATE_LOCKDOWN_LV1;
      stateStartTime = millis();
      DisplayManager::showLockdown(1, LOCKDOWN_LV1_DURATION_MS / 1000);
      // FirebaseManager::logEvent("lockdown_lv1", "system", "Khóa 3 phút");
    } else {
      delay(2000);
      currentState = STATE_IDLE;
      DisplayManager::showIdle();
    }
  }
}
