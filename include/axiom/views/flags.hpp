#pragma once

#include <ranges>

#include "axiom/bitmaskEnum.hpp"
#include "axiom/traits/bitmaskEnum.hpp"
#include "axiom/types/flags.hpp"
#include "axiom/views/bitwise.hpp"


namespace axiom::ranges {
	template <axiom::traits::bitmask_enum T>
	class FlagsWriterViewValueModifier final {
		template <axiom::traits::bitmask_enum> friend class FlagsWriterViewIterator;

		public:
			FlagsWriterViewValueModifier() = delete;
			constexpr FlagsWriterViewValueModifier(const FlagsWriterViewValueModifier&) noexcept = default;
			constexpr auto operator=(const FlagsWriterViewValueModifier&) noexcept -> FlagsWriterViewValueModifier&
				= default;
			constexpr FlagsWriterViewValueModifier(FlagsWriterViewValueModifier&&) noexcept = default;
			constexpr auto operator=(FlagsWriterViewValueModifier&&) noexcept -> FlagsWriterViewValueModifier&
				= default;
			constexpr ~FlagsWriterViewValueModifier() noexcept = default;

			constexpr auto operator=(const bool value) noexcept -> FlagsWriterViewValueModifier& {
				m_flags->set(m_currentFlag, value);
				return *this;
			}

			constexpr explicit operator bool() const noexcept {
				return m_flags->has(m_currentFlag);
			}

			constexpr auto operator==(const bool value) const noexcept -> bool {
				return !!*this == value;
			}

			constexpr auto flip() noexcept -> void {
				*this = !*this;
			}

			constexpr auto get_flag() const noexcept -> T {
				return m_currentFlag;
			}

		private:
			constexpr FlagsWriterViewValueModifier(axiom::types::Flags<T>* const flags, const T flag) noexcept :
				m_flags {flags},
				m_currentFlag {flag}
			{}

			axiom::types::Flags<T>* m_flags;
			T m_currentFlag;
	};


	template <axiom::traits::bitmask_enum T>
	class FlagsWriterViewIterator final {
		template <axiom::traits::bitmask_enum> friend class FlagsWriterView;

		public:
			using iterator_category = std::random_access_iterator_tag;
			using iterator_concept = std::random_access_iterator_tag;
			using value_type = FlagsWriterViewValueModifier<T>;
			using difference_type = std::ptrdiff_t;

			constexpr FlagsWriterViewIterator() noexcept = default;
			constexpr FlagsWriterViewIterator(const FlagsWriterViewIterator&) noexcept = default;
			constexpr auto operator=(const FlagsWriterViewIterator&) noexcept -> FlagsWriterViewIterator& = default;
			constexpr FlagsWriterViewIterator(FlagsWriterViewIterator&&) noexcept = default;
			constexpr auto operator=(FlagsWriterViewIterator&&) noexcept -> FlagsWriterViewIterator& = default;
			constexpr ~FlagsWriterViewIterator() noexcept = default;

			constexpr auto operator==(const FlagsWriterViewIterator& other) const noexcept -> bool {
				return m_flags == other.m_flags && m_index == other.m_index;
			}
			constexpr auto operator<=>(const FlagsWriterViewIterator& other) const noexcept -> std::strong_ordering {
				if (m_flags != other.m_flags)
					return m_flags <=> other.m_flags;
				return m_index <=> other.m_index;
			}

			constexpr auto operator*() const noexcept -> value_type {
				return FlagsWriterViewValueModifier<T> {m_flags, axiom::get_ordered_flags_from_enum<T> ()[m_index]};
			}

			constexpr auto operator++() noexcept -> FlagsWriterViewIterator& {
				++m_index;
				return *this;
			}
			constexpr auto operator++(int) noexcept -> FlagsWriterViewIterator {
				auto tmp {*this};
				++*this;
				return tmp;
			}

