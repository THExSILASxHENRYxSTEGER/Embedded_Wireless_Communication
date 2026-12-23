/**
 * @file gpio_regs.hpp
 * @brief GPIO registers to access GPIO functionality such as input,
 * output, alternative function, etc.
 */
#pragma once

#include <array>
#include <cstdint>

namespace gpio
{

  /**
   * @brief GPIO port registers
   *
   * The nRF52840 has two GPIO ports, P0 (32 pins) and P1 (16 pins), which both
   * have one such address space.
   *
   * The layout starts at offset 0x500 from the port base address, so the first
   * register (OUT) is at offset 0x504. Offsets in the comments below are
   * relative to the port base address.
   */
  struct GPIO_PORT_REGS 
  {
    volatile std::uint32_t                  UNUSED_MEM_0[321]; // 0x500: Reserved
    volatile std::uint32_t                  OUT;           // 0x504: Write GPIO port
    volatile std::uint32_t                  OUTSET;        // 0x508: Set individual bits in GPIO port (write 1 to set)
    volatile std::uint32_t                  OUTCLR;        // 0x50C: Clear individual bits in GPIO port (write 1 to clear)
    volatile std::uint32_t                  IN;            // 0x510: Read GPIO port
    volatile std::uint32_t                  DIR;           // 0x514: Direction of GPIO pins (0 = input, 1 = output)
    volatile std::uint32_t                  DIRSET;        // 0x518: Set pins as output (write 1 to set)
    volatile std::uint32_t                  DIRCLR;        // 0x51C: Set pins as input (write 1 to clear)
    volatile std::uint32_t                  LATCH;         // 0x520: Latched pins that met the DETECT criteria (write 1 to clear)
    volatile std::uint32_t                  DETECTMODE;    // 0x524: Select between default DETECT signal or LDETECT (latched)
    volatile std::uint32_t                  UNUSED_MEM_1[118]; // 0x528 - 0x6FC: Reserved
    volatile std::uint32_t                  PIN_CNF[32]; // 0x700 - 0x77C: Configuration of each pin (direction, input buffer, pull, drive, sense)
  };

}
