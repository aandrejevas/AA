#pragma once

#include "../metaprogramming/general.hpp"
#include "../system/try.hpp"



namespace aa {

	template<std::movable T,
		clad_constructible_to<T> auto INVALID = default_value,
		invocable_like PREDICATE = equal_to<INVALID>
	>
	struct non_invalid : protected tuple_unit<T> {
		// Member types
		using unit_type = tuple_unit<T>;
		using typename unit_type::value_type,
			typename unit_type::reference, typename unit_type::const_reference,
			typename unit_type::pointer, typename unit_type::const_pointer;

		static consteval t<INVALID> invalid_value() { return INVALID; }



		// Observers
	protected:
		constexpr bool is_valid() const {
			return !greedy_invoke(c<PREDICATE>(), unit_type::value);
		}

	public:
		constexpr auto operator->() const {
			return to_pointer(unit_type::value);
		}

		constexpr const_pointer operator&() const {
			return std::addressof(unit_type::value);
		}

		constexpr operator const_reference() const {
			return unit_type::value;
		}

		constexpr decltype(auto) operator*() const {
			return to_reference(unit_type::value);
		}

		constexpr const_reference get() const {
			return unit_type::value;
		}

		template<different_from<non_invalid> U>
		friend constexpr bool operator==(const non_invalid & self, const U & u) { return self.get() == u; }

		template<different_from<non_invalid> U>
		friend constexpr auto operator<=>(const non_invalid & self, const U & u) { return self.get() <=> u; }



		// Modifiers
		constexpr auto acquire() & {
			return permit{*this, invalid_value()};
		}

		template<constructible_to<value_type> O = value_type>
		constexpr non_invalid & operator=(O && other) &
		{
			return reset(AA_FWD(other));
		}

		template<bool CHECKED = true, class... A>
			requires (std::constructible_from<value_type, A...>)
		constexpr non_invalid & reset(A &&... args) &
		{
			reconstruct_at(std::addressof(unit_type::value), AA_FWD(args)...);

			or_abort(verify<CHECKED>(std::bind_front<&non_invalid::is_valid>(this)));
			return *this;
		}



		// Special member functions
		template<bool CHECKED = true, class... A>
			requires (sizeof...(A) != 0)
		static constexpr std::conditional_t<CHECKED, std::optional<non_invalid>, non_invalid> make(A &&... args)
		{
			non_invalid x = {get_cw<std::monostate{}>(), AA_FWD(args)...};

			if (!verify<CHECKED>(std::bind_front<&non_invalid::is_valid>(std::addressof(x))))
				return std::nullopt;

			return x;
		}

	protected:
		template<std::monostate TAG, class... A>
			requires (constructible_from_smth<value_type, A...>)
		constexpr non_invalid(constant<TAG>, A &&... args) : unit_type{AA_FWD(args)...}
		{}

	public:
		template<bool CHECKED, class... A>
		constexpr non_invalid(constant<CHECKED>, A &&... args) : non_invalid{get_cw<std::monostate{}>(), AA_FWD(args)...}
		{
			or_abort(verify<CHECKED>(std::bind_front<&non_invalid::is_valid>(this)));
		}

		template<class... A>
			requires ((sizeof...(A) != 0) && nude_different_from_every<A...[0], constant<true>, constant<false>, constant<std::monostate{}>>)
		constexpr non_invalid(A &&... args) : non_invalid{get_cw<true>(), AA_FWD(args)...}
		{}
	};

	template<arithmetic_like T>
	using non_zero = non_invalid<T>;

	template<pointer_like T>
	using non_null = non_invalid<T>;

}
