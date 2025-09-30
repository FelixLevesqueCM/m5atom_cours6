#include <Arduino.h>

#include <MicroOscSlip.h>
MicroOscSlip <128> monOsc(& Serial);

#include <FastLED.h>
CRGB monPixel;

#define MA_BROCHE_ANGLE 32

void setup() {
  Serial.begin(115200);
  FastLED.addLeds<WS2812,27,GRB>(&monPixel,1);
}

void loop() {
  int maLectureAngle = analogRead(MA_BROCHE_ANGLE);
  monOsc.sendInt( "/angle" , maLectureAngle );
  
  if (maLectureAngle <= 1365) {
    monPixel = CRGB(255,0,0);
  } else if (maLectureAngle >= 2730) {
    monPixel = CRGB(0,0,255);
  } else {
    monPixel = CRGB(0,255,0);
  }
  FastLED.show();

  delay(20);
}