#include <Arduino.h>

#include <Adafruit_NeoPixel.h>
#include "ws2812.h"
#define LED_PIN PA1
#define LED_COUNT 18
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
void setup()
{
  strip.begin();
  ws2812Show(strip, LED_PIN);
  strip.setBrightness(200);
}
void loop()
{
  strip.fill(strip.Color(255, 0, 0));
  ws2812Show(strip, LED_PIN);
  delay(1000);
  strip.fill(strip.Color(0, 255, 0));
  ws2812Show(strip, LED_PIN);
  delay(1000);
  strip.fill(strip.Color(0, 0, 255));
  ws2812Show(strip, LED_PIN);
  delay(1000);
}
