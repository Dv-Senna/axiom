#pragma once

#include <concepts>
#include <utility>

#include "axiom/traits/scope.hpp"
#include "axiom/traits/utils.hpp"


namespace axiom::scope {
	template <axiom::traits::scope_guard_callback T>
	class Guard final {
		public:
			Guard() = delete;
			Guard(const Guard&) = delete;
			auto operator=(const Guard&) -> Guard& = delete;
			Guard(Guard&&) = delete;
			auto operator=(Guard&&) -> Guard& = delete;

			constexpr Guard(axiom::traits::scope_guard_callback auto&& func)
				noexcept(axiom::traits::nothrow_forwardable<decltype(func)>)
				requires (std::constructible_from<T, axiom::traits::forward_type_t<decltype(func)>>
					&& std::is_nothrow_invocable_v<decltype(func)>
				)
			:
				m_func {std::forward<decltype(func)> (func)}
			{}
			[[deprecated("Using a throwing callback is not recommended as it will be called in a destructor")]]
			constexpr Guard(axiom::traits::scope_guard_callback auto&& func)
				noexcept(axiom::traits::nothrow_forwardable<decltype(func)>)
				requires (std::constructible_from<T, axiom::traits::forward_type_t<decltype(func)>>
					&& !std::is_nothrow_invocable_v<decltype(func)>
				)
			:
				m_func {std::forward<decltype(func)> (func)}
			{}

			constexpr ~Guard() noexcept {
				m_func();
			}


		private:
			T m_func;
	};

	template <typename T>
	Guard(T&&) -> Guard<T>;
}
