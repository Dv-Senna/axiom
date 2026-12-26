#pragma once

#include <compare>
#include <cstddef>
#include <iterator>
#include <limits>
#include <memory>
#include <ranges>
#include <type_traits>
#include <utility>

#include "axiom/traits/bitwise.hpp"
#include "axiom/traits/utils.hpp"


namespace axiom::ranges {
	template <axiom::traits::bitwise_writtable T>
	class BitwiseViewValueModifier {
		template<axiom::traits::cvref_bitwise_iterable> friend class BitwiseViewIterator;
		using ValueType = std::add_pointer_t<std::remove_reference_t<T>>;
		using MaskType = std::remove_cvref_t<T>;

		public:
			BitwiseViewValueModifier() = delete;
			constexpr BitwiseViewValueModifier(const BitwiseViewValueModifier&) noexcept = default;
			constexpr auto operator=(const BitwiseViewValueModifier&) noexcept -> BitwiseViewValueModifier& = default;
			constexpr BitwiseViewValueModifier(BitwiseViewValueModifier&&) noexcept = default;
			constexpr auto operator=(BitwiseViewValueModifier&&) noexcept -> BitwiseViewValueModifier& = default;
			constexpr ~BitwiseViewValueModifier() noexcept = default;

			constexpr auto operator=(const bool value) noexcept -> BitwiseViewValueModifier& {
				const auto mask {static_cast<MaskType> (static_cast<MaskType> (1) << m_index)};
				if (value)
					*m_value |= mask;
				else
					*m_value &= ~mask;
				return *this;
			}

			constexpr explicit operator bool() const noexcept {
				return !!((*m_value >> m_index) & static_cast<MaskType> (1));
			}

			constexpr auto operator==(const bool value) noexcept -> bool {
				return !!*this == value;
			}

			constexpr auto flip() noexcept -> void {
				*this = !*this;
			}

		private:
			constexpr BitwiseViewValueModifier(ValueType value, std::size_t index) noexcept :
				m_index {index},
				m_value {value}
			{}

			std::size_t m_index;
			ValueType m_value;
	};


	template <axiom::traits::cvref_bitwise_iterable T>
	class BitwiseViewIterator final {
		template <axiom::traits::cvref_bitwise_iterable> friend class BitwiseView;

		template <typename U>
		struct value_type_selector : axiom::traits::type_constant<bool> {};
		template <axiom::traits::bitwise_writtable U>
		struct value_type_selector<U> : axiom::traits::type_constant<BitwiseViewValueModifier<U>> {};

		public:
			using iterator_category = std::random_access_iterator_tag;
			using iterator_concept = std::random_access_iterator_tag;
			using value_type = typename value_type_selector<T>::type;
			using difference_type = std::ptrdiff_t;

			constexpr BitwiseViewIterator() noexcept = default;
			constexpr BitwiseViewIterator(const BitwiseViewIterator&) noexcept = default;
			constexpr auto operator=(const BitwiseViewIterator&) noexcept -> BitwiseViewIterator& = default;
			constexpr BitwiseViewIterator(BitwiseViewIterator&&) noexcept = default;
			constexpr auto operator=(BitwiseViewIterator&&) noexcept -> BitwiseViewIterator& = default;
			constexpr ~BitwiseViewIterator() noexcept = default;

			constexpr auto operator==(const BitwiseViewIterator& other) const noexcept -> bool {
				return m_value == other.m_value && m_index == other.m_index;
			}
			constexpr auto operator<=>(const BitwiseViewIterator& other) const noexcept -> std::strong_ordering {
				if (m_value != other.m_value)
					return m_value <=> other.m_value;
				return m_index <=> other.m_index;
			}

			constexpr auto operator*() const noexcept -> value_type {
				if constexpr (traits::bitwise_writtable<T>) {
					return BitwiseViewValueModifier<T> {m_value, m_index};
				}
				else {
					return !!((m_value >> m_index) & static_cast<std::remove_cvref_t<T>> (1));
				}
			}

			constexpr auto operator++() noexcept -> BitwiseViewIterator& {
				++m_index;
				return *this;
			}
			constexpr auto operator++(int) noexcept -> BitwiseViewIterator {
				auto tmp {*this};
				++*this;
				return tmp;
			}

			constexpr auto operator--() noexcept -> BitwiseViewIterator& {
				--m_index;
				return *this;
			}
			constexpr auto operator--(int) noexcept -> BitwiseViewIterator {
				auto tmp {*this};
				--*this;
				return tmp;
			}

			constexpr auto operator+=(const difference_type n) noexcept -> BitwiseViewIterator& {
				m_index += n;
				return *this;
			}
			constexpr auto operator-=(const difference_type n) noexcept -> BitwiseViewIterator& {
				m_index -= n;
				return *this;
			}

