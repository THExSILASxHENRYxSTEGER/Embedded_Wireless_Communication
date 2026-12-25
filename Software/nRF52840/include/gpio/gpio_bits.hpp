/**
 * @file gpio_bits.hpp
 * @brief GPIO register bits to change registers in GPIO_PORT_REGS.
 */
#pragma once

#include <cstdint>

namespace gpio
{

/**
 * @brief All GPIO pins.
 */
  enum class GPIO_PINS : std::uint32_t
  {
    PIN0  = 0,  // Pin 0 
    PIN1  = 1,  // Pin 1 
    PIN2  = 2,  // Pin 2 
    PIN3  = 3,  // Pin 3 
    PIN4  = 4,  // Pin 4 
    PIN5  = 5,  // Pin 5 
    PIN6  = 6,  // Pin 6 
    PIN7  = 7,  // Pin 7 
    PIN8  = 8,  // Pin 8 
    PIN9  = 9,  // Pin 9 
    PIN10 = 10, // Pin 10
    PIN11 = 11, // Pin 11
    PIN12 = 12, // Pin 12
    PIN13 = 13, // Pin 13
    PIN14 = 14, // Pin 14
    PIN15 = 15, // Pin 15
    PIN16 = 16, // Pin 16
    PIN17 = 17, // Pin 17
    PIN18 = 18, // Pin 18
    PIN19 = 19, // Pin 19
    PIN20 = 20, // Pin 20
    PIN21 = 21, // Pin 21
    PIN22 = 22, // Pin 22
    PIN23 = 23, // Pin 23
    PIN24 = 24, // Pin 24
    PIN25 = 25, // Pin 25
    PIN26 = 26, // Pin 26
    PIN27 = 27, // Pin 27
    PIN28 = 28, // Pin 28
    PIN29 = 29, // Pin 29
    PIN30 = 30, // Pin 30
    PIN31 = 31, // Pin 31
  };
  
  /**
   * @brief GPIO port detect mode register bits.
   * 
   * Use these values to manipulate the DETECTMODE register.
   */
  enum class GPIO_DETECTMODE : std::uint32_t
  {
    DEFAULT = 0u,   // DETECT directly connected to PIN DETECT signals
    LDETECT = 1u,   // Use the latched LDETECT behaviour
  };
  
  /**
   * @brief GPIO pin configuration direction bits.
   * 
   * Pre-shifted values for the DIR field (bit 0) of the PIN_CNF[n] register.
   */
  enum class GPIO_PIN_CNF_DIR : std::uint32_t
  {
    INPUT  = 0u << 0,   // Configure pin as an input pin
    OUTPUT = 1u << 0,   // Configure pin as an output pin
  };
  
  /**
   * @brief GPIO pin configuration input buffer bits.
   * 
   * Pre-shifted values for the INPUT field (bit 1) of the PIN_CNF[n] register.
   */
  enum class GPIO_PIN_CNF_INPUT : std::uint32_t
  {
    CONNECT    = 0u << 1,   // Connect input buffer
    DISCONNECT = 1u << 1,   // Disconnect input buffer
  };
  
  /**
   * @brief GPIO pin configuration pull bits.
   * 
   * Pre-shifted values for the PULL field (bits 2-3) of the PIN_CNF[n] register.
   */
  enum class GPIO_PIN_CNF_PULL : std::uint32_t
  {
    DISABLED = 0u << 2,   // No pull
    PULLDOWN = 1u << 2,   // Pull down on pin
    PULLUP   = 3u << 2,   // Pull up on pin
  };
  
  /**
   * @brief GPIO pin configuration drive bits.
   * 
   * Pre-shifted values for the DRIVE field (bits 8-10) of the PIN_CNF[n] register.
   */
  enum class GPIO_PIN_CNF_DRIVE : std::uint32_t
  {
    S0S1 = 0u << 8,   // Standard '0', standard '1'
    H0S1 = 1u << 8,   // High drive '0', standard '1'
    S0H1 = 2u << 8,   // Standard '0', high drive '1'
    H0H1 = 3u << 8,   // High drive '0', high drive '1'
    D0S1 = 4u << 8,   // Disconnect '0', standard '1' (wired-or)
    D0H1 = 5u << 8,   // Disconnect '0', high drive '1' (wired-or)
    S0D1 = 6u << 8,   // Standard '0', disconnect '1' (wired-and)
    H0D1 = 7u << 8,   // High drive '0', disconnect '1' (wired-and)
  };
  
  /**
   * @brief GPIO pin configuration sense bits.
   * 
   * Pre-shifted values for the SENSE field (bits 16-17) of the PIN_CNF[n] register.
   */
  enum class GPIO_PIN_CNF_SENSE : std::uint32_t
  {
    DISABLED = 0u << 16,   // Disabled
    HIGH     = 2u << 16,   // Sense for high level
    LOW      = 3u << 16,   // Sense for low level
  };
}