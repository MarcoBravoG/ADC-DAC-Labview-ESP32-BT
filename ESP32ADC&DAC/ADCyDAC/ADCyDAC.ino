#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// Pines
const int sensorPin = 34;
const int controlPin = 18;

// PWM
const int pwmChannel = 0;
const int pwmFreq = 5000;
const int pwmResolution = 8;

int sensorValue = 0;
int pv = 0;
int cv = 0;

String inputString = "";
bool stringComplete = false;

unsigned long sampleTime = 100, lastTime = 0;

void setup() {
  Serial.begin(9600);
  SerialBT.begin("ESP32_BT");

  // 🔥 NUEVA FORMA (CORE 3.x)
  ledcAttach(controlPin, pwmFreq, pwmResolution);
}

void loop() {

  // Envío
  if ((millis() - lastTime) >= sampleTime || lastTime == 0) {
    lastTime = millis();

    sensorValue = analogRead(sensorPin);
    pv = map(sensorValue, 0, 4095, 100, 0);

    SerialBT.print(",");
    SerialBT.print(pv);
  }

  // Recepción
  while (SerialBT.available()) {
    char inChar = (char)SerialBT.read();
    inputString += inChar;

    if (inChar == '\n') {
      stringComplete = true;
    }
  }

  if (stringComplete) {
    cv = inputString.toInt();
    cv = map(cv, 0, 100, 0, 255);

    // 🔥 NUEVA FUNCIÓN
    ledcWrite(controlPin, cv);

    inputString = "";
    stringComplete = false;
  }
}