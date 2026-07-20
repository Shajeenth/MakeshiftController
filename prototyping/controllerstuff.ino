#include <BleGamepad.h>
#include <Wire.h>
#include <Adafruit_DRV2605.h>

BleGamepad bleGamepad("Makeshift Controller", "Nix", 100);

Adafruit_DRV2605 drv;

// Joystick axes
const int joy1X = 36;
const int joy1Y = 39;

const int joy2X = 34;
const int joy2Y = 35;


// Joystick click buttons
const int joy1SW = 13;
const int joy2SW = 12;


// Face buttons
const int buttonA = 14;
const int buttonB = 27;
const int buttonX = 26;
const int buttonY = 25;

const int rightB = 32;
const int rightT = 33;

const int leftB = 15;
const int leftT = 2;

// Previous states
bool lastA = LOW;
bool lastB = LOW;
bool lastX = LOW;
bool lastY = LOW;
bool lastSW1 = LOW;
bool lastSW2 = LOW;
bool lastRT = LOW;
bool lastLT = LOW;
bool lastRB = LOW;
bool lastLB = LOW;


void setup() {
  if (!drv.begin()) {
    drv.selectLibrary(1); 
    drv.setMode(DRV2605_MODE_INTTRIG); 
  }

  pinMode(joy1SW, INPUT_PULLUP);
  pinMode(joy2SW, INPUT_PULLUP);

  pinMode(buttonA, INPUT_PULLUP);
  pinMode(buttonB, INPUT_PULLUP);
  pinMode(buttonX, INPUT_PULLUP);
  pinMode(buttonY, INPUT_PULLUP);

  bleGamepad.begin();
}


void handleButton(int pin, bool &lastState, int button)
{
  bool current = digitalRead(pin);

  if (current != lastState) {

    if (current == LOW) {
      bleGamepad.press(button);
    } 
    else {
      bleGamepad.release(button);
    }

    lastState = current;
  }
}


void loop() {

  if (bleGamepad.isConnected()) {


    // Read joysticks
    int x1 = map(analogRead(joy1X), 0, 4095, 0, 32767);
    int y1 = map(analogRead(joy1Y), 0, 4095, 0, 32767);

    int x2 = map(analogRead(joy2X), 0, 4095, 0, 32767);
    int y2 = map(analogRead(joy2Y), 0, 4095, 0, 32767);


    // Send joystick data
    bleGamepad.setAxes(
      x1,
      y1,
      x2,
      y2,
      0,
      0,
      0,
      0
    );


    // Buttons
    handleButton(buttonA, lastA, BUTTON_1);
    handleButton(buttonB, lastB, BUTTON_2);
    handleButton(buttonX, lastX, BUTTON_3);
    handleButton(buttonY, lastY, BUTTON_4);

    handleButton(joy1SW, lastSW1, BUTTON_8);
    handleButton(joy2SW, lastSW2, BUTTON_9);

    handleButton(rightT, lastRT, BUTTON_8);
    handleButton(rightB, lastRB, BUTTON_6);
    handleButton(leftT, lastLT, BUTTON_7);
    handleButton(leftB, lastLB, BUTTON_5);

    if (!lastRT) {
      drv.setWaveform(0, 1); 
      drv.setWaveform(1, 0);  
      drv.go(); 
    }

    // Send everything
    bleGamepad.sendReport();

  }

  delay(20);
}