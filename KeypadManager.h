#ifndef KEYPAD_MANAGER_H
#define KEYPAD_MANAGER_H
#include <Arduino.h>

class KeypadManager {
public:
  static void init();
  static char scan();
  static String getInputBuffer();
  static void clearBuffer();
  static bool isBufferFull();
};

#endif
