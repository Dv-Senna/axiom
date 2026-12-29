#include "axiom/scope/errorGuard.hpp"
#include "axiom/scope/guard.hpp"
#include "axiom/scope/successGuard.hpp"
#include "axiom/types/endian.hpp"
#include <bit>
#include <cassert>
#include <concepts>
#include <cstdint>
#include <cstdlib>
#include <print>
#include <ranges>
#include <utility>

#include <axiom/bitmaskEnum.hpp>
#include <axiom/test.hpp>
#include <axiom/traits/bitmaskEnum.hpp>
#include <axiom/traits/bitwise.hpp>
#include <axiom/types/flags.hpp>
#include <axiom/views/bitwise.hpp>
#include <axiom/views/flags.hpp>


enum class Bitmask : std::size_t {
	eBit0 = 0b01,
	eBit10 = 0b10000000000,
	eBit1 = 0b10,
};
static_assert(axiom::traits::bitmask_enum<Bitmask>);

enum class NonBitmask : std::size_t {
	eBit0 = 0b01,
	eBit1 = 0b10,
	eBit10 = 0b10010000000
};
static_assert(!axiom::traits::bitmask_enum<NonBitmask>);

enum class NonBitmask2 : std::size_t {
	eBit0 = 0b00,
	eBit1 = 0b10,
	eBit10 = 0b10000000000
};
static_assert(!axiom::traits::bitmask_enum<NonBitmask2>);

enum class NonBitmask3 : std::size_t {
	eBit0 = 0b01,
	eBit1 = 0b01,
	eBit10 = 0b10000000000
};
static_assert(!axiom::traits::bitmask_enum<NonBitmask3>);


auto main(int, char**) -> int {
	std::println("Unsorted enumerators of Bitmask :");
	template for (constexpr auto enumerator_value : std::define_static_array(std::meta::enumerators_of(^^Bitmask))) {
		std::println("\t{}", std::meta::display_string_of(enumerator_value));
	}

	std::println("Sorted enumerators of Bitmask :");
	template for (constexpr auto enumerator_value : std::define_static_array(axiom::get_ordered_reflected_flags_from_enum<Bitmask> ())) {
		std::println("\t{}", std::meta::display_string_of(enumerator_value));
	}

	std::println("Sorted enumerators of Bitmask (runtime value) :");
	for (const auto value : axiom::get_ordered_flags_from_enum<Bitmask> ()) {
		std::println("\t{:b}", std::to_underlying(value));
	}
	std::println("");

	std::uint8_t foo {12};
	std::print("(12)_10 = (");
	for (const auto bit : axiom::views::bitwiseReader(foo) | std::views::reverse) {
		std::print("{}", static_cast<std::size_t> (!!bit));
	}
	std::println(")_2");

	axiom::views::bitwiseWriter(foo)[1].flip();
	std::println("{}", foo);


	axiom::types::Flags<Bitmask> flags {Bitmask::eBit1, Bitmask::eBit10};
	assert(!flags.has(Bitmask::eBit0));
	assert(flags.has(Bitmask::eBit1));
	assert(flags.has(Bitmask::eBit10));

	std::println("Flags in {:b} :", flags.get_underlying());
	for (const auto flag : axiom::views::flagsReader(flags)) {
		std::println("\t{:b}", std::to_underlying(flag));
	}

	flags = ~flags;

	assert(flags.has(Bitmask::eBit0));
	assert(!flags.has(Bitmask::eBit1));
	assert(!flags.has(Bitmask::eBit10));

	std::println("Flags in {:b} :", flags.get_underlying());
	for (const auto flag : axiom::views::flagsReader(flags)) {
		std::println("\t{:b}", std::to_underlying(flag));
	}

	for (auto flag : axiom::views::flagsWriter(flags) | std::views::reverse) {
		flag.flip();
	}

	assert(!flags.has(Bitmask::eBit0));
	assert(flags.has(Bitmask::eBit1));
	assert(flags.has(Bitmask::eBit10));

	std::println("Flags in {:b} :", flags.get_underlying());
	for (const auto flag : axiom::views::flagsReader(flags)) {
		std::println("\t{:b}", std::to_underlying(flag));
	}


	std::uint16_t endian_value {0x1234};
	axiom::types::Endian<std::uint16_t, std::endian::native> native_endian {endian_value};
	axiom::types::Endian<std::uint16_t, std::endian::little> little_endian {endian_value};
	axiom::types::Endian<std::uint16_t, std::endian::big> big_endian {endian_value};
	std::println("native endian : {:x}", native_endian.get());
	std::println("little endian : {:x}", little_endian.get());
	std::println("big endian : {:x}", big_endian.get());

	void* ptr_endian_value {(void*)0x0123456789abcdef};
	axiom::types::Endian<void*, std::endian::native> ptr_native_endian {ptr_endian_value};
	axiom::types::Endian<void*, std::endian::little> ptr_little_endian {ptr_endian_value};
	axiom::types::Endian<void*, std::endian::big> ptr_big_endian {ptr_endian_value};
	std::println("ptr native endian : {}", ptr_native_endian.get());
	std::println("ptr little endian : {}", ptr_little_endian.get());
	std::println("ptr big endian : {}", ptr_big_endian.get());


	{
		axiom::scope::Guard _ {[] noexcept {
			std::println("Scope guard");
		}};

		axiom::scope::SuccessGuard _ {[] noexcept {
			std::println("Success!");
		}};

		axiom::scope::ErrorGuard _ {[] noexcept {
			std::println("No error (never printed)");
		}};
	}

	try {
		axiom::scope::Guard _ {[] noexcept {
			std::println("Error scope guard");
		}};

		axiom::scope::SuccessGuard _ {[] noexcept {
			std::println("No success :,(  (never printed)");
		}};

		axiom::scope::ErrorGuard _ {[] noexcept {
			std::println("Error!");
		}};

		throw 0;
	}
	catch (...) {}


	std::println("{}", axiom::get_hello_string());

	return EXIT_SUCCESS;
}
