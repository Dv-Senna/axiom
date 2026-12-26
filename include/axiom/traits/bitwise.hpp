#pragma once

#include <concepts>
#include <type_traits>


namespace axiom::traits {
	template <typename T>
	concept bitwise_iterable = std::unsigned_integral<T>;

	template <typename T>
	concept cvref_bitwise_iterable = bitwise_iterable<std::remove_cvref_t<T>>;


	template <typename T>
	concept bitwise_writtable = cvref_bitwise_iterable<T>
		&& std::is_lvalue_reference_v<T>
		&& !std::is_const_v<std::remove_reference_t<T>>;
}