			constexpr auto operator--() noexcept -> FlagsWriterViewIterator& {
				--m_index;
				return *this;
			}
			constexpr auto operator--(int) noexcept -> FlagsWriterViewIterator {
				auto tmp {*this};
				--*this;
				return tmp;
			}

			constexpr auto operator+=(const difference_type n) noexcept -> FlagsWriterViewIterator& {
				m_index += n;
				return *this;
			}
			constexpr auto operator-=(const difference_type n) noexcept -> FlagsWriterViewIterator& {
				m_index -= n;
				return *this;
			}

			constexpr auto operator-(const FlagsWriterViewIterator& other) const noexcept -> difference_type {
				return m_index - other.m_index;
			}

			constexpr auto operator[](const difference_type n) const noexcept -> value_type {
				return *(*this + n);
			}


		private:
			constexpr FlagsWriterViewIterator(axiom::types::Flags<T>* const flags, const std::size_t index) noexcept :
				m_flags {flags},
				m_index {index}
			{}

			axiom::types::Flags<T>* m_flags;
			std::size_t m_index;
	};

	template <typename T>
	constexpr auto operator+(
		FlagsWriterViewIterator<T> it,
		const typename FlagsWriterViewIterator<T>::difference_type n
	)
		noexcept -> FlagsWriterViewIterator<T>
	{
		return it += n;
	}
	template <typename T>
	constexpr auto operator+(
		const typename FlagsWriterViewIterator<T>::difference_type n,
		FlagsWriterViewIterator<T> it
	)
		noexcept -> FlagsWriterViewIterator<T>
	{
		return it += n;
	}
	template <typename T>
	constexpr auto operator-(
		FlagsWriterViewIterator<T> it,
		const typename FlagsWriterViewIterator<T>::difference_type n
	)
		noexcept -> FlagsWriterViewIterator<T>
	{
		return it -= n;
	}


	template <axiom::traits::bitmask_enum T>
	class FlagsWriterView final : std::ranges::view_interface<FlagsWriterView<T>> {
		public:
			constexpr FlagsWriterView() noexcept = default;
			constexpr FlagsWriterView(const FlagsWriterView&) noexcept = default;
			constexpr auto operator=(const FlagsWriterView&) noexcept -> FlagsWriterView& = default;
			constexpr FlagsWriterView(FlagsWriterView&&) noexcept = default;
			constexpr auto operator=(FlagsWriterView&&) noexcept -> FlagsWriterView& = default;
			constexpr ~FlagsWriterView() noexcept = default;

			constexpr FlagsWriterView(axiom::types::Flags<T>& flags) noexcept :
				m_flags {&flags}
			{}

			constexpr auto size() const noexcept -> std::size_t {
				return axiom::get_ordered_flags_from_enum<T> ().size();
			}

			constexpr auto begin() const noexcept -> FlagsWriterViewIterator<T> {
				return FlagsWriterViewIterator<T> {m_flags, 0uz};
			}

			constexpr auto end() const noexcept -> FlagsWriterViewIterator<T> {
				return FlagsWriterViewIterator<T> {m_flags, this->size()};
			}


		private:
			axiom::types::Flags<T>* m_flags;
	};
}

namespace axiom::views {
	template <axiom::traits::bitmask_enum T>
	constexpr auto flagsReader(const axiom::types::Flags<T> flags) noexcept -> auto {
		return axiom::views::bitwiseReader(flags.get_underlying())
			| std::views::enumerate
			| std::views::filter([](const auto value) {return std::get<1uz> (value);})
			| std::views::transform([](const auto value) {
				return static_cast<T> (static_cast<typename decltype(flags)::ValueType> (1) << std::get<0uz> (value));
			});
	}

	template <axiom::traits::bitmask_enum T>
	constexpr auto flagsWriter(axiom::types::Flags<T>& flags) noexcept -> axiom::ranges::FlagsWriterView<T> {
		return axiom::ranges::FlagsWriterView<T> {flags};
	}
}
