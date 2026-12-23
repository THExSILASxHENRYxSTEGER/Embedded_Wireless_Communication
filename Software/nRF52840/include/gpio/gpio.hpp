#pragma once

#include "global/addresses.hpp"
#include "gpio/gpio_bits.hpp"
#include "gpio/gpio_regs.hpp"

#include <cstdint>

namespace gpio
{
  class GPIO_PORT
  {
    public:

      /**
       * @brief Constructor of the GPIO port object.
       * @param port_address The address of the GPIO port.
       */
      GPIO_PORT(const std::uint32_t port_address);

      /**
       * @brief Pull up a pin.
       * @param pin The pin to pull up.
       */
       void pull_pin_up(GPIO_PINS pin);
     
       /**
        * @brief Pull down a pin.
        * @param pin The pin to pull down.
        */
       void pull_pin_down(GPIO_PINS pin);

      /**
       * @brief Default destruction of the GPIO port object.
       */
      ~GPIO_PORT() = default;

    private:
      
      /** GPIO port registers. */
      volatile GPIO_PORT_REGS* port_regs_;

      /**
       * @brief Pull a pin up or down.
       * @param pin The pin to pull up or down.
       * @param pull_up True to pull up, false to pull down.
       */
      void pull_pin_up_or_down(GPIO_PINS pin, bool pull_up);
  };

  /** GPIO Port 0 peripheral instance. */
  inline GPIO_PORT port_0(addresses::GPIO_PORT_0);
  /** GPIO Port 1 peripheral instance. */
  inline GPIO_PORT port_1(addresses::GPIO_PORT_1);
  
}