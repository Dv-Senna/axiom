#pragma once

#include <algorithm>
#include <concepts>
#include <meta>
#include <type_traits>
#include <utility>
#include <vector>

#include "axiom/views/bitwise.hpp"


namespace axiom::traits {
	template <typename T>
	concept bitmask_enum = std::is_enum_v<T> && std::unsigned_integral<std::underlying_type_t<T>> && []() {
		std::vector<std::size_t> already_seen_positions {};
		template for (constexpr auto enumerator_value : std::define_static_array(std::meta::enumerators_of(^^T))) {
			const auto value {std::to_underlying([: enumerator_value :])};
			const auto bits {axiom::views::bitwiseReader(value)};
			const std::size_t one_bit_count {std::ranges::fold_left(bits, 0uz,
				[](std::size_t sum, bool value) {return sum + static_cast<std::size_t> (value);}
			)};
			if (one_bit_count != 1uz)
				return false;
			const auto position {static_cast<std::size_t> (
				std::ranges::find(bits.begin(), bits.end(), true) - bits.begin()
			)};
			if (std::ranges::contains(already_seen_positions, position))
				return false;
			already_seen_positions.push_back(position);
		}
		return true;
	} ();
}
