#include "gpio/gpio.hpp"
#include "input_buffer/input_buffer.hpp"
#include "nvic/nvic.hpp"
#include "uart/uart.hpp"

#include <cstdint> 

int main()
{
  // Enable the UART interrupt
  nvic::nvic.NVIC_EnableIRQ(nvic::IRQn::UART);

  // Pull up the UART TX pin
  gpio::port_1.pull_pin_up(gpio::GPIO_PINS::PIN11);
  // Pull up the UART RX pin
  gpio::port_1.pull_pin_up(gpio::GPIO_PINS::PIN12);

  // Initialize the UART
  uart::uart.init(
    uart::BAUDRATE::BAUD_9600,
    uart::UART_PSEL_PIN::PIN11,
    uart::UART_PSEL_PORT::PORT1,
    uart::UART_PSEL_PIN::PIN12,
    uart::UART_PSEL_PORT::PORT1
  );

  // Enable the receiver
  uart::uart.enable_receiver();

  // Reading and sending strings over the UART happens in the UART_Handler

  while (true);

  return 0;
}