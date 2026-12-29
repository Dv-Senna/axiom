#pragma once

#include <concepts>
#include <type_traits>

#include "axiom/traits/utils.hpp"


namespace axiom::traits {
	template <typename T>
	concept scope_guard_callback = std::invocable<T>
		&& std::same_as<std::invoke_result_t<T>, void>
		&& axiom::traits::forwardable<T>;
}
