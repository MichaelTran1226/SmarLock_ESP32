#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H
#include <Arduino.h>

class DisplayManager {
public:
  static void init();
  static void update();
  
  static void showStatus(String msg);
  static void showIdle();
  static void showTyping(String stars);
  static void showGranted(String name);
  static void showDenied();
  static void showLockdown(int level, int remainingSeconds);
  static void showAlarm(String msg);
  
  static void beepSuccess();
  static void beepError();
  static void beepAlarm();
  static void stopBuzzer();
  
  static void setBacklight(bool on);

private:
  static void showLCD(String l1, String l2);
};

#endif
