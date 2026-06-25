#include "KeypadManager.h"
#include "config.h"
#include <Keypad.h>

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {KP_ROW1, KP_ROW2, KP_ROW3, KP_ROW4};
byte colPins[COLS] = {KP_COL1, KP_COL2, KP_COL3, KP_COL4};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

static String inputBuffer = "";

void KeypadManager::init() {
  inputBuffer = "";
}

char KeypadManager::scan() {
  char key = keypad.getKey();
  if (key) {
    if (key == '*') {
      clearBuffer();
      return '*';
    } else if (key == '#') {
      return '#'; 
    } else {
      if (inputBuffer.length() < PASSWORD_LENGTH) {
        inputBuffer += key;
      }
      return key;
    }
  }
  return 0;
}

String KeypadManager::getInputBuffer() {
  return inputBuffer;
}

void KeypadManager::clearBuffer() {
  inputBuffer = "";
}

bool KeypadManager::isBufferFull() {
  return inputBuffer.length() >= PASSWORD_LENGTH;
}
