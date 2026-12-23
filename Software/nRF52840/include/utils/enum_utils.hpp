#pragma once

#include <cstdint>
#include <concepts>
#include <type_traits>

/**
 * @brief Converts an enumeration value to its underlying integral type.
 *
 * @tparam E Enumeration type.
 * @param e Enumeration value.
 * @return The underlying integral representation of @p e.
 */
template<typename E>
constexpr auto to_underlying(E e)
{
  return static_cast<std::underlying_type_t<E>>(e);
}

/**
 * @brief Concept that ensures that @tp E is from an enum of underlying type uint32_t.
 * 
 * @tparam E Enumeration type.
 */
template<typename E>
concept RegisterEnum = std::is_enum_v<E> && std::same_as<std::underlying_type_t<E>, std::uint32_t>;

/**
 * @brief Performs a bitwise OR between two enumeration values.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Left-hand operand.
 * @param rhs Right-hand operand.
 * @return The bitwise OR of @p lhs and @p rhs.
 */
template<RegisterEnum E>
constexpr std::underlying_type_t<E> operator|(E lhs, E rhs)
{
  return static_cast<std::underlying_type_t<E>>(to_underlying(lhs) | to_underlying(rhs));
}

/**
 * @brief Performs a bitwise OR between two different enumeration values.
 * 
 * @tparam E1 Enumeration type 1.
 * @tparam E2 Enumeration type 2.
 * @param lhs Left hand enumeration type 1.
 * @param rhs Right hand enumeration type 2.
 * @return constexpr std::underlying_type_t<E1>  The ORed value of the two underlying enumeration types
 */
template<RegisterEnum E1, RegisterEnum E2>
constexpr std::underlying_type_t<E1> operator|(E1 lhs, E2 rhs)
{
  return static_cast<std::underlying_type_t<E1>>(to_underlying(lhs) | to_underlying(rhs));
}

/**
 * @brief Performs a bitwise OR between on uint32_t and one enumeration value.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Left-hand operand.
 * @param rhs Right-hand operand.
 * @return The bitwise OR of @p lhs and @p rhs.
 */
template<RegisterEnum E>
constexpr std::uint32_t operator|(std::uint32_t lhs, E rhs)
{
  return lhs | to_underlying(rhs);
}

/**
 * @brief Performs a bitwise OR between on one enumeration and one uint32_t value.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Left-hand operand.
 * @param rhs Right-hand operand.
 * @return The bitwise OR of @p lhs and @p rhs.
 */
template<RegisterEnum E>
constexpr std::uint32_t operator|(E lhs, std::uint32_t rhs)
{
  return to_underlying(lhs) | rhs;
}

/**
 * @brief OR operation on one enumeration type and a char on the right hand side.
 * 
 * @tparam E The enumeration type
 * @param lhs The enumeration typed variable to be tansformed back to the underlying.
 * @param rhs The char value.
 * @return constexpr char The returned value, as a char.
 */
template<RegisterEnum E>
constexpr char operator|(E lhs, char rhs)
{
  return to_underlying(lhs) | rhs;
}

/**
 * @brief OR operation on one char and an enumeration type on the right hand side.
 * 
 * @tparam E The enumeration type
 * @param lhs The char value. 
 * @param rhsThe enumeration typed variable to be tansformed back to the underlying.
 * @return constexpr char The returned value, as a char.
 */
template<RegisterEnum E>
constexpr char operator|(char lhs, E rhs)
{
  return lhs | to_underlying(rhs);
}

/**
 * @brief Performs an in-place bitwise OR assignment.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Left-hand operand.
 * @param rhs Right-hand operand.
 * @return Reference to @p lhs.
 */
template<RegisterEnum E>
constexpr E& operator|=(E& lhs, E rhs)
{
  lhs = lhs | rhs;
  return lhs;
}

/**
 * @brief Sets the bits specified by an enumeration value in a memory-mapped register.
 *
 * Intended for use with volatile hardware registers.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Reference to the hardware register.
 * @param rhs Bit mask to set.
 * @return Reference to @p lhs.
 */
template<RegisterEnum E>
volatile std::uint32_t& operator|=(volatile std::uint32_t& lhs, E rhs)
{
  lhs = lhs | to_underlying(rhs);
  return lhs;
}

/**
 * @brief Multiplies an enumeration value by an unsigned integer.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param rhs Enumeration value.
 * @param lhs Unsigned integer.
 * @return The multiplication result.
 */
template<RegisterEnum E>
constexpr std::uint32_t operator*(E lhs, const std::uint32_t rhs)
{
  return to_underlying(lhs) * rhs;
}

/**
 * @brief Multiplies an enumeration value by an unsigned integer.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Unsigned integer.
 * @param rhs Enumeration value.
 * @return The multiplication result.
 */
