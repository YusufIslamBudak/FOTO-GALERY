#include <Arduino.h>

#include "ArduinoGraphics.h"
#include "Arduino_H7_Video.h"

Arduino_H7_Video Display(800, 480, GigaDisplayShield);

void drawMessage() {
  Display.beginDraw();
  Display.background(0, 0, 0);
  Display.clear();

  Display.stroke(255, 255, 255);
  Display.textFont(Font_5x7);
  Display.textSize(6);
  Display.text("Yusuf Silayi Seviyor", 70, 200);

  Display.endDraw();
}

void setup() {
  Display.begin();
  drawMessage();
}

void loop() {
}