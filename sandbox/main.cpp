#include <cstdlib>
#include <print>

#include <axiom/test.hpp>


auto main(int, char**) -> int {
	std::println("{}", axiom::get_hello_string());

	return EXIT_SUCCESS;
}
