#include "gpio/gpio.hpp"

#include <cstdint> 

int main()
{
  gpio::port_1.pull_pin_up(GPIO_PINS::PIN11);

  std::uint32_t h = 0;
  
  return 0;
}