#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H
#include <Arduino.h>

class SensorManager {
public:
  static void init();
  static void update();
  
  static bool isWake();
  static bool isObstacleAlarm();
  
  static float getDistance();
};

#endif
