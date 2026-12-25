#pragma once

#include "global/addresses.hpp"
#include "uart/uart_regs.hpp"
#include "uart/uart_bits.hpp"

#include <cstdint>

namespace uart
{
  class UART
  {
    public:

      /** @brief Constructor takes the address of the UART peripheral and initializes the UART instance.
       *  @param uart_address The address of the UART peripheral.
       *  @return The UART instance.
       */
      UART(std::uint32_t uart_address);

      /** @brief Initializes the UART peripheral.
       *  @param baud_rate The baud rate to use.
       *  @param tx_pin The pin to use for the TX line.
       *  @param tx_port The port to use for the TX line.
       *  @param rx_pin The pin to use for the RX line.
       *  @param rx_port The port to use for the RX line.
       */
      void init(BAUDRATE baud_rate, UART_PSEL_PIN tx_pin, UART_PSEL_PORT tx_port, UART_PSEL_PIN rx_pin, UART_PSEL_PORT rx_port);

      /** @brief Send a string over the UART.
       *  @param str The string to send.
       */
      void send_string(const char* str);

      /** @brief Send a string over the UART.
       *  @param ib The input buffer to send.
       */
      void send_string(input_buffer::INPUT_BUFFER<global_vars::MAX_INPUT_LEN>& ib);

      /** @brief Destructor. */
      ~UART() = default;

    private:

      /** @brief The UART peripheral registers to manipulate. */
      volatile UART_REGS* uart_regs_;
      
      /** @brief Read a byte from the UART FIFO.
       *  @param byte The byte to receive.
       */
      void recv_byte(std::uint8_t byte);

      /** @brief Push a byte into the UART FIFO.
       *  @param byte The byte to send.
       */
      void send_byte(std::uint8_t byte);  

    };

  /** The UART instance. */
  inline UART uart(addresses::UART);
}