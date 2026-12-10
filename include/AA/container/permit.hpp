#pragma once

#include "../metaprogramming/general.hpp"



namespace aa {

	template<value_type_forwardable ACQUIRER>
	struct permit : tuple_unit<value_type_in_use_t<ACQUIRER>> {
		// Member types
		using unit_type = tuple_unit<value_type_in_use_t<ACQUIRER>>;
		using typename unit_type::value_type,
			typename unit_type::reference, typename unit_type::const_reference,
			typename unit_type::pointer, typename unit_type::const_pointer;



		// Observers
		constexpr auto operator->() {
			return to_pointer(unit_type::value);
		}

		constexpr pointer operator&() {
			return std::addressof(unit_type::value);
		}

		constexpr operator reference() {
			return unit_type::value;
		}

		constexpr decltype(auto) operator*() {
			return to_reference(unit_type::value);
		}

		constexpr reference get() {
			return unit_type::value;
		}



		// Special member functions
		constexpr permit(permit &&) = delete;

		template<class... A>
			requires (constructible_from_smth<value_type, A...>)
		constexpr permit(ACQUIRER & a, A &&... args) : unit_type{AA_FWD(args)...}, acquirer{a} {}

		constexpr ~permit() {
			acquirer.reset(std::move(unit_type::value));
		}



		// Member objects
		ACQUIRER & acquirer;
	};

}
