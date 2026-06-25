#ifndef LOCK_MANAGER_H
#define LOCK_MANAGER_H

class LockManager {
public:
  static void init();
  static void update();
  static void unlock();
  static void lock();
  static bool isUnlocked();
};

#endif // LOCK_MANAGER_H
