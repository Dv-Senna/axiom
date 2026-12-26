#pragma once

#include <meta>
#include <type_traits>
#include <utility>
#include <vector>


namespace axiom::traits {
	template <typename T>
	concept bitmask_enum = std::is_enum_v<T> && []() {
		std::vector<std::size_t> already_seen_positions {};
		template for (constexpr auto enumerator_value : std::define_static_array(std::meta::enumerators_of(^^T))) {
			const auto value {std::to_underlying([: enumerator_value :])};
		}
	} ();
}
