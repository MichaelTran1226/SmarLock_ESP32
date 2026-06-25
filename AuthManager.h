#ifndef AUTH_MANAGER_H
#define AUTH_MANAGER_H

#include <Arduino.h>

struct AuthResult {
  bool granted;
  String role;
  String userName;
};

class AuthManager {
public:
  static void init();
  
  static AuthResult authenticate(String method, String value);
  
  static int incrementFailCount();
  static void resetFailCount();
  static int getFailCount();
  
  // Offline credentials cache (Admin)
  static void saveAdminPass(String pass);
  static void saveAdminRFID(String rfid);
  
private:
  static int failCount;
  static String adminPass;
  static String adminRFID;
  
  static AuthResult checkOffline(String method, String value);
};

#endif // AUTH_MANAGER_H
