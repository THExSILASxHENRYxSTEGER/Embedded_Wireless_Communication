/**
 * @file nvic_bits.hpp
 * @brief Interrupt numbers and priority values to change registers in NVIC_REGS.
 */
#pragma once

#include <cstdint>

namespace nvic{

  /**
   * @brief Interrupt request (IRQ) numbers of the nRF52840 peripherals.
   *
   * The IRQ number selects the bit of an interrupt in the ISER, ICER, ISPR,
   * ICPR and IABR registers (register = n / 32, bit = n % 32) and its 8 bit
   * priority field in the IPR registers (register = n / 4, field = n % 4).
   * The matching vector table entry is located at address 0x40 + 4 * n.
   */
  enum class IRQn : std::uint32_t
  {
    CLOCK_POWER_GPIO = 0,  // Clock control, power management and GPIO port interrupt
    RADIO            = 1,  // 2.4 GHz radio interrupt
    UART             = 2,  // UART0 / UARTE0 interrupt
    SPI0_TWI0        = 3,  // SPI / SPIM / SPIS 0 and TWI / TWIM / TWIS 0 interrupt
    SPI1_TWI1        = 4,  // SPI / SPIM / SPIS 1 and TWI / TWIM / TWIS 1 interrupt
    NFCT             = 5,  // Near field communication tag interrupt
    GPIOTE           = 6,  // GPIO tasks and events interrupt
    SAADC            = 7,  // Successive approximation ADC interrupt
    TIMER0           = 8,  // Timer 0 interrupt
    TIMER1           = 9,  // Timer 1 interrupt
    TIMER2           = 10, // Timer 2 interrupt
    RTC0             = 11, // Real-time counter 0 interrupt
    TEMP             = 12, // Temperature sensor interrupt
    RNG              = 13, // Random number generator interrupt
    ECB              = 14, // AES ECB mode encryption interrupt
    AAR_CCM          = 15, // Accelerated address resolver and AES CCM encryption interrupt
    WDT              = 16, // Watchdog timer interrupt
    RTC1             = 17, // Real-time counter 1 interrupt
    QDEC             = 18, // Quadrature decoder interrupt
    COMP_LPCOMP      = 19, // Comparator and low-power comparator interrupt
    EGU0_SWI0        = 20, // Event generator unit 0 / software interrupt 0
    EGU1_SWI1        = 21, // Event generator unit 1 / software interrupt 1
    EGU2_SWI2        = 22, // Event generator unit 2 / software interrupt 2
    EGU3_SWI3        = 23, // Event generator unit 3 / software interrupt 3
    EGU4_SWI4        = 24, // Event generator unit 4 / software interrupt 4
    EGU5_SWI5        = 25, // Event generator unit 5 / software interrupt 5
    TIMER3           = 26, // Timer 3 interrupt
    TIMER4           = 27, // Timer 4 interrupt
    PWM0             = 28, // Pulse width modulation unit 0 interrupt
    PDM              = 29, // Pulse density modulation (microphone) interrupt
    ACL_NVMC         = 30, // Access control lists and flash controller slot
    PPI              = 31, // Programmable peripheral interconnect slot
    MWU              = 32, // Memory watch unit interrupt
    PWM1             = 33, // Pulse width modulation unit 1 interrupt
    PWM2             = 34, // Pulse width modulation unit 2 interrupt
    SPI2             = 35, // SPI / SPIM / SPIS 2 interrupt
    RTC2             = 36, // Real-time counter 2 interrupt
    I2S              = 37, // Inter-IC sound interrupt
    FPU              = 38, // Floating point unit interrupt
    USBD             = 39, // USB device interrupt
    UARTE1           = 40, // UARTE1 interrupt
    QSPI             = 41, // Quad SPI external flash interrupt
    CRYPTOCELL       = 42, // CryptoCell cryptographic accelerator interrupt
    PWM3             = 43, // Pulse width modulation unit 3 interrupt
    SPIM3            = 44, // SPI master 3 interrupt
  };

  /**
   * @brief Interrupt priority values for the NVIC_IPRx registers.
   *
   * Values for a single 8 bit priority field. Shift them by 8 * (n % 4) to
   * reach the field of IRQ n. A lower value means a higher urgency.
   *
   * @note The nRF52840 implements only the upper 3 bits (7:5) of each field,
   *       i.e. 8 distinct levels. Bit 4 is ignored by the hardware, so with
   *       these values two neighbouring entries (0 and 1, 2 and 3, ...) result
   *       in the same priority.
   */
  enum class NVIC_IPR : std::uint32_t
  {
    PRIORITY_0  = 0  << 4,   // Priority level 0
    PRIORITY_1  = 1  << 4,   // Priority level 1
    PRIORITY_2  = 2  << 4,   // Priority level 2
    PRIORITY_3  = 3  << 4,   // Priority level 3
    PRIORITY_4  = 4  << 4,   // Priority level 4
    PRIORITY_5  = 5  << 4,   // Priority level 5
    PRIORITY_6  = 6  << 4,   // Priority level 6
    PRIORITY_7  = 7  << 4,   // Priority level 7
    PRIORITY_8  = 8  << 4,   // Priority level 8
    PRIORITY_9  = 9  << 4,   // Priority level 9
    PRIORITY_10 = 10 << 4,   // Priority level 10
    PRIORITY_11 = 11 << 4,   // Priority level 11
    PRIORITY_12 = 12 << 4,   // Priority level 12
    PRIORITY_13 = 13 << 4,   // Priority level 13
    PRIORITY_14 = 14 << 4,   // Priority level 14
    PRIORITY_15 = 15 << 4,   // Priority level 15
  };
    
}