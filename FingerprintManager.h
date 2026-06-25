#ifndef FINGERPRINT_MANAGER_H
#define FINGERPRINT_MANAGER_H
#include <Arduino.h>

class FingerprintManager {
public:
  static void init();
  static int scan();
};

#endif
