#pragma once

#include <memory>
#include <type_traits>

#include "axiom/traits/pointer.hpp"


namespace axiom::ownership {
	template <axiom::traits::pointer Ptr>
	class Borrowed final {
		public:
			using PointerType = Ptr;
			using ElementType = std::pointer_traits<Ptr>::element_type;
			using ReferenceType = std::add_lvalue_reference_t<ElementType>;

			constexpr Borrowed() noexcept : m_ptr {nullptr} {}
			constexpr ~Borrowed() noexcept = default;

			constexpr Borrowed(const Borrowed&) noexcept = default;
			constexpr auto operator=(const Borrowed&) noexcept -> Borrowed& = default;
			constexpr Borrowed(Borrowed&&) noexcept = default;
			constexpr auto operator=(Borrowed&&) noexcept -> Borrowed& = default;

			constexpr explicit Borrowed(Ptr ptr) noexcept : m_ptr {ptr} {}


			constexpr auto operator==(std::nullptr_t) const noexcept -> bool {
				return m_ptr == nullptr;
			}

			constexpr explicit operator bool() const noexcept {
				return !!m_ptr;
			}

			constexpr auto get() const noexcept -> Ptr {
				return m_ptr;
			}

			constexpr auto operator*() const noexcept -> ReferenceType requires (!std::is_void_v<ElementType>) {
				return *m_ptr;
			}

			constexpr auto operator->() const noexcept -> Ptr {
				return m_ptr;
			}


		private:
			Ptr m_ptr;
	};
}
