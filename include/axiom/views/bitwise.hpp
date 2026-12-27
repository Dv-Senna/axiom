#pragma once

#include <compare>
#include <cstddef>
#include <iterator>
#include <limits>
#include <ranges>
#include <type_traits>
#include <utility>

#include "axiom/traits/bitwise.hpp"
#include "axiom/traits/utils.hpp"


namespace axiom::ranges {
	template <axiom::traits::bitwise_writable T>
	class BitwiseWriterViewValueModifier {
		template<axiom::traits::cvref_bitwise_iterable, bool> friend class BitwiseViewIterator;
		using ValueType = std::add_pointer_t<std::remove_reference_t<T>>;
		using MaskType = std::remove_cvref_t<T>;

		public:
			BitwiseWriterViewValueModifier() = delete;
			constexpr BitwiseWriterViewValueModifier(const BitwiseWriterViewValueModifier&) noexcept = default;
			constexpr auto operator=(const BitwiseWriterViewValueModifier&) noexcept -> BitwiseWriterViewValueModifier&
				= default;
			constexpr BitwiseWriterViewValueModifier(BitwiseWriterViewValueModifier&&) noexcept = default;
			constexpr auto operator=(BitwiseWriterViewValueModifier&&) noexcept -> BitwiseWriterViewValueModifier&
				= default;
			constexpr ~BitwiseWriterViewValueModifier() noexcept = default;

			constexpr auto operator=(const bool value) noexcept -> BitwiseWriterViewValueModifier& {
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

			constexpr auto operator==(const bool value) const noexcept -> bool {
				return !!*this == value;
			}

			constexpr auto flip() noexcept -> void {
				*this = !*this;
			}

		private:
			constexpr BitwiseWriterViewValueModifier(ValueType value, std::size_t index) noexcept :
				m_index {index},
				m_value {value}
			{}

			std::size_t m_index;
			ValueType m_value;
	};


	namespace internals {
		template <typename T, bool WRITER>
		struct bitwise_view_iterator_value_type_selector : axiom::traits::type_constant<bool> {};
		template <typename T>
		struct bitwise_view_iterator_value_type_selector<T, true>
			: axiom::traits::type_constant<BitwiseWriterViewValueModifier<T>> {};
	}

	template <axiom::traits::cvref_bitwise_iterable T, bool WRITER>
	class BitwiseViewIterator final {
		template <axiom::traits::cvref_bitwise_iterable> friend class BitwiseReaderView;
		template <axiom::traits::bitwise_writable> friend class BitwiseWriterView;

