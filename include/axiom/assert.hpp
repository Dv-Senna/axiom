#pragma once

#include <cstdlib>
#include <debugging>
#include <print>
#include <source_location>
#include <string_view>


namespace axiom {
	constexpr auto assert(
		const bool cond,
		const std::string_view cond_as_string,
		const std::string_view message,
		std::source_location location = std::source_location::current()
	) -> void {
		if (cond)
			return;

		std::println("axiom assert '{}' failed in '{}', at '{}:{}' : {}",
			cond_as_string,
			location.function_name(),
			location.file_name(),
			location.line(),
			message
		);

		std::breakpoint_if_debugging();
		std::abort();
	}

#ifdef NDEBUG
	#define AXIOM_ASSERT(cond, message)
#else
	#define AXIOM_STRINGIFY_(...) #__VA_ARGS__
	#define AXIOM_STRINGIFY(...) AXIOM_STRINGIFY_(__VA_ARGS__)
	#define AXIOM_ASSERT(cond, message) ::axiom::assert(cond, AXIOM_STRINGIFY(cond), message)
#endif
}
