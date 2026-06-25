#include "SensorManager.h"
#include "config.h"

static unsigned long obstacleStartTime = 0;
static bool obstaclePresent = false;
static float currentDistance = 999.0;
static unsigned long lastDistanceCheck = 0;

void SensorManager::init() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void SensorManager::update() {
  if (millis() - lastDistanceCheck >= 500) { // Check every 500ms
    lastDistanceCheck = millis();
    currentDistance = getDistance();
    
    if (currentDistance <= OBSTACLE_DISTANCE_CM) {
      if (!obstaclePresent) {
        obstaclePresent = true;
        obstacleStartTime = millis();
      }
    } else {
      obstaclePresent = false;
    }
  }
}

bool SensorManager::isWake() {
  return currentDistance <= WAKE_DISTANCE_CM;
}

bool SensorManager::isObstacleAlarm() {
  if (obstaclePresent) {
    return (millis() - obstacleStartTime >= OBSTACLE_ALARM_TIMEOUT_MS);
  }
  return false;
}

float SensorManager::getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999.0;
  return (duration * 0.034) / 2.0;
}
