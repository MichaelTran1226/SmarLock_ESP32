#ifndef RFID_MANAGER_H
#define RFID_MANAGER_H
#include <Arduino.h>

class RFIDManager {
public:
  static void init();
  static String scan();
};

#endif
