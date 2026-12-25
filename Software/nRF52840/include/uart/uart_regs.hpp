#pragma once

#include <cstdint>

namespace uart
{

  /**
   * @brief Memory map of the nRF52840 UART peripheral (legacy, non-EasyDMA).
   *
   * Overlay this structure on the peripheral base address (UART0: 0x40002000)
   * to access the registers. Offsets in the comments are relative to that base
   * address and follow the nRF52840 Product Specification. The UNUSED_MEM_x
   * arrays are reserved gaps that keep each register at its documented offset.
   */
  struct UART_REGS
  {
    volatile std::uint32_t TASKS_STARTRX;     ///< 0x000 Start UART receiver.
    volatile std::uint32_t TASKS_STOPRX;      ///< 0x004 Stop UART receiver.
    volatile std::uint32_t TASKS_STARTTX;     ///< 0x008 Start UART transmitter.
    volatile std::uint32_t TASKS_STOPTX;      ///< 0x00C Stop UART transmitter.
    volatile std::uint32_t UNUSED_MEM_0[3];   ///< 0x010 - 0x018 Reserved.
    volatile std::uint32_t TASKS_SUSPEND;     ///< 0x01C Suspend UART.
    volatile std::uint32_t UNUSED_MEM_1[56];  ///< 0x020 - 0x0FC Reserved.
    volatile std::uint32_t EVENTS_CTS;        ///< 0x100 CTS is activated (set low). Clear To Send.
    volatile std::uint32_t EVENTS_NCTS;       ///< 0x104 CTS is deactivated (set high). Not Clear To Send.
    volatile std::uint32_t EVENTS_RXDRDY;     ///< 0x108 Data received in RXD.
    volatile std::uint32_t UNUSED_MEM_2[4];   ///< 0x10C - 0x118 Reserved.
    volatile std::uint32_t EVENTS_TXDRDY;     ///< 0x11C Data sent from TXD.
    volatile std::uint32_t UNUSED_MEM_3[1];   ///< 0x120 Reserved.
    volatile std::uint32_t EVENTS_ERROR;      ///< 0x124 Error detected; cause is reported in ERRORSRC.
    volatile std::uint32_t UNUSED_MEM_4[7];   ///< 0x128 - 0x140 Reserved.
    volatile std::uint32_t EVENTS_RXTO;       ///< 0x144 Receiver timeout.
    volatile std::uint32_t UNUSED_MEM_5[46];  ///< 0x148 - 0x1FC Reserved.
    volatile std::uint32_t SHORTS;            ///< 0x200 Shortcuts between local events and tasks.
    volatile std::uint32_t UNUSED_MEM_6[64];  ///< 0x204 - 0x300 Reserved.
    volatile std::uint32_t INTENSET;          ///< 0x304 Enable interrupt (write '1' to set bit).
    volatile std::uint32_t INTENCLR;          ///< 0x308 Disable interrupt (write '1' to clear bit).
    volatile std::uint32_t UNUSED_MEM_7[93];  ///< 0x30C - 0x47C Reserved.
    volatile std::uint32_t ERRORSRC;          ///< 0x480 Error source (write '1' to clear a flag).
    volatile std::uint32_t UNUSED_MEM_8[31];  ///< 0x484 - 0x4FC Reserved.
    volatile std::uint32_t ENABLE;            ///< 0x500 Enable UART (4 = enabled, 0 = disabled).
    volatile std::uint32_t UNUSED_MEM_9[1];   ///< 0x504 Reserved.
    volatile std::uint32_t PSEL_RTS;          ///< 0x508 Pin select for RTS (Request To Send).
    volatile std::uint32_t PSEL_TXD;          ///< 0x50C Pin select for TXD.
    volatile std::uint32_t PSEL_CTS;          ///< 0x510 Pin select for CTS (Clear To Send).
    volatile std::uint32_t PSEL_RXD;          ///< 0x514 Pin select for RXD.
    volatile std::uint32_t RXD;               ///< 0x518 RXD register (read-only, received byte).
    volatile std::uint32_t TXD;               ///< 0x51C TXD register (write-only, byte to send).
    volatile std::uint32_t UNUSED_MEM_10[1];  ///< 0x520 Reserved.
    volatile std::uint32_t BAUDRATE;          ///< 0x524 Baud rate (actual rate may differ slightly from nominal).
    volatile std::uint32_t UNUSED_MEM_11[17]; ///< 0x528 - 0x568 Reserved.
    volatile std::uint32_t CONFIG;            ///< 0x56C Configuration of parity, hardware flow control and stop bits.
  };

}
