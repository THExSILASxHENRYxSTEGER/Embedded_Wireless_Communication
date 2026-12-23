#include "global/global_vars.hpp"
#include "gpio/gpio.hpp"
#include "gpio/gpio_bits.hpp"
#include "utils/bit_manipulation.hpp"

namespace gpio
{
  GPIO_PORT::GPIO_PORT(std::uint32_t port_address) 
  : 
    port_regs_(reinterpret_cast<volatile GPIO_PORT_REGS*>(port_address))
  {}

  void GPIO_PORT::pull_pin_up(GPIO_PINS pin)
  {
    pull_pin_up_or_down(pin, true);
  }

  void GPIO_PORT::pull_pin_down(GPIO_PINS pin)
  {
    pull_pin_up_or_down(pin, false);
  }
  
  void GPIO_PORT::pull_pin_up_or_down(GPIO_PINS pin, bool pull_up)
  {
    if (pull_up)
    {
      // Drive pin high
      set_bits(port_regs_->OUT, global_vars::ONE << pin);
      set_bits(
        port_regs_->PIN_CNF[static_cast<std::uint32_t>(pin)],
        GPIO_PIN_CNF_PULL::PULLUP
      );
    }
    else
    {
      // Drive pin low
      set_bits(port_regs_->OUTCLR, global_vars::ONE << pin);
      set_bits(
        port_regs_->PIN_CNF[static_cast<std::uint32_t>(pin)],
        GPIO_PIN_CNF_PULL::PULLDOWN
      );
    }
  }

}