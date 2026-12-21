#pragma once

#include <memory>
#include <type_traits>
#include <utility>

#include "axiom/assert.hpp"
#include "axiom/traits/pointer.hpp"


namespace axiom::ownership {
	template <axiom::traits::pointer Ptr>
	class Owned final {
		public:
			using PointerType = Ptr;
			using ElementType = std::pointer_traits<Ptr>::element_type;
			using ReferenceType = std::add_lvalue_reference_t<ElementType>;

			constexpr Owned() noexcept : m_ptr {nullptr} {}

			Owned(const Owned&) = delete;
			auto operator=(const Owned&) -> Owned& = delete;

			constexpr Owned(Owned&& owned) noexcept : m_ptr {std::move(owned.m_ptr)} {
				owned.m_ptr = nullptr;
			}
			constexpr auto operator=(Owned&& owned) noexcept -> Owned& {
				AXIOM_ASSERT(m_ptr == nullptr, "Ownership was not released before overwritting");
				m_ptr = owned.m_ptr;
				owned.m_ptr = nullptr;
				return *this;
			}

			constexpr explicit Owned(const Ptr ptr) noexcept : m_ptr {ptr} {}

		#if NDEBUG
			constexpr ~Owned() noexcept = default;
		#else
			constexpr ~Owned() noexcept {
				AXIOM_ASSERT(m_ptr == nullptr, "Ownership was not released in the lifetime of the pointer");
			}
		#endif


			constexpr auto operator==(std::nullptr_t) const noexcept -> bool {
				return m_ptr == nullptr;
			}

			constexpr explicit operator bool() const noexcept {
				return !!m_ptr;
			}

			constexpr auto get() const noexcept -> Ptr {
				return m_ptr;
			}

			[[nodiscard]]
			constexpr auto release() const noexcept -> Ptr {
				const Ptr ptr {m_ptr};
				m_ptr = nullptr;
				return ptr;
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
