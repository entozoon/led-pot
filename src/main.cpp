#include <Arduino.h>

void setup()
{
  Serial.begin(115200);
  delay(3000);
}

void loop()
{
  Serial.println("Looping...");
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