template<RegisterEnum E>
constexpr std::uint32_t operator*(const std::uint32_t lhs, E rhs)
{
  return lhs * to_underlying(rhs);
}

/**
 * @brief Left-shifts an enumeration value.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Enumeration value.
 * @param rhs Number of bit positions.
 * @return The shifted value.
 */
template<RegisterEnum E>
constexpr std::underlying_type_t<E> operator<<(E lhs, const std::uint32_t rhs)
{
  return to_underlying(lhs) << rhs;
}

/**
 * @brief Left-shifts an unsigned integer by an enumeration value.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Unsigned integer.
 * @param rhs Enumeration value specifying the shift amount.
 * @return The shifted value.
 */
template<RegisterEnum E>
constexpr std::underlying_type_t<E> operator<<(const std::uint32_t lhs, E rhs)
{
  return lhs << to_underlying(rhs);
}

/**
 * @brief Left-shifts one enumeration value by another.
 *
 * @tparam E1 Left-hand enumeration type.
 * @tparam E2 Right-hand enumeration type.
 * @param lhs Enumeration value to shift.
 * @param rhs Enumeration value specifying the shift amount.
 * @return The shifted value.
 */
template<RegisterEnum E1, RegisterEnum E2>
constexpr std::uint32_t operator<<(E1 lhs, E2 rhs)
{
  return to_underlying(lhs) << to_underlying(rhs);
}

/**
 * @brief Right-shifts an enumeration value.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Enumeration value.
 * @param rhs Number of bit positions.
 * @return The shifted value.
 */
template<RegisterEnum E>
constexpr std::underlying_type_t<E> operator>>(E lhs, const std::uint32_t rhs)
{
  return to_underlying(lhs) >> rhs;
}

/**
 * @brief Right-shifts an unsigned integer by an enumeration value.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Unsigned integer.
 * @param rhs Enumeration value specifying the shift amount.
 * @return The shifted value.
 */
template<RegisterEnum E>
constexpr std::underlying_type_t<E> operator>>(const std::uint32_t lhs, E rhs)
{
  return lhs >> to_underlying(rhs);
}

/**
 * @brief Right-shifts one enumeration value by another.
 *
 * @tparam E1 Left-hand enumeration type.
 * @tparam E2 Right-hand enumeration type.
 * @param lhs Enumeration value to shift.
 * @param rhs Enumeration value specifying the shift amount.
 * @return The shifted value.
 */
template<RegisterEnum E1, RegisterEnum E2>
constexpr std::uint32_t operator>>(E1 lhs, E2 rhs)
{
  return to_underlying(lhs) >> to_underlying(rhs);
}


/**
 * @brief Subtract two enum types from one another.
 *
 * @tparam E1 Left-hand enumeration type.
 * @tparam E2 Right-hand enumeration type.
 * @param lhs Enumeration value to subtract from.
 * @param rhs Enumeration value to be subtracted.
 * @return The subtracted value.
 */
template<RegisterEnum E1, RegisterEnum E2>
constexpr std::uint32_t operator-(const E1& lhs, const E2& rhs)
{
  return to_underlying(lhs) - to_underlying(rhs);
}

/**
 * @brief Performs an in-place division operation.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Left-hand operand.
 * @param rhs Right-hand operand.
 * @return Reference to @p lhs.
 */
template<RegisterEnum E>
constexpr std::underlying_type_t<E> operator/(E lhs, std::uint32_t rhs)
{
  return to_underlying(lhs) / rhs;
}

/**
 * @brief Performs an in-place modulo operation.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Left-hand operand.
 * @param rhs Right-hand operand.
 * @return Reference to @p lhs.
 */
template<RegisterEnum E>
constexpr std::underlying_type_t<E> operator%(E lhs, std::uint32_t rhs)
{
  return to_underlying(lhs) % rhs;
}

template<RegisterEnum E>
constexpr std::underlying_type_t<E> operator~(const E lhs)
{
  return ~to_underlying(lhs);
}

/**
 * @brief Compares an enumeration value with an unsigned integer.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Enumeration value.
 * @param rhs Unsigned integer.
 * @return True when the underlying value of @p lhs is greater than @p rhs.
 */
template<RegisterEnum E>
constexpr bool operator>(E lhs, std::uint32_t rhs)
{
  return to_underlying(lhs) > rhs;
}

/**
 * @brief Compares an unsigned integer with an enumeration value.
 *
 * @tparam E Enumeration type with a std::uint32_t underlying type.
 * @param lhs Unsigned integer.
 * @param rhs Enumeration value.
 * @return True when @p lhs is greater than the underlying value of @p rhs.
 */
template<RegisterEnum E>
constexpr bool operator>(std::uint32_t lhs, E rhs)
{
  return lhs > to_underlying(rhs);
}