		public:
			using iterator_category = std::random_access_iterator_tag;
			using iterator_concept = std::random_access_iterator_tag;
			using value_type = typename internals::bitwise_view_iterator_value_type_selector<T, WRITER>::type;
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
				if constexpr (WRITER) {
					return BitwiseWriterViewValueModifier<T> {m_value, m_index};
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
			using StoredValueType = std::conditional_t<WRITER,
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

	template <typename T, bool WRITER>
	constexpr auto operator+(
		BitwiseViewIterator<T, WRITER> it,
		const typename BitwiseViewIterator<T, WRITER>::difference_type n
	)
		noexcept -> BitwiseViewIterator<T, WRITER>
	{
		return it += n;
	}
	template <typename T, bool WRITER>
	constexpr auto operator+(
		const typename BitwiseViewIterator<T, WRITER>::difference_type n,
		BitwiseViewIterator<T, WRITER> it
	)
		noexcept -> BitwiseViewIterator<T, WRITER>
	{
		return it += n;
	}
	template <typename T, bool WRITER>
	constexpr auto operator-(
		BitwiseViewIterator<T, WRITER> it,
		const typename BitwiseViewIterator<T, WRITER>::difference_type n
	)
		noexcept -> BitwiseViewIterator<T, WRITER>
	{
		return it -= n;
	}


	template <typename T>
	using BitwiseReaderViewIterator = BitwiseViewIterator<T, false>;
	template <typename T>
	using BitwiseWriterViewIterator = BitwiseViewIterator<T, true>;

	static_assert(std::random_access_iterator<BitwiseReaderViewIterator<std::size_t>>);
	static_assert(std::random_access_iterator<BitwiseReaderViewIterator<const std::size_t>>);
	static_assert(std::random_access_iterator<BitwiseReaderViewIterator<std::size_t&>>);
	static_assert(std::random_access_iterator<BitwiseReaderViewIterator<const std::size_t&>>);

	static_assert(std::random_access_iterator<BitwiseWriterViewIterator<std::size_t&>>);


	namespace internals {
		template <axiom::traits::cvref_bitwise_iterable T>
		struct bitwise_view_parameter : axiom::traits::type_constant<std::remove_cvref_t<T>> {};

		template <axiom::traits::bitwise_writable T>
		struct bitwise_view_parameter<T>
			: axiom::traits::type_constant<std::add_lvalue_reference_t<std::remove_cvref_t<T>>> {};
	}

	template <axiom::traits::cvref_bitwise_iterable T>
	class BitwiseReaderView final : public std::ranges::view_interface<BitwiseReaderView<T>> {
		static constexpr std::size_t SIZE = std::numeric_limits<std::remove_cvref_t<T>>::digits;

		public:
			BitwiseReaderView() = delete;
			constexpr BitwiseReaderView(const BitwiseReaderView&) noexcept = default;
			constexpr auto operator=(const BitwiseReaderView&) noexcept -> BitwiseReaderView& = default;
			constexpr BitwiseReaderView(BitwiseReaderView&&) noexcept = default;
			constexpr auto operator=(BitwiseReaderView&&) noexcept -> BitwiseReaderView& = default;
			constexpr ~BitwiseReaderView() noexcept = default;

			constexpr BitwiseReaderView(auto&& value) noexcept : m_value {std::forward<decltype(value)>(value)} {}

			constexpr auto size() const noexcept -> std::size_t {
				return SIZE;
			}

			constexpr auto begin() const noexcept -> BitwiseReaderViewIterator<T> {
				return BitwiseReaderViewIterator<T> {m_value, 0uz};
			}
			constexpr auto end() const noexcept -> BitwiseReaderViewIterator<T> {
				return BitwiseReaderViewIterator<T> {m_value, SIZE};
			}

		private:
			std::remove_cvref_t<T> m_value;
	};

	template <typename T>
	BitwiseReaderView(T&&) -> BitwiseReaderView<std::remove_cvref_t<T>>;

	static_assert(std::ranges::random_access_range<BitwiseReaderView<std::size_t>>);
	static_assert(std::ranges::random_access_range<BitwiseReaderView<std::size_t&>>);


	template <axiom::traits::bitwise_writable T>
	class BitwiseWriterView final : public std::ranges::view_interface<BitwiseWriterView<T>> {
		static constexpr std::size_t SIZE = std::numeric_limits<std::remove_cvref_t<T>>::digits;

		public:
			BitwiseWriterView() = delete;
			constexpr BitwiseWriterView(const BitwiseWriterView&) noexcept = default;
			constexpr auto operator=(const BitwiseWriterView&) noexcept -> BitwiseWriterView& = default;
			constexpr BitwiseWriterView(BitwiseWriterView&&) noexcept = default;
			constexpr auto operator=(BitwiseWriterView&&) noexcept -> BitwiseWriterView& = default;
			constexpr ~BitwiseWriterView() noexcept = default;

			constexpr BitwiseWriterView(T value) noexcept :
				m_value {std::addressof(value)}
			{}

			constexpr auto size() const noexcept -> std::size_t {
				return SIZE;
			}

			constexpr auto begin() noexcept -> BitwiseWriterViewIterator<T> {
				return BitwiseWriterViewIterator<T> {m_value, 0uz};
			}
			constexpr auto end() noexcept -> BitwiseWriterViewIterator<T> {
				return BitwiseWriterViewIterator<T> {m_value, SIZE};
			}

		private:
			std::add_pointer_t<std::remove_cvref_t<T>> m_value;
	};

	template <typename T>
	BitwiseWriterView(T&) -> BitwiseWriterView<T&>;

	static_assert(std::ranges::random_access_range<BitwiseWriterView<std::size_t&>>);
}

namespace axiom::views {
	constexpr auto bitwiseReader(axiom::traits::cvref_bitwise_iterable auto&& bitfield) noexcept {
		return axiom::ranges::BitwiseReaderView{std::forward<decltype(bitfield)> (bitfield)};
	}
	constexpr auto bitwiseWriter(axiom::traits::bitwise_writable auto&& bitfield) noexcept {
		return axiom::ranges::BitwiseWriterView{std::forward<decltype(bitfield)> (bitfield)};
	}
}
