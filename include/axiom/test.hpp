#pragma once

#include <string_view>


namespace axiom {
	consteval auto get_hello_string() noexcept -> std::string_view {
		return "Hello from axiom !";
	}
}
