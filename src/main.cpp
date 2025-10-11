// #include <Arduino.h>
// void setup()
// {
//   delay(3000);
// }
// void loop() {}
#include <Arduino.h>
const int pins[] = {PA3, PA2, PA10, PB3, PB5, PB4, PB10, PA8, PA9, PC7, PB6, PA7, PA6, PA5, PB9, PB8, PC10, PC12, PA13, PA14, PA15, PB7, PC13, PC14, PC15, PH0, PH1, PC2, PC3, PC11, PD2, PC9, PC8, PC6, PC5, PA12, PA11, PB12, PB11, PB2, PB1, PB15, PB14, PB13, PC4, PA0, PA1, PA4, PB0, PC1, PC0};
const int numPins = sizeof(pins) / sizeof(pins[0]);
void setup()
{
  // Serial.begin(115200);
  // delay(3000);
  for (int i = 0; i < numPins; i++)
  {
    pinMode(pins[i], OUTPUT);
  }
}
void loop()
{
  for (int i = 0; i < numPins; i++)
  {
    digitalWrite(pins[i], HIGH);
  }
  delay(1000);
  for (int i = 0; i < numPins; i++)
  {
    digitalWrite(pins[i], LOW);
  }
  delay(1000);
}
// #include <Arduino.h>
// #include <Adafruit_NeoPixel.h>
// #define LED_PIN PA1
// #define LED_COUNT 18
// // Declare our NeoPixel strip object:
// // Argument 1 = Number of pixels in NeoPixel strip
// // Argument 2 = Arduino pin number (most are valid)
// // Argument 3 = Pixel type flags, add together as needed:
// //   NEO_KHZ800  800 KHz bitstream (most NeoPixel products w/WS2812 LEDs)
// //   NEO_KHZ400  400 KHz (classic 'v1' (not v2) FLORA pixels, WS2811 drivers)
// //   NEO_GRB     Pixels are wired for GRB bitstream (most NeoPixel products)
// //   NEO_RGB     Pixels are wired for RGB bitstream (v1 FLORA pixels, not v2)
// //   NEO_RGBW    Pixels are wired for RGBW bitstream (NeoPixel RGBW products)
// //   NEO_GRBW    Pixels are wired for GRBW bitstream (SK6812MINI-EA)
// Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRBW + NEO_KHZ800);
// void setup()
// {
//   Serial.begin(115200);
//   delay(3000);
//   while (!Serial)
//   {
//     ; // wait for serial port to connect. Needed for native USB
//   }
//   Serial.println("Starting up...");
//   strip.begin();           // INITIALIZE NeoPixel strip object (REQUIRED)
//   strip.show();            // Turn OFF all pixels ASAP
//   strip.setBrightness(50); // Set BRIGHTNESS to about 1/5 (max = 255)
//   Serial.println("Setup complete.");
// }
// void loop()
// {
//   Serial.println("Looping...");
//   // Rainbow cycle animation
//   for (long firstPixelHue = 0; firstPixelHue < 5 * 65536; firstPixelHue += 256)
//   {
//     for (int i = 0; i < strip.numPixels(); i++)
//     {
//       int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels());
//       strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
//     }
//     strip.show();
//     delay(10);
//   }
// }