/**
 * @file addresses.hpp
 * @brief File that saves all the physical memory addresses to instantiate preripheral registers.
 */
 #pragma once

 #include <cstdint>
 
 /**
  * 
  * @namespace addresses
  * @brief All physical peripheral memory addresses of the STM32F756ZGT6U.
  * 
  */
 namespace addresses
 {
 
  /**
   * @brief GPIO physical hardware register addresses
   */
  constexpr std::uint32_t GPIO_PORT_0 = 0x50000000;
  constexpr std::uint32_t GPIO_PORT_1 = 0x50000300;

  /**
   * @brief NVIC cortex M7 physical hardware register addresses
   * 
   */
   constexpr std::uint32_t NVIC = 0xE000E100;

  /**
   * @brief RADIO physical hardware register addresses
   */
   constexpr std::uint32_t RADIO = 0x40001000;

  /**
   * @brief UART physical hardware register addresses
   */
  constexpr std::uint32_t UART = 0x40002000;

  /**
   * @brief UARTE physical hardware register addresses
   */
  constexpr std::uint32_t UARTE_0 = 0x40002000;
  constexpr std::uint32_t UARTE_1 = 0x40028000;

}