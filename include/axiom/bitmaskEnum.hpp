#pragma once

#include <algorithm>
#include <meta>
#include <ranges>
#include <span>
#include <vector>

#include "axiom/traits/bitmaskEnum.hpp"


namespace axiom {
	template <axiom::traits::bitmask_enum T>
	consteval auto get_ordered_reflected_flags_from_enum() noexcept -> std::vector<std::meta::info> {
		std::vector enumerators {std::from_range, std::views::zip(
			std::meta::enumerators_of(^^T),
			std::meta::enumerators_of(^^T) 
				| std::views::transform([](std::meta::info value) {return std::meta::extract<T> (value);})
		)};
		(void)std::ranges::sort(enumerators, {}, [](const auto value) {return std::get<1uz> (value);});
		return std::vector{std::from_range, enumerators
			| std::views::transform([](const auto value) {return std::get<0uz> (value);})
		};
	}

	template <axiom::traits::bitmask_enum T>
	consteval auto get_ordered_flags_from_enum() noexcept -> std::span<const T> {
		return std::define_static_array(get_ordered_reflected_flags_from_enum<T> ()
			| std::views::transform([](const auto value) {return std::meta::extract<T> (value);})
		);
	}
}
