#ifndef CONFIG_H
#define CONFIG_H

// === PIN DEFINITIONS ===
#define LCD_SDA       21
#define LCD_SCL       22
#define BUZZER_PIN    15
#define RELAY_PIN     2
#define TRIG_PIN      4
#define ECHO_PIN      34
#define RFID_SS_PIN   5
#define RFID_SCK_PIN  18
#define RFID_MOSI_PIN 23
#define RFID_MISO_PIN 19
#define FP_RX_PIN     16
#define FP_TX_PIN     17

// Keypad (Rows and Cols defined as per feedback)
#define KP_ROW1 26
#define KP_ROW2 25
#define KP_ROW3 33
#define KP_ROW4 32
#define KP_COL1 13
#define KP_COL2 12
#define KP_COL3 14
#define KP_COL4 27

// === THRESHOLDS ===
#define WAKE_DISTANCE_CM         30
#define OBSTACLE_DISTANCE_CM     15
#define DOOR_OPEN_DURATION_MS    3300   // 3.3 seconds
#define OBSTACLE_ALARM_TIMEOUT_MS 300000 // 5 minutes
#define SLEEP_TIMEOUT_MS         15000
#define PASSWORD_LENGTH          6

// === LOCKDOWN LEO THANG ===
#define LOCKDOWN_LV1_FAILS       5
#define LOCKDOWN_LV1_DURATION_MS 180000 // 3 minutes
#define LOCKDOWN_LV2_FAILS       3
#define LOCKDOWN_LV2_DURATION_MS 300000 // 5 minutes
#define LOCKDOWN_LV3_FAILS       3      // Permanent lockdown

// === WIFI & FIREBASE ===
#define WIFI_SSID       "YOUR_SSID"
#define WIFI_PASSWORD   "YOUR_PASS"
#define FIREBASE_API_KEY     "YOUR_KEY"
#define FIREBASE_DB_URL      "https://your-project.firebaseio.com"
#define FIREBASE_USER_EMAIL  "esp32@smartlock.local"
#define FIREBASE_USER_PASS   "esp32-device-password"

#endif // CONFIG_H
