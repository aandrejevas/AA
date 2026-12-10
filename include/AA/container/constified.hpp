#pragma once

#include "../metaprogramming/general.hpp"
#include "../container/permit.hpp"



namespace aa {

	// Konkretus panaudojimas struktūros yra, sakykime turime globalų kintamąjį, bet jį inicializuojame tik vėliau ir po to jo nekeičiame. Tai ši klasė leidžia jį inicializuoti ir jei bus bandoma pakeisti tą kintamąjį vėliau, iškarto bus išeinama iš programos.
	template<std::movable T,
		clad_constructible_to<T> auto EMPTY = default_value,
		invocable_like PREDICATE = equal_to<EMPTY>
	>
	struct constified : protected tuple_unit<T> {
		// Member types
		using unit_type = tuple_unit<T>;
		using typename unit_type::value_type,
			typename unit_type::reference, typename unit_type::const_reference,
			typename unit_type::pointer, typename unit_type::const_pointer;

		static consteval t<EMPTY> empty_value() { return EMPTY; }



		// Observers
	private:
		constexpr void assert_valueless() const {
			if (has_ownership())
				std::exit(EXIT_FAILURE);
		}

		constexpr void assert_valueful() const {
			if (!has_ownership())
				std::exit(EXIT_FAILURE);
		}

	public:
		constexpr bool has_ownership() const {
			return !greedy_invoke(c<PREDICATE>(), unit_type::value);
		}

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



		// Modifiers
		// Neturime funkcijos, kuri priimtų funkciją, nes su permit galime tą patį pasiekti ir nereikia kurti lambdos.
		// Tikrinimai valueless ir valueful turi būti atlikti destruktoriuje, nes jei valueless tikrinimas bus atliktas konstruktoriuje, bus leidžiama tokia klaidinga elgsena: sukuriami du permits int objekto, praeina abu tikrinimai, kad objektas yra valueless, tada abu pakeičia reikšmę ir gale praeina abu tikrinimai, kad objektas yra valueful ir taip bus pakeistas du kartus int objektas.
		constexpr auto acquire() & {
			return permit{*this, empty_value()};
		}

		template<constructible_to<value_type> O = value_type>
		constexpr const constified & operator=(O && other) & {
			return reset(AA_FWD(other));
		}

		template<class... A>
			requires (std::constructible_from<value_type, A...>)
		constexpr const constified & reset(A &&... args) & {
			assert_valueless();
			reconstruct_at(std::addressof(unit_type::value), AA_FWD(args)...);
			assert_valueful();
			return *this;
		}



		// Special member functions
		// Neturime default konstruktoriaus, nes pradžioje neinicializavus lauko, joks vėliau daromas tikrinimas nebūtų racionalus.
		constexpr constified() : unit_type{empty_value()} {
			assert_valueless();
		}

		constexpr ~constified() {
			assert_valueful();
		}
	};

}
