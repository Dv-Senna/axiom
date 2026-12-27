#pragma once

#include <ranges>

#include "axiom/traits/bitmaskEnum.hpp"
#include "axiom/types/flags.hpp"
#include "axiom/views/bitwise.hpp"


namespace axiom::ranges {
	template <axiom::traits::bitmask_enum T>
	class FlagsWritterViewValueModifier final {
		template <axiom::traits::bitmask_enum> friend class FlagsWritterViewIterator;

		public:
			FlagsWritterViewValueModifier() = delete;
			constexpr FlagsWritterViewValueModifier(const FlagsWritterViewValueModifier&) noexcept = default;
			constexpr auto operator=(const FlagsWritterViewValueModifier&) noexcept -> FlagsWritterViewValueModifier&
				= default;
			constexpr FlagsWritterViewValueModifier(FlagsWritterViewValueModifier&&) noexcept = default;
			constexpr auto operator=(FlagsWritterViewValueModifier&&) noexcept -> FlagsWritterViewValueModifier&
				= default;

			constexpr auto operator=(const bool value) noexcept -> FlagsWritterViewValueModifier& {
				m_flags->set(m_currentFlag, value);
				return *this;
			}

			constexpr explicit operator bool() const noexcept {
				return m_flags->has(m_currentFlag);
			}

			constexpr auto operator==(const bool value) noexcept -> bool {
				return !!*this == value;
			}

			constexpr auto flip() noexcept -> void {
				*this = !*this;
			}

		private:
			constexpr FlagsWritterViewValueModifier(axiom::types::Flags<T>* const flags, const T flag) noexcept :
				m_flags {flags},
				m_currentFlag {flag}
			{}

			axiom::types::Flags<T>* m_flags;
			T m_currentFlag;
	};


	template <axiom::traits::bitmask_enum T>
	class FlagsWritterViewIterator final {
		template <axiom::traits::bitmask_enum> friend class FlagsWritterView;

		public:
	};


	template <axiom::traits::bitmask_enum T>
	class FlagsWritterView final : std::ranges::view_interface<FlagsWritterView<T>> {
		public:

	};
}

namespace axiom::views {
	template <axiom::traits::bitmask_enum T>
	constexpr auto flagsReader(const axiom::types::Flags<T> flags) noexcept -> auto {
		return axiom::views::bitwiseReader(flags.get_underlying())
			| std::views::enumerate
			| std::views::filter([](const auto value) {return std::get<1uz> (value);})
			| std::views::transform([](const auto value) {
				return static_cast<T> (static_cast<typename decltype(flags)::ValueType> (1) << std::get<0uz> (value));
			});
	}
}
