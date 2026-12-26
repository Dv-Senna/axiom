#include <cstdint>
#include <cstdlib>
#include <print>

#include <axiom/test.hpp>
#include <axiom/traits/bitwise.hpp>
#include <axiom/views/bitwise.hpp>
#include <ranges>


auto main(int, char**) -> int {
	std::uint8_t foo {12};
	std::print("(12)_10 = (");
	for (const auto bit : axiom::views::bitwiseReader(foo) | std::views::reverse)
		std::print("{}", static_cast<std::size_t> (!!bit));
	std::println(")_2");

	axiom::views::bitwiseWriter(foo)[1].flip();
	std::println("{}", foo);

	std::println("{}", axiom::get_hello_string());

	return EXIT_SUCCESS;
}
