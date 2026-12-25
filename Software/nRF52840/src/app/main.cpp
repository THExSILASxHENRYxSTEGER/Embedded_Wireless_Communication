#include "gpio/gpio.hpp"
#include "input_buffer/input_buffer.hpp"
#include "uart/uart.hpp"

#include <cstdint> 

int main()
{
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
  
  input_buffer::ib.fill("Hello, World!");

  uart::uart.send_string(input_buffer::ib);

  return 0;
}