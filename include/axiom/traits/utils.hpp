#pragma once

#include <utility>


namespace axiom::traits {
	template <typename T>
	struct type_constant {
		using type = T;
	};


	template <typename T>
	using forward_type_t = decltype(std::forward<T> (std::declval<T> ()));
}
