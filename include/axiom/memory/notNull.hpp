#pragma once

#include <memory>
#include <optional>
#include <type_traits>

#include "axiom/traits/pointer.hpp"


namespace axiom::memory {
	template <axiom::traits::pointer Ptr>
	class NotNull {
		public:
			using PointerType = Ptr;
			using ElementType = std::pointer_traits<Ptr>::element_type;
			using ReferenceType = std::add_lvalue_reference_t<Ptr>;

			constexpr ~NotNull() noexcept = default;

			constexpr NotNull(const NotNull&) noexcept = default;
			constexpr auto operator=(const NotNull&) noexcept -> NotNull& = default;
			constexpr NotNull(NotNull&&) noexcept = default;
			constexpr auto operator=(NotNull&&) noexcept -> NotNull& = default;


			static constexpr auto create(Ptr ptr) noexcept -> std::optional<NotNull<Ptr>> {
				if (ptr == nullptr)
					return std::nullopt;
				NotNull<Ptr> notNull {};
				notNull.m_ptr = ptr;
				return notNull;
			}

			static constexpr auto dangerously_unchecked_create(Ptr ptr) noexcept -> NotNull<Ptr> {
				NotNull<Ptr> notNull {};
				notNull.m_ptr = ptr;
				return notNull;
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
			constexpr NotNull() noexcept = default;

			Ptr m_ptr;
	};
}
