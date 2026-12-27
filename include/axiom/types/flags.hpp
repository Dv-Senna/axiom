#pragma once

#include <algorithm>
#include <concepts>
#include <functional>
#include <meta>
#include <ranges>
#include <type_traits>

#include "axiom/traits/bitmaskEnum.hpp"


namespace axiom::types {
	template <axiom::traits::bitmask_enum T>
	class Flags final {
		public:
			using ValueType = std::make_unsigned_t<std::underlying_type_t<T>>;

			constexpr Flags() noexcept = default;
			constexpr Flags(const Flags&) noexcept = default;
			constexpr auto operator=(const Flags&) noexcept -> Flags& = default;
			constexpr Flags(Flags&&) noexcept = default;
			constexpr auto operator=(Flags&&) noexcept -> Flags& = default;
			constexpr ~Flags() noexcept = default;

			constexpr Flags(std::same_as<T> auto ...flags) noexcept requires (sizeof...(flags) >= 1uz) :
				m_value {(static_cast<ValueType> (flags) | ...)}
			{}

			constexpr auto operator==(const Flags& other) const noexcept -> bool {
				return m_value == other.m_value;
			}

			constexpr auto has(const T flag) const noexcept -> bool {
				return !!(m_value & static_cast<ValueType> (flag));
			}

			constexpr auto has(std::ranges::viewable_range auto&& range) -> bool
				requires std::same_as<std::remove_cvref_t<std::ranges::range_value_t<decltype(range)>>, T>
			{
				return std::ranges::fold_left_first(range
					| std::views::transform([this](const T& value) {return this->has(value);}),
					std::logical_and<bool> {}
				).value_or(false);
			}

			constexpr auto add(const T flag) noexcept -> Flags& {
				m_value |= static_cast<ValueType> (flag);
				return *this;
			}

			constexpr auto remove(const T flag) noexcept -> Flags& {
				m_value &= ~static_cast<ValueType> (flag);
				return *this;
			}

			constexpr auto set(const T flag, const bool value) noexcept -> Flags& {
				if (value)
					this->add(flag);
				else
					this->remove(flag);
				return *this;
			}

			constexpr auto toggle(const T flag) noexcept -> Flags& {
				this->set(flag, !this->has(flag));
				return *this;
			}

			constexpr auto get_underlying() const noexcept -> ValueType {
				return m_value;
			}


			constexpr auto operator&=(const Flags& other) noexcept -> Flags& {
				m_value &= other.m_value;
				return *this;
			}
			constexpr auto operator&=(const T flag) noexcept -> Flags& {
				m_value &= static_cast<ValueType> (flag);
				return *this;
			}

			constexpr auto operator|=(const Flags& other) noexcept -> Flags& {
				m_value |= other.m_value;
				return *this;
			}
			constexpr auto operator|=(const T flag) noexcept -> Flags& {
				m_value |= static_cast<ValueType> (flag);
				return *this;
			}

			constexpr auto operator^=(const Flags& other) noexcept -> Flags& {
				m_value ^= other.m_value;
				return *this;
			}
			constexpr auto operator^=(const T flag) noexcept -> Flags& {
				m_value ^= static_cast<ValueType> (flag);
				return *this;
			}


		private:
			ValueType m_value;
	};


	template <typename T>
	constexpr auto operator&(Flags<T> lhs, const Flags<T>& rhs) noexcept -> Flags<T> {
		return lhs &= rhs;
	}
	template <typename T>
	constexpr auto operator&(Flags<T> lhs, const T rhs) noexcept -> Flags<T> {
		return lhs &= rhs;
	}
	template <typename T>
	constexpr auto operator&(const T lhs, Flags<T> rhs) noexcept -> Flags<T> {
		return rhs &= lhs;
	}

	template <typename T>
	constexpr auto operator|(Flags<T> lhs, const Flags<T>& rhs) noexcept -> Flags<T> {
		return lhs |= rhs;
	}
	template <typename T>
	constexpr auto operator|(Flags<T> lhs, const T rhs) noexcept -> Flags<T> {
		return lhs |= rhs;
	}
	template <typename T>
	constexpr auto operator|(const T lhs, Flags<T> rhs) noexcept -> Flags<T> {
		return rhs |= lhs;
	}

	template <typename T>
	constexpr auto operator^(Flags<T> lhs, const Flags<T>& rhs) noexcept -> Flags<T> {
		return lhs ^= rhs;
	}
	template <typename T>
	constexpr auto operator^(Flags<T> lhs, const T rhs) noexcept -> Flags<T> {
		return lhs ^= rhs;
	}
	template <typename T>
	constexpr auto operator^(const T lhs, Flags<T> rhs) noexcept -> Flags<T> {
		return rhs ^= lhs;
	}

	template <typename T>
	constexpr auto operator~(Flags<T> flags) noexcept -> Flags<T> {
		template for (constexpr auto enumerator : std::define_static_array(std::meta::enumerators_of(^^T))) {
			flags.toggle([: enumerator :]);
		}
		return flags;
	}


	namespace operators::flags::or_ {
		template <typename T>
		requires axiom::traits::bitmask_enum<T> && std::is_scoped_enum_v<T>
		constexpr auto operator|(const T lhs, const T rhs) noexcept -> Flags<T> {
			return Flags{lhs, rhs};
		}
	}
}