			constexpr auto operator-(const BitwiseViewIterator& other) const noexcept -> difference_type {
				return m_index - other.m_index;
			}

			constexpr auto operator[](const difference_type n) const noexcept -> value_type {
				return *(*this + n);
			}


		private:
			using StoredValueType = std::conditional_t<axiom::traits::bitwise_writtable<T>,
				std::add_pointer_t<std::remove_cvref_t<T>>,
				std::remove_cvref_t<T>
			>;

			constexpr BitwiseViewIterator(const StoredValueType value, std::size_t index) noexcept :
				m_value {value},
				m_index {index}
			{}

			StoredValueType m_value;
			std::size_t m_index;
	};

	template <typename T>
	constexpr auto operator+(BitwiseViewIterator<T> it, const typename BitwiseViewIterator<T>::difference_type n)
		noexcept -> BitwiseViewIterator<T>
	{
		return it += n;
	}
	template <typename T>
	constexpr auto operator+(const typename BitwiseViewIterator<T>::difference_type n, BitwiseViewIterator<T> it)
		noexcept -> BitwiseViewIterator<T>
	{
		return it += n;
	}
	template <typename T>
	constexpr auto operator-(BitwiseViewIterator<T> it, const typename BitwiseViewIterator<T>::difference_type n)
		noexcept -> BitwiseViewIterator<T>
	{
		return it -= n;
	}

	static_assert(std::random_access_iterator<BitwiseViewIterator<std::size_t>>);
	static_assert(std::random_access_iterator<BitwiseViewIterator<const std::size_t>>);
	static_assert(std::random_access_iterator<BitwiseViewIterator<std::size_t&>>);
	static_assert(std::random_access_iterator<BitwiseViewIterator<const std::size_t&>>);


	namespace internals {
		template <axiom::traits::cvref_bitwise_iterable T>
		struct bitwise_view_parameter : axiom::traits::type_constant<std::remove_cvref_t<T>> {};

		template <axiom::traits::bitwise_writtable T>
		struct bitwise_view_parameter<T>
			: axiom::traits::type_constant<std::add_lvalue_reference_t<std::remove_cvref_t<T>>> {};
	}

	template <axiom::traits::cvref_bitwise_iterable T>
	class BitwiseView final : public std::ranges::view_interface<BitwiseView<T>> {
		static constexpr std::size_t SIZE = std::numeric_limits<std::remove_cvref_t<T>>::digits;

		public:
			BitwiseView() = delete;
			constexpr BitwiseView(const BitwiseView&) noexcept = default;
			constexpr auto operator=(const BitwiseView&) noexcept -> BitwiseView& = default;
			constexpr BitwiseView(BitwiseView&&) noexcept = default;
			constexpr auto operator=(BitwiseView&&) noexcept -> BitwiseView& = default;
			constexpr ~BitwiseView() noexcept = default;

			constexpr BitwiseView(auto&& value) noexcept requires (axiom::traits::bitwise_writtable<T>)
				: m_value {std::addressof(std::forward<decltype(value)> (value))}
			{}
			constexpr BitwiseView(auto&& value) noexcept requires (!axiom::traits::bitwise_writtable<T>)
				: m_value {std::forward<decltype(value)>(value)}
			{}

			constexpr auto size() const noexcept -> std::size_t {
				return SIZE;
			}

			constexpr auto begin() noexcept -> BitwiseViewIterator<T> {
				return BitwiseViewIterator<T> {m_value, 0uz};
			}
			constexpr auto end() noexcept -> BitwiseViewIterator<T> {
				return BitwiseViewIterator<T> {m_value, SIZE};
			}

			constexpr auto begin() const noexcept -> BitwiseViewIterator<const T> {
				return BitwiseViewIterator<const T> {m_value, 0uz};
			}
			constexpr auto end() const noexcept -> BitwiseViewIterator<const T> {
				return BitwiseViewIterator<const T> {m_value, SIZE};
			}

		private:
			BitwiseViewIterator<T>::StoredValueType m_value;
	};

	template <typename T>
	BitwiseView(T&&) -> BitwiseView<std::conditional_t<axiom::traits::bitwise_writtable<T>,
		std::add_lvalue_reference_t<std::remove_cvref_t<T>>,
		std::remove_cvref_t<T>
	>>;

	static_assert(std::ranges::random_access_range<BitwiseView<std::size_t>>);
	static_assert(std::ranges::random_access_range<BitwiseView<std::size_t&>>);
}

namespace axiom::views {
	constexpr auto bitwise(axiom::traits::cvref_bitwise_iterable auto&& bitfield) noexcept {
		return axiom::ranges::BitwiseView{std::forward<decltype(bitfield)> (bitfield)};
	}
}