/**
 * @brief Compares two enumeration values by their underlying integral values.
 *
 * @tparam E1 Left-hand enumeration type.
 * @tparam E2 Right-hand enumeration type.
 * @param lhs Left-hand enumeration value.
 * @param rhs Right-hand enumeration value.
 * @return True when the underlying value of @p lhs is greater than that of @p rhs.
 */
template<RegisterEnum E1, RegisterEnum E2>
constexpr bool operator>(E1 lhs, E2 rhs)
{
  return to_underlying(lhs) > to_underlying(rhs);
}

/**
 * @brief Equality operator of two enumeration values.
 *
 * @tparam E1 Left-hand enumeration type.
 * @tparam E2 Right-hand enumeration type.
 * @return True when the underlying value of @p lhs is equal to that of @p rhs.
 */
template<RegisterEnum E1, RegisterEnum E2>
constexpr bool operator == (E1 lhs, E2 rhs)
{
  return to_underlying(lhs) == to_underlying(rhs);
}

/**
 * @brief Equality operator of two enumeration values.
 *
 * @tparam std::uint32_t Left-hand enumeration type.
 * @tparam E2 Right-hand enumeration type.
 * @return True when the underlying value of @p lhs is equal to that of @p rhs.
 */
template<RegisterEnum E1>
constexpr bool operator == (std::uint32_t lhs, E1 rhs)
{
  return lhs == to_underlying(rhs);
}

/**
 * @brief Equality operator of two enumeration values.
 *
 * @tparam E1 Left-hand enumeration type.
 * @tparam std::uint32_t Right-hand enumeration type.
 * @return True when the underlying value of @p lhs is equal to that of @p rhs.
 */
template<RegisterEnum E1>
constexpr bool operator == (E1 lhs, std::uint32_t rhs)
{
  return to_underlying(lhs) == rhs;
}

/**
 * @brief Inequality operator of two enumeration values.
 *
 * @tparam E1 Left-hand enumeration type.
 * @tparam E2 Right-hand enumeration type.
 * @return True when the underlying value of @p lhs is equal to that of @p rhs.
 */
 template<RegisterEnum E1, RegisterEnum E2>
 constexpr bool operator != (E1 lhs, E2 rhs)
 {
   return to_underlying(lhs) != to_underlying(rhs);
 }
 
 /**
  * @brief Inequality operator of two enumeration values.
  *
  * @tparam std::uint32_t Left-hand enumeration type.
  * @tparam E2 Right-hand enumeration type.
  * @return True when the underlying value of @p lhs is equal to that of @p rhs.
  */
 template<RegisterEnum E1>
 constexpr bool operator != (std::uint32_t lhs, E1 rhs)
 {
   return lhs != to_underlying(rhs);
 }
 
 /**
  * @brief Inequality operator of two enumeration values.
  *
  * @tparam E1 Left-hand enumeration type.
  * @tparam std::uint32_t Right-hand enumeration type.
  * @return True when the underlying value of @p lhs is equal to that of @p rhs.
  */
 template<RegisterEnum E1>
 constexpr bool operator != (E1 lhs, std::uint32_t rhs)
 {
   return to_underlying(lhs) != rhs;
 }

/**
 * @brief Concept that ensures that @tp E is from an enum of underlying type uint64_t.
 * 
 * @tparam E Enumeration type.
 */
template<typename E>
concept RegisterEnum64 = std::is_enum_v<E> && std::same_as<std::underlying_type_t<E>, std::uint64_t>;

/**
 * @brief Performs a bitwise OR between an enumeration value and a uint64_t value.
 *
 * @tparam E Enumeration type with a std::uint64_t underlying type.
 * @param lhs Enumeration value.
 * @param rhs uint64_t value.
 * @return The bitwise OR of @p lhs and @p rhs.
 */
template<RegisterEnum64 E1, RegisterEnum64 E2>
constexpr std::uint64_t operator|(E1 lhs, E2 rhs)
{
  return to_underlying(lhs) | to_underlying(rhs);
}

/**
 * @brief Performs a bitwise OR between an enumeration value and a uint64_t value.
 *
 * @tparam E Enumeration type with a std::uint64_t underlying type.
 * @param lhs Enumeration value.
 * @param rhs uint64_t value.
 * @return The bitwise OR of @p lhs and @p rhs.
 */
template<RegisterEnum64 E>
constexpr std::uint64_t operator|(std::uint64_t lhs, E rhs)
{
  return lhs | to_underlying(rhs);
}


/**
 * @brief Performs a bitwise OR between an enumeration value and a uint64_t value.
 *
 * @tparam E Enumeration type with a std::uint64_t underlying type.
 * @param lhs Enumeration value.
 * @param rhs uint64_t value.
 * @return The bitwise OR of @p lhs and @p rhs.
 */
template<RegisterEnum64 E>
constexpr std::uint64_t operator | (E lhs, std::uint64_t rhs)
{
  return to_underlying(lhs) | rhs;
}