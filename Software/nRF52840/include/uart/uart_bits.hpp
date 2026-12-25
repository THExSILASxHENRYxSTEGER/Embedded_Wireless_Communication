/**
 * @file uart_bits.hpp
 * @brief UART register bits to change registers in UART_REGS.
 */
#pragma once

#include <cstdint>

namespace uart
{

  /**
   * @brief UART task register bits.
   *
   * Write this value to any TASKS_xxx register to trigger the task.
   */
  enum class UART_TASK : std::uint32_t
  {
    TRIGGER = 1u,   // Trigger task
  };

  /**
   * @brief UART event register bits.
   *
   * Values read from or written to any EVENTS_xxx register.
   * Write NOT_GENERATED to clear an event.
   */
  enum class UART_EVENT : std::uint32_t
  {
    NOT_GENERATED = 0u,   // Event not generated
    GENERATED     = 1u,   // Event generated
  };

  /**
   * @brief UART shortcut register bits.
   *
   * Pre-shifted values for the SHORTS register.
   */
  enum class UART_SHORTS : std::uint32_t
  {
    CTS_STARTRX = 1u << 3,   // Shortcut between event CTS and task STARTRX
    NCTS_STOPRX = 1u << 4,   // Shortcut between event NCTS and task STOPRX
  };

  /**
   * @brief UART interrupt enable bits.
   *
   * Pre-shifted values for the INTENSET and INTENCLR registers.
   * Writing '1' to INTENSET enables the interrupt, writing '1' to INTENCLR disables it.
   */
  enum class UART_INTEN : std::uint32_t
  {
    CTS    = 1u << 0,    // Interrupt for event CTS
    NCTS   = 1u << 1,    // Interrupt for event NCTS
    RXDRDY = 1u << 2,    // Interrupt for event RXDRDY
    TXDRDY = 1u << 7,    // Interrupt for event TXDRDY
    ERROR  = 1u << 9,    // Interrupt for event ERROR
    RXTO   = 1u << 17,   // Interrupt for event RXTO
  };

  /**
   * @brief UART error source bits.
   *
   * Pre-shifted values for the ERRORSRC register.
   * Writing '1' to a bit clears that error flag.
   */
  enum class UART_ERRORSRC : std::uint32_t
  {
    OVERRUN = 1u << 0,   // A start bit is received while the previous data still lies in RXD
    PARITY  = 1u << 1,   // A character with bad parity is received
    FRAMING = 1u << 2,   // A valid stop bit is not detected on the serial data input
    BREAK   = 1u << 3,   // The serial data input is '0' for longer than the length of a data frame
  };

  /**
   * @brief UART enable register bits.
   *
   * Values for the ENABLE field (bits 0-3) of the ENABLE register.
   */
  enum class UART_ENABLE : std::uint32_t
  {
    DISABLED = 0u,   // Disable UART
    ENABLED  = 4u,   // Enable UART
  };

  /**
   * @brief UART pin select pin bits.
   *
   * Pre-shifted values for the PIN field (bits 0-4) of the PSEL_xxx registers.
   */
  enum class UART_PSEL_PIN : std::uint32_t
  {
    PIN0 = 0u,    // Pin 0
    PIN1 = 1u,    // Pin 1
    PIN2 = 2u,    // Pin 2
    PIN3 = 3u,    // Pin 3
    PIN4 = 4u,    // Pin 4
    PIN5 = 5u,    // Pin 5
    PIN6 = 6u,    // Pin 6
    PIN7 = 7u,    // Pin 7
    PIN8 = 8u,    // Pin 8
    PIN9 = 9u,    // Pin 9
    PIN10 = 10u,  // Pin 10
    PIN11 = 11u,  // Pin 11
    PIN12 = 12u,  // Pin 12
    PIN13 = 13u,  // Pin 13
    PIN14 = 14u,  // Pin 14
    PIN15 = 15u,  // Pin 15
    PIN16 = 16u,  // Pin 16
    PIN17 = 17u,  // Pin 17
    PIN18 = 18u,  // Pin 18
    PIN19 = 19u,  // Pin 19
    PIN20 = 20u,  // Pin 20
    PIN21 = 21u,  // Pin 21
    PIN22 = 22u,  // Pin 22
    PIN23 = 23u,  // Pin 23
    PIN24 = 24u,  // Pin 24
    PIN25 = 25u,  // Pin 25
    PIN26 = 26u,  // Pin 26
    PIN27 = 27u,  // Pin 27
    PIN28 = 28u,  // Pin 28
    PIN29 = 29u,  // Pin 29
    PIN30 = 30u,  // Pin 30
    PIN31 = 31u,  // Pin 31
  };

