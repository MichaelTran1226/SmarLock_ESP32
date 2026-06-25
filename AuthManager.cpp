#include "AuthManager.h"
#include "config.h"
#include <Preferences.h>

int AuthManager::failCount = 0;
String AuthManager::adminPass = "123456";
String AuthManager::adminRFID = "92D70207"; // default from earlier logs
Preferences authPrefs;

void AuthManager::init() {
  authPrefs.begin("auth", false);
  failCount = authPrefs.getInt("failCount", 0);
  adminPass = authPrefs.getString("adminPass", "123456");
  adminRFID = authPrefs.getString("adminRFID", "92D70207");
  authPrefs.end();
}

AuthResult AuthManager::authenticate(String method, String value) {
  // 1. Check Offline Credentials first
  AuthResult result = checkOffline(method, value);
  if (result.granted) {
    return result;
  }
  
  // 2. Check Online Credentials via FirebaseManager
  // TODO: Implement Firebase check here when FirebaseManager is added
  // AuthResult fbResult = FirebaseManager::checkAccess(method, value);
  // if (fbResult.granted) return fbResult;
  
  // Default to denied
  return {false, "", ""};
}

AuthResult AuthManager::checkOffline(String method, String value) {
  AuthResult res = {false, "", ""};
  if (method == "keypad" && value == adminPass) {
    res.granted = true;
    res.role = "admin";
    res.userName = "Local Admin";
  } else if (method == "rfid" && value == adminRFID) {
    res.granted = true;
    res.role = "admin";
    res.userName = "Local Admin";
  } else if (method == "fingerprint") {
    // For now, any matched FP ID > 0 is considered granted offline
    int id = value.toInt();
    if (id > 0) {
      res.granted = true;
      res.role = "user";
      res.userName = "Fingerprint " + String(id);
    }
  }
  return res;
}

int AuthManager::incrementFailCount() {
  failCount++;
  authPrefs.begin("auth", false);
  authPrefs.putInt("failCount", failCount);
  authPrefs.end();
  return failCount;
}

void AuthManager::resetFailCount() {
  failCount = 0;
  authPrefs.begin("auth", false);
  authPrefs.putInt("failCount", 0);
  authPrefs.end();
}

int AuthManager::getFailCount() {
  return failCount;
}

void AuthManager::saveAdminPass(String pass) {
  adminPass = pass;
  authPrefs.begin("auth", false);
  authPrefs.putString("adminPass", pass);
  authPrefs.end();
}

void AuthManager::saveAdminRFID(String rfid) {
  adminRFID = rfid;
  authPrefs.begin("auth", false);
  authPrefs.putString("adminRFID", rfid);
  authPrefs.end();
}
