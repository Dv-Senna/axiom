#pragma once

#include <type_traits>


namespace axiom::traits {
	template <typename T>
	concept pointer = std::is_pointer_v<T>;
}
