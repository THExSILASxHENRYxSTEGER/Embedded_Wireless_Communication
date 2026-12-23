/**
 * @file bit_manipulation.hpp
 * @brief Helper functions for bit manipulation.
 */
#pragma once

#include <cstdint>
#include <concepts>
#include <type_traits>

#include "utils/enum_utils.hpp"

/**
 * @brief Analogue of |= on a volatile unsigned 32 bit registers.
 *
 * @param reg The The volatile unsigned 32 bit register to be manipulated.
 * @param bits The unsigned 32 bit bits to be set.
 */
inline void set_bits(volatile std::uint32_t& reg, std::uint32_t bits)
{
  reg = reg | bits;
}

/**
 * @brief Analogue of |= on enum type registers.
 *
 * @param reg The volatile unsigned 32 bit register to be manipulated.
 * @param bits The enum type bits to be set.
 */
template<RegisterEnum E>
inline void set_bits(volatile std::uint32_t& reg, E bits)
{
  reg = reg | to_underlying(bits);
}

/**
 * @brief Analogue of |= on an non-volatile unsigned 32 bit registers.
 *
 * @param reg The The unsigned 32 bit register to be manipulated.
 * @param bits The unsigned 32 bit bits to be set.
 */
 inline void set_bits(std::uint32_t& reg, std::uint32_t bits)
 {
   reg = reg | bits;
 }
 
/**
 * @brief Analogue of |= on enum type registers.
 *
 * @param reg The non-volatile unsigned 32 bit register to be manipulated.
 * @param bits The enum type bits to be set.
 */
 template<RegisterEnum E>
 inline void set_bits(std::uint32_t& reg, E bits)
 {
   reg = reg | to_underlying(bits);
 }

/**
 * @brief Analogue of |= on regular unsigned 64 bit registers.
 *
 * @param reg The register to be manipulated.
 * @param bits The bits to be set.
 */
inline void set_bits(volatile std::uint64_t& reg, std::uint64_t bits)
{
  reg = reg | bits;
}

/**
 * @brief Analogue of |= on regular unsigned 32 bit registers with additional rc_w1 bits.
 *
 * @param reg The register to be manipulated.
 * @param The enum type bits to be set.
 * @param The enum type rc_w1 bits which should stay the same and hence need to be masked out.
 */
template<RegisterEnum E>
inline void set_bits_rc_w1(volatile std::uint32_t& reg, E bits, E rc_w1_bits)
{
  reg = (reg & ~to_underlying(rc_w1_bits)) | to_underlying(bits);
}

/**
 * @brief Analogue of |= on regular unsigned 32 bit registers with additional rc_w1 bits.
 *
 * @param reg The register to be manipulated.
 * @param The enum type bits to be set.
 * @param The enum type rc_w1 bits which should stay the same and hence need to be masked out.
 */
template<RegisterEnum E>
inline void set_bits_rc_w1(volatile std::uint32_t& reg, std::uint32_t bits, E rc_w1_bits)
{
  reg = (reg & ~to_underlying(rc_w1_bits)) | bits;
}

/**
 * @brief Analogue of |= on regular unsigned 32 bit registers with additional rc_w1 bits.
 *
 * @param reg The register to be manipulated.
 * @param The enum type bits to be set.
 * @param The rc_w1 bitswhich should stay the same and hence need to be masked out.
 */
template<RegisterEnum E>
inline void set_bits_rc_w1(volatile std::uint32_t& reg, E bits, std::uint32_t rc_w1_bits)
{
  reg = (reg & ~rc_w1_bits) | to_underlying(bits);
}

/**
 * @brief Analogue of |= on regular unsigned 32 bit registers with additional rc_w1 bits.
 *
 * @param reg The register to be manipulated.
 * @param bits The bits to be set.
 * @param The rc_w1 which should stay the same and hence need to be masked out.
 */
inline void set_bits_rc_w1(volatile std::uint32_t& reg, std::uint32_t bits, std::uint32_t rc_w1_bits)
{
  reg = (reg & ~rc_w1_bits) | bits;
}

/**
 * @brief Analogue of &= ~mask on regular unsigned 32 bit registers.
 *
 * @param reg The register to be manipulated.
 * @param bits The bits to be inverted and set.
 */
inline void clear_bits(volatile std::uint32_t& reg, std::uint32_t bits)
{
  reg = reg & ~bits;
}

/**
 * @brief Analogue of &= ~mask on enum type registers.
 *
 * @param reg The enum type register to be manipulated.
 * @param bits The bits to be inverted and set.
 */
template<RegisterEnum E>
inline void clear_bits(volatile std::uint32_t& reg, E bits)
{
  reg = reg & ~to_underlying(bits);
}

/**
 * @brief Analogue of &= ~mask on enum type registers.
 *
 * @param reg The enum type register to be manipulated.
 * @param bits The bits to be inverted and set.
 */
template<RegisterEnum E>
inline void clear_bits_rc_w1(volatile std::uint32_t& reg, E bits, E rc_w1_bits)
{
  reg = (reg & ~to_underlying(rc_w1_bits)) & ~to_underlying(bits);
}

/**
 * @brief Analogue of &= ~mask on enum type registers.
 *
 * @param reg The enum type register to be manipulated.
 * @param bits The bits to be inverted and set.
 */
template<RegisterEnum E>
inline void clear_bits_rc_w1(volatile std::uint32_t& reg, E bits, std::uint32_t rc_w1_bits)
{
  reg = (reg & ~rc_w1_bits) & ~to_underlying(bits);
}

/**
 * @brief Analogue of &= ~mask on enum type registers.
 *
 * @param reg The enum type register to be manipulated.
 * @param bits The bits to be inverted and set.
 */
template<RegisterEnum E>
inline void clear_bits_rc_w1(volatile std::uint32_t& reg, std::uint32_t bits, E rc_w1_bits)
{
  reg = (reg & ~to_underlying(rc_w1_bits)) & ~bits;
}

/**
 * @brief Analogue of &= ~mask on enum type registers.
 *
 * @param reg The enum type register to be manipulated.
 * @param bits The bits to be inverted and set.
 */
template<RegisterEnum E>
inline void clear_bits_rc_w1(volatile std::uint32_t& reg, std::uint32_t bits, std::uint32_t rc_w1_bits)
{
  reg = (reg & ~rc_w1_bits) & ~bits;
}

/**
 * @brief Analogue of ^= (i.e. toggle bits).
 *
 * @param reg The register to be manipulated.
 * @param bits The bits to be toggled.
 */
inline void toggle_bits(volatile std::uint32_t& reg, std::uint32_t bits)
{
  reg = reg ^ bits;
}

/**
 * @brief Analogue of ^= (i.e. toggle bits) on enum type registers.
 *
 * @param reg The enum type register to be manipulated.
 * @param bits The bits to be toggled.
 */
template<RegisterEnum E>
inline void toggle_bits(volatile std::uint32_t& reg, E bits)
{
  reg = reg ^ to_underlying(bits);
}

/**
 * @brief Read only test to see if a bit is set within a register.
 *
 * @param reg The register to be checked.
 * @param bits The bits to be checked.
 */
inline bool test_bits(volatile std::uint32_t& reg, std::uint32_t bits)
{
  return (reg & bits) == bits;
}

/**
 * @brief Read only test to see if a bit is set within an enum type register.
 *
 * @param reg The enum type register to be checked.
 * @param bits The bits to be checked.
 */template<RegisterEnum E>
inline bool test_bits(volatile std::uint32_t& reg, E bits)
{
  return (reg & to_underlying(bits)) == to_underlying(bits);
}
