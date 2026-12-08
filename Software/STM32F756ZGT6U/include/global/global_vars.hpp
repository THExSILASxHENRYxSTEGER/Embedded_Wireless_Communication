#pragma once

#include <cstdint>

namespace global_vars
{
  // Basic numeral constants
  constexpr std::uint32_t ZERO         = 0;
  constexpr std::uint32_t ONE          = 1;
  constexpr std::uint32_t TWO          = 2;
  constexpr std::uint32_t THREE        = 3;
  constexpr std::uint32_t FOUR         = 4;
  constexpr std::uint32_t FIVE         = 5;
  constexpr std::uint32_t SIX          = 6;
  constexpr std::uint32_t SEVEN        = 7;
  constexpr std::uint32_t EIGHT        = 8;
  constexpr std::uint32_t NINE         = 9;
  constexpr std::uint32_t TEN          = 10;
  constexpr std::uint32_t ELEVEN       = 11;
  constexpr std::uint32_t TWELVE       = 12;
  constexpr std::uint32_t THIRTEEN     = 13;
  constexpr std::uint32_t FOURTEEN     = 14;
  constexpr std::uint32_t FIFTEEN      = 15;
  constexpr std::uint32_t SIXTEEN      = 16;
  constexpr std::uint32_t SEVENTEEN    = 17;
  constexpr std::uint32_t EIGHTEEN     = 18;
  constexpr std::uint32_t NINETEEN     = 19;
  constexpr std::uint32_t TWENTY       = 20;
  constexpr std::uint32_t TWENTY_ONE   = 21;  
  constexpr std::uint32_t TWENTY_TWO   = 22;
  constexpr std::uint32_t TWENTY_THREE = 23;
  constexpr std::uint32_t TWENTY_FOUR  = 24;
  constexpr std::uint32_t TWENTY_FIVE  = 25;
  constexpr std::uint32_t TWENTY_SIX   = 26;
  constexpr std::uint32_t TWENTY_SEVEN = 27;
  constexpr std::uint32_t TWENTY_EIGHT = 28;
  constexpr std::uint32_t TWENTY_NINE  = 29;
  constexpr std::uint32_t THIRTY       = 30;
  constexpr std::uint32_t THIRTY_ONE   = 31;
  constexpr std::uint32_t THIRTY_TWO   = 32;

  // Register size constants

  /** Eigth Size of a register */
  constexpr std::uint32_t EIGTH_REG_SZ = 4;
  /** Quarter Size of a register */
  constexpr std::uint32_t QUART_REG_SZ = 8;
  /** Half size of a register */
  constexpr std::uint32_t HALF_REG_SZ = 16;
  /** Size of a register */
  constexpr std::uint32_t REG_SZ = 32;
  
  /** Bit zero to be shifted */
  constexpr std::uint32_t BIT_0  = 1u << 0u;
  /** Bit one to be shifted */
  constexpr std::uint32_t BIT_1  = 1u << 1u;
  /** Bit two to be shifted */
  constexpr std::uint32_t BIT_2  = 1u << 2u;
  /** Bit three to be shifted */
  constexpr std::uint32_t BIT_3  = 1u << 3u;
  /** Bit four to be shifted */
  constexpr std::uint32_t BIT_4  = 1u << 4u;
  /** Bit five to be shifted */
  constexpr std::uint32_t BIT_5  = 1u << 5u;
  /** Bit six to be shifted */
  constexpr std::uint32_t BIT_6  = 1u << 6u;
  /** Bit seven to be shifted */
  constexpr std::uint32_t BIT_7  = 1u << 7u;
  /** Bit eight to be shifted */
  constexpr std::uint32_t BIT_8  = 1u << 8u;
  /** Bit nine to be shifted */
  constexpr std::uint32_t BIT_9  = 1u << 9u;
  /** Bit ten to be shifted */
  constexpr std::uint32_t BIT_10 = 1u << 10u;
  /** Bit eleven to be shifted */
  constexpr std::uint32_t BIT_11 = 1u << 11u;
  /** Bit twelve to be shifted */
  constexpr std::uint32_t BIT_12 = 1u << 12u;
  /** Bit thirteen to be shifted */
  constexpr std::uint32_t BIT_13 = 1u << 13u;
  /** Bit fourteen to be shifted */
  constexpr std::uint32_t BIT_14 = 1u << 14u;
  /** Bit fifteen to be shifted */
  constexpr std::uint32_t BIT_15 = 1u << 15u;
  /** Bit sixteen to be shifted */
  constexpr std::uint32_t BIT_16 = 1u << 16u;
  /** Bit seventeen to be shifted */
  constexpr std::uint32_t BIT_17 = 1u << 17u;
  /** Bit eighteen to be shifted */
  constexpr std::uint32_t BIT_18 = 1u << 18u;
  /** Bit nineteen to be shifted */
  constexpr std::uint32_t BIT_19 = 1u << 19u;
  /** Bit twenty to be shifted */
  constexpr std::uint32_t BIT_20 = 1u << 20u;
  /** Bit twenty one to be shifted */
  constexpr std::uint32_t BIT_21 = 1u << 21u;
  /** Bit twenty two to be shifted */
  constexpr std::uint32_t BIT_22 = 1u << 22u;
  /** Bit twenty three to be shifted */
  constexpr std::uint32_t BIT_23 = 1u << 23u;
  /** Bit twenty four to be shifted */
  constexpr std::uint32_t BIT_24 = 1u << 24u;
  /** Bit twenty five to be shifted */
  constexpr std::uint32_t BIT_25 = 1u << 25u;
  /** Bit twenty six to be shifted */
  constexpr std::uint32_t BIT_26 = 1u << 26u;
  /** Bit twenty seven to be shifted */
  constexpr std::uint32_t BIT_27 = 1u << 27u;
  /** Bit twenty eight to be shifted */
  constexpr std::uint32_t BIT_28 = 1u << 28u;
  /** Bit twenty nine to be shifted */
  constexpr std::uint32_t BIT_29 = 1u << 29u;
  /** Bit thirty to be shifted */
  constexpr std::uint32_t BIT_30 = 1u << 30u;
  /** Bit thirty one to be shifted */
  constexpr std::uint32_t BIT_31 = 1u << 31u;

  /** All ones of an Eigth Size of a register */
  constexpr std::uint32_t INV_EIGTH_REG = (BIT_0 << EIGTH_REG_SZ) - BIT_0;
  /** All ones of a Quarter Size of a register */
  constexpr std::uint32_t INV_QUART_REG = (BIT_0 << QUART_REG_SZ) - BIT_0;
  /** All ones of a Half size of a register */
  constexpr std::uint32_t INV_HALF_REG = (BIT_0 << HALF_REG_SZ) - BIT_0;
  /** All ones of a Size of a register */
  constexpr std::uint32_t INV_REG = ~BIT_0;

  /** Maximum length of a message to be sent and received */
  constexpr std::uint32_t MAX_INPUT_LEN = 512;
}