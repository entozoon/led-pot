#pragma once
#include <Arduino.h>

// Cycle-exact WS2812 sender for STM32L0 at 32 MHz (Cortex-M0+).
//
// Adafruit_NeoPixel's STM32 path polls SysTick, which at 32 MHz with flash
// wait states gives "0" pulses that are too short/jittery, so LEDs drop bits
// and colours shift. This runs from RAM (zero wait states) with interrupts
// off, so every bit is the same number of cycles:
//   T0H ~12 cyc (375 ns), T1H ~25 cyc (780 ns), bit period ~40 cyc (1.25 us).
//
// Use Adafruit_NeoPixel for the buffer/colours, then call
// ws2812Show(strip, pin) instead of strip.show().

__attribute__((section(".RamFunc"), noinline)) static void
ws2812Send(GPIO_TypeDef *gpio, uint32_t mask, const uint8_t *p, uint32_t n)
{
#define NOP1 "nop\n"
#define NOP3 NOP1 NOP1 NOP1
#define NOP9 NOP3 NOP3 NOP3
  asm volatile(
      ".syntax unified             \n"
      "1:                          \n" // next byte
      "  ldrb  r4, [%[p]]          \n"
      "  adds  %[p], #1            \n"
      "  lsls  r4, r4, #24         \n" // MSB first
      "  movs  r5, #8              \n"
      "2:                          \n" // next bit            cycle
      "  str   %[m], [%[g], #0x18] \n" // BSRR: high          0
      "  lsls  r4, r4, #1          \n" // bit -> carry        1
      NOP9                             //                     2-10
      "  bcs   3f                  \n" // 1 nt / 2 taken      11
      "  str   %[m], [%[g], #0x28] \n" // BRR: low if 0-bit   12
      "3:                          \n"
      NOP9 NOP3                        //                     13-24
      "  str   %[m], [%[g], #0x28] \n" // BRR: low if 1-bit   25
      NOP9 NOP1 NOP1                   //                     26-36
      "  subs  r5, #1              \n" //                     37
      "  bne   2b                  \n" //                     38-39
      "  subs  %[n], #1            \n" // byte gap only lengthens the low time
      "  bne   1b                  \n"
      : [p] "+l"(p), [n] "+l"(n)
      : [g] "l"(gpio), [m] "l"(mask)
      : "r4", "r5", "cc", "memory");
#undef NOP1
#undef NOP3
#undef NOP9
}

template <typename Strip>
static void ws2812Show(Strip &strip, uint32_t pin)
{
  static uint32_t lastShow = 0;
  while ((micros() - lastShow) < 300) // latch/reset time
    ;
  GPIO_TypeDef *gpio = get_GPIO_Port(STM_PORT(digitalPinToPinName(pin)));
  uint32_t mask = STM_LL_GPIO_PIN(digitalPinToPinName(pin));
  __disable_irq();
  ws2812Send(gpio, mask, strip.getPixels(), strip.numPixels() * 3);
  __enable_irq();
  lastShow = micros();
}
