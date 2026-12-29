#pragma once

#include <concepts>
#include <exception>
#include <utility>

#include "axiom/traits/scope.hpp"
#include "axiom/traits/utils.hpp"


namespace axiom::scope {
	template <axiom::traits::scope_guard_callback T>
	class SuccessGuard final {
		public:
			SuccessGuard() = delete;
			SuccessGuard(const SuccessGuard&) = delete;
			auto operator=(const SuccessGuard&) -> SuccessGuard& = delete;
			SuccessGuard(SuccessGuard&&) = delete;
			auto operator=(SuccessGuard&&) -> SuccessGuard& = delete;

			constexpr SuccessGuard(axiom::traits::scope_guard_callback auto&& func)
				noexcept(axiom::traits::nothrow_forwardable<decltype(func)>)
				requires (std::constructible_from<T, axiom::traits::forward_type_t<decltype(func)>>
					&& std::is_nothrow_invocable_v<decltype(func)>
				)
			:
				m_func {std::forward<decltype(func)> (func)},
				m_uncaught_exception_count {std::uncaught_exceptions()}
			{}
			[[deprecated("Using a throwing callback is not recommended as it will be called in a destructor")]]
			constexpr SuccessGuard(axiom::traits::scope_guard_callback auto&& func)
				noexcept(axiom::traits::nothrow_forwardable<decltype(func)>)
				requires (std::constructible_from<T, axiom::traits::forward_type_t<decltype(func)>>
					&& !std::is_nothrow_invocable_v<decltype(func)>
				)
			:
				m_func {std::forward<decltype(func)> (func)},
				m_uncaught_exception_count {std::uncaught_exceptions()}
			{}

			constexpr ~SuccessGuard() noexcept {
				if (std::uncaught_exceptions() <= m_uncaught_exception_count)
					m_func();
			}


		private:
			T m_func;
			int m_uncaught_exception_count;
	};

	template <typename T>
	SuccessGuard(T&&) -> SuccessGuard<T>;
}
