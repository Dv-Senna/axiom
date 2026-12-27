#pragma once

#include <ranges>

#include "axiom/traits/bitmaskEnum.hpp"
#include "axiom/types/flags.hpp"
#include "axiom/views/bitwise.hpp"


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
