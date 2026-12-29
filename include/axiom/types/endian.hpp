#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <concepts>
#include <cstddef>
#include <type_traits>


namespace axiom::types {
	template <typename T, std::endian ENDIANNESS = std::endian::native>
	requires std::is_scalar_v<T>
	class Endian final {
		public:
			constexpr Endian() noexcept = default;
			constexpr Endian(const Endian&) noexcept = default;
			constexpr auto operator=(const Endian&) noexcept -> Endian& = default;
			constexpr Endian(Endian&&) noexcept = default;
			constexpr auto operator=(Endian&&) noexcept -> Endian& = default;
			constexpr ~Endian() noexcept = default;

			constexpr explicit Endian(const T value) noexcept :
				m_value {convert_to_right_endianness(value)}
			{}
			constexpr auto operator=(const T value) noexcept -> Endian& {
				m_value = convert_to_right_endianness(value);
				return *this;
			}

			constexpr auto get() const noexcept -> T {
				return m_value;
			}

			template <std::convertible_to<T> U, std::endian FROM_ENDIANNESS>
			static constexpr auto from(const Endian<U, FROM_ENDIANNESS> endian) noexcept -> Endian {
				const U otherValue = Endian<U, FROM_ENDIANNESS>::convert_to_native_endianness(endian.get());
				return Endian{static_cast<T> (otherValue)};
			}


		private:
			constexpr static auto reverse_bytes(const T value) noexcept -> T {
				if constexpr (std::integral<T>)
					return std::byteswap(value);
				else {
					auto byte_representation {std::bit_cast<std::array<std::byte, sizeof(T)>> (value)};
					std::ranges::reverse(byte_representation);
					return std::bit_cast<T> (byte_representation);
				}
			}

			constexpr static auto convert_to_right_endianness(const T value) noexcept -> T {
				if constexpr (std::endian::native == std::endian::little) {
					if constexpr (ENDIANNESS == std::endian::big)
						return reverse_bytes(value);
					else
						return value;
				}
				else if constexpr (std::endian::native == std::endian::big) {
					if constexpr (ENDIANNESS == std::endian::little)
						return reverse_bytes(value);
					else
						return value;
				}
				else
					return value;
			}

			constexpr static auto convert_to_native_endianness(const T value) noexcept -> T {
				if constexpr (ENDIANNESS == std::endian::little && std::endian::native != std::endian::little)
					return reverse_bytes(value);
				else if constexpr (ENDIANNESS == std::endian::big && std::endian::native != std::endian::big)
					return reverse_bytes(value);
				else
					return value;
			}

			T m_value;
	};
}
