#include "global/global_vars.hpp"
#include "input_buffer/input_buffer.hpp"
#include "uart/uart.hpp"
#include "utils/bit_manipulation.hpp"

namespace uart
{

  UART::UART(std::uint32_t uart_address)
  : 
    uart_regs_(reinterpret_cast<volatile UART_REGS*>(uart_address))
  {}

  void UART::init(
    BAUDRATE baud_rate, 
    UART_PSEL_PIN tx_pin, 
    UART_PSEL_PORT tx_port, 
    UART_PSEL_PIN rx_pin, 
    UART_PSEL_PORT rx_port
  )
  {
    // Set the baud rate
    clear_bits(uart_regs_->BAUDRATE, global_vars::INV_REG);
    set_bits(uart_regs_->BAUDRATE, baud_rate);

    // Set the TX pin and port
    clear_bits(uart_regs_->PSEL_TXD, global_vars::INV_QUART_REG >> global_vars::TWO);
    set_bits(uart_regs_->PSEL_TXD, tx_pin | tx_port);
    clear_bits(uart_regs_->PSEL_TXD, UART_PSEL_CONNECT::CONNECTED);

    // Set the RX pin and port 
    clear_bits(uart_regs_->PSEL_RXD, global_vars::INV_QUART_REG >> global_vars::TWO);
    set_bits(uart_regs_->PSEL_RXD, rx_pin | rx_port);
    clear_bits(uart_regs_->PSEL_RXD, UART_PSEL_CONNECT::CONNECTED);

    // Enable the UART
    set_bits(uart_regs_->ENABLE, UART_ENABLE::ENABLED);
  }

  void UART::send_byte(std::uint8_t byte)
  {
    // Write the byte to the TXD register
    uart_regs_->TXD = static_cast<std::uint32_t>(byte);

    // Wait for the TXDRDY event
    while(!test_bits(uart_regs_->EVENTS_TXDRDY, UART_EVENT::GENERATED));

    // Clear the TXDRDY event
    clear_bits(uart_regs_->EVENTS_TXDRDY, UART_EVENT::GENERATED);
  }

  void UART::send_string(const char* str)
  {
    // Start the TX task
    set_bits(uart_regs_->TASKS_STARTTX, UART_TASK::TRIGGER);

    // Push bytes into the TXD register
    for (std::uint32_t i = 0; str[i] != '\0'; i++)
      send_byte(
        static_cast<std::uint8_t>(str[i])
      );

    // Stop the TX task
    set_bits(uart_regs_->TASKS_STOPTX, UART_TASK::TRIGGER);
  }

  void UART::send_string(
    input_buffer::INPUT_BUFFER<global_vars::MAX_INPUT_LEN>& ib
  )
  {
    // Start the TX task
    set_bits(uart_regs_->TASKS_STARTTX, UART_TASK::TRIGGER);

    // Push bytes into the TXD register
    for (std::uint32_t i = 0; i < ib.size(); i++)
      send_byte(
        static_cast<std::uint8_t>(ib[i])
      );

    // Stop the TX task
    set_bits(uart_regs_->TASKS_STOPTX, UART_TASK::TRIGGER);
  }

  void UART::enable_receiver()
  {
    // Enable RX interrupts
    set_bits(uart_regs_->INTENSET, UART_INTEN::RXDRDY);

    // Start the RX task
    set_bits(uart_regs_->TASKS_STARTRX, UART_TASK::TRIGGER);
  }

  bool UART::recv_byte(
    input_buffer::INPUT_BUFFER<global_vars::MAX_INPUT_LEN>& ib
  )
  {
    // Wait for the RXDRDY event
    while(!test_bits(uart_regs_->EVENTS_RXDRDY, UART_EVENT::GENERATED));

    // Clear the RXDRDY event
    clear_bits(uart_regs_->EVENTS_RXDRDY, UART_EVENT::GENERATED);

    // Get the byte
    char c = static_cast<char>(uart_regs_->RXD);

    // Check if the byte is the end of the string
    if (c == '\0')
    {
      // The transfer is complete
      return true;
    } else {
      // Push the byte into the input buffer
      ib.push_back(c);
    }

    // The transfer is not complete
    return false;
  }

}