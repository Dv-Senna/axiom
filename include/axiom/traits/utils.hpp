#pragma once

#include <concepts>
#include <type_traits>
#include <utility>


namespace axiom::traits {
	template <typename T>
	struct type_constant {
		using type = T;
	};


	template <typename T>
	using forward_type_t = decltype(std::forward<T> (std::declval<T> ()));


	template <typename T>
	concept forwardable = std::is_lvalue_reference_v<forward_type_t<T>>
		|| std::movable<T>
		|| std::copyable<T>;

	template <typename T>
	concept nothrow_forwardable = forwardable<T> && (
		std::is_lvalue_reference_v<forward_type_t<T>>
		|| std::is_nothrow_move_constructible_v<T>
		|| std::is_nothrow_copy_constructible_v<T>
	);
}
