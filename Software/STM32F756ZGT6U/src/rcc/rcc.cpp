#include "rcc/rcc.hpp"
#include "utils/bit_manipultion.hpp"

namespace rcc 
{
    RCC::RCC(const std::uint32_t rcc_address)
    :
      rcc_regs_(reinterpret_cast<volatile RCC_REGS*>(rcc_address))
    {}
  
    void RCC::enable_PLL()
    {
        // Set PLL bit to one to enable the PLL
        set_bits(rcc_regs_->RCC_CR, static_cast<std::uint32_t>(RCC_CR::PLLON));

        // Wait for PLL to be ready
        while (!test_bits(rcc_regs_->RCC_CR, RCC_CR::PLLRDY));
    }
}