#include <Arduino.h>

#include <Adafruit_NeoPixel.h>
#include "ws2812.h"

#define LED_PIN PA1
#define LED_COUNT 18
#define POT_PIN PA0

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// ---------------------------------------------------------------------------
// Emergency LED test: replace setup()/loop() below with this to check the
// strip. All LEDs cycle red -> green -> blue, one second each.
// ---------------------------------------------------------------------------
// void setup()
// {
//   strip.begin();
//   ws2812Show(strip, LED_PIN);
//   strip.setBrightness(200);
// }
// void loop()
// {
//   strip.fill(strip.Color(255, 0, 0));
//   ws2812Show(strip, LED_PIN);
//   delay(1000);
//   strip.fill(strip.Color(0, 255, 0));
//   ws2812Show(strip, LED_PIN);
//   delay(1000);
//   strip.fill(strip.Color(0, 0, 255));
//   ws2812Show(strip, LED_PIN);
//   delay(1000);
// }
// ---------------------------------------------------------------------------

#define BRIGHTNESS 200
#define LED_COLOUR strip.Color(255, 0, 255)

const int ADC_MAX = 4095;  // 12-bit
const int SAMPLES = 16;    // readings averaged per update
const int HYSTERESIS = 40; // ADC counts past a boundary before switching LED

int currentLed = -1;

int readPot()
{
  long sum = 0;
  for (int i = 0; i < SAMPLES; i++)
    sum += analogRead(POT_PIN);
  return sum / SAMPLES;
}

int ledForReading(int reading)
{
  int led = (long)reading * LED_COUNT / (ADC_MAX + 1);
  return led < LED_COUNT ? led : LED_COUNT - 1;
}

void showLed(int led)
{
  strip.clear();
  strip.setPixelColor(led, LED_COLOUR);
  ws2812Show(strip, LED_PIN);
}

void setup()
{
  analogReadResolution(12);
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  currentLed = ledForReading(readPot());
  showLed(currentLed);
}

void loop()
{
  int reading = readPot();

  // Only move once the reading is clearly outside the current LED's band,
  // so it doesn't flicker between two LEDs when the pot sits on a boundary.
  long bandLow = (long)currentLed * (ADC_MAX + 1) / LED_COUNT;
  long bandHigh = (long)(currentLed + 1) * (ADC_MAX + 1) / LED_COUNT;
  if (reading < bandLow - HYSTERESIS || reading > bandHigh + HYSTERESIS)
  {
    int led = ledForReading(reading);
    if (led != currentLed)
    {
      currentLed = led;
      showLed(currentLed);
    }
  }

  delay(10);
}