  /**
   * @brief UART pin select port bits.
   *
   * Pre-shifted values for the PORT field (bit 5) of the PSEL_xxx registers.
   * Combine with the pin number (bits 0-4), e.g. a GPIO_PINS value.
   */
  enum class UART_PSEL_PORT : std::uint32_t
  {
    PORT0 = 0u << 5,   // Pin belongs to GPIO port P0
    PORT1 = 1u << 5,   // Pin belongs to GPIO port P1
  };

  /**
   * @brief UART pin select connection bits.
   *
   * Pre-shifted values for the CONNECT field (bit 31) of the PSEL_xxx registers.
   */
  enum class UART_PSEL_CONNECT : std::uint32_t
  {
    CONNECTED = 1u << 31, // Connect pin to the UART
  };

  /**
   * @brief UART baud rate register bits.
   *
   * Values for the BAUDRATE register. The actual rate may differ slightly
   * from the nominal rate.
   */
  enum class BAUDRATE : std::uint32_t
  {
    BAUD_1200   = 0x0004F000u,   // 1200 baud (actual rate: 1205)
    BAUD_2400   = 0x0009D000u,   // 2400 baud (actual rate: 2396)
    BAUD_4800   = 0x0013B000u,   // 4800 baud (actual rate: 4808)
    BAUD_9600   = 0x00275000u,   // 9600 baud (actual rate: 9598)
    BAUD_14400  = 0x003B0000u,   // 14400 baud (actual rate: 14414)
    BAUD_19200  = 0x004EA000u,   // 19200 baud (actual rate: 19208)
    BAUD_28800  = 0x0075F000u,   // 28800 baud (actual rate: 28829)
    BAUD_31250  = 0x00800000u,   // 31250 baud
    BAUD_38400  = 0x009D5000u,   // 38400 baud (actual rate: 38462)
    BAUD_56000  = 0x00E50000u,   // 56000 baud (actual rate: 55944)
    BAUD_57600  = 0x00EBF000u,   // 57600 baud (actual rate: 57762)
    BAUD_76800  = 0x013A9000u,   // 76800 baud (actual rate: 76923)
    BAUD_115200 = 0x01D7E000u,   // 115200 baud (actual rate: 115942)
    BAUD_230400 = 0x03AFB000u,   // 230400 baud (actual rate: 231884)
    BAUD_250000 = 0x04000000u,   // 250000 baud
    BAUD_460800 = 0x075F7000u,   // 460800 baud (actual rate: 470588)
    BAUD_921600 = 0x0EBED000u,   // 921600 baud (actual rate: 941176)
    BAUD_1M     = 0x10000000u,   // 1 megabaud
  };

  /**
   * @brief UART configuration hardware flow control bits.
   *
   * Pre-shifted values for the HWFC field (bit 0) of the CONFIG register.
   */
  enum class UART_CONFIG_HWFC : std::uint32_t
  {
    DISABLED = 0u << 0,   // Hardware flow control disabled
    ENABLED  = 1u << 0,   // Hardware flow control enabled (uses RTS and CTS)
  };

  /**
   * @brief UART configuration parity bits.
   *
   * Pre-shifted values for the PARITY field (bits 1-3) of the CONFIG register.
   */
  enum class UART_CONFIG_PARITY : std::uint32_t
  {
    EXCLUDED = 0u << 1,   // Exclude parity bit
    INCLUDED = 7u << 1,   // Include even parity bit
  };

  /**
   * @brief UART configuration stop bits.
   *
   * Pre-shifted values for the STOP field (bit 4) of the CONFIG register.
   */
  enum class UART_CONFIG_STOP : std::uint32_t
  {
    ONE = 0u << 4,   // One stop bit
    TWO = 1u << 4,   // Two stop bits
  };

}
