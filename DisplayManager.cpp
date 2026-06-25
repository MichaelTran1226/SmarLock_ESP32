#include "DisplayManager.h"
#include "config.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

static String lastL1 = "";
static String lastL2 = "";

// Non-blocking buzzer state
static bool isAlarming = false;
static unsigned long lastBeepTime = 0;
static bool beepState = false;

void DisplayManager::init() {
  Wire.begin(LCD_SDA, LCD_SCL);
  lcd.init();
  lcd.backlight();
  pinMode(BUZZER_PIN, OUTPUT);
  stopBuzzer();
}

void DisplayManager::update() {
  if (isAlarming) {
    if (millis() - lastBeepTime >= 500) {
      lastBeepTime = millis();
      beepState = !beepState;
      if (beepState) {
        tone(BUZZER_PIN, 2000);
      } else {
        noTone(BUZZER_PIN);
      }
    }
  }
}

void DisplayManager::showLCD(String l1, String l2) {
  if (l1 != lastL1) {
    lcd.setCursor(0, 0);
    lcd.print(l1);
    for (unsigned int i = l1.length(); i < 16; i++) lcd.print(" ");
    lastL1 = l1;
  }
  if (l2 != lastL2) {
    lcd.setCursor(0, 1);
    lcd.print(l2);
    for (unsigned int i = l2.length(); i < 16; i++) lcd.print(" ");
    lastL2 = l2;
  }
}

void DisplayManager::showStatus(String msg) {
  showLCD("Smart Lock v2", msg);
}

void DisplayManager::showIdle() {
  isAlarming = false;
  stopBuzzer();
  showLCD("Smart Lock v2", "Quet The/Van Tay");
}

void DisplayManager::showTyping(String stars) {
  String displayStars = "";
  for(unsigned int i=0; i<stars.length(); i++) displayStars += "*";
  showLCD("Nhap Pass:", displayStars);
}

void DisplayManager::showGranted(String name) {
  showLCD("Da Mo Cua", name);
  beepSuccess();
}

void DisplayManager::showDenied() {
  showLCD("Truy Cap Bi Tu", "Choi!");
}

void DisplayManager::showLockdown(int level, int remainingSeconds) {
  isAlarming = true;
  String l1 = "";
  if (level == 1) l1 = "Khoa 3 Phut";
  else if (level == 2) l1 = "Khoa 5 Phut";
  else l1 = "KHOA VINH VIEN";
  showLCD(l1, "Lien he Admin!");
}

void DisplayManager::showAlarm(String msg) {
  isAlarming = true;
  showLCD("CANH BAO!", msg);
}

void DisplayManager::beepSuccess() {
  tone(BUZZER_PIN, 2000, 100);
  delay(150); // Small blocking delay is acceptable for success UI feedback
  tone(BUZZER_PIN, 2500, 150);
}

void DisplayManager::beepError() {
  tone(BUZZER_PIN, 500, 500);
}

void DisplayManager::beepAlarm() {
  isAlarming = true;
}

void DisplayManager::stopBuzzer() {
  isAlarming = false;
  noTone(BUZZER_PIN);
}

void DisplayManager::setBacklight(bool on) {
  if (on) lcd.backlight();
  else lcd.noBacklight();
}
