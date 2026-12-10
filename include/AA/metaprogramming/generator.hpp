#pragma once

#include "../metaprogramming/general.hpp"
#include <random> // uniform_random_bit_generator



namespace aa {

	template<class G>
	concept generator_like = std::uniform_random_bit_generator<std::remove_reference_t<G>>;

	// Viduje invoke_result_t nėra naudojamas remove_reference_t<G>, nes tiesiog pasinaudojama reference collapse taisyklėmis.
	template<generator_like G>
	using generator_result_t = std::invoke_result_t<G &>;

	template<class G>
	concept full_range_generator = generator_like<G>
		&& (std::remove_reference_t<G>::min() == numeric_min) && (std::remove_reference_t<G>::max() == numeric_max);

	template<class G>
	concept generator_modulus_representable = generator_like<G>
		&& (!full_range_generator<G> || representable_values_computable<generator_result_t<G>>);

	template<generator_modulus_representable G>
	using distribution_result_t = std::conditional_t<full_range_generator<G>, next_int_t<generator_result_t<G>>, generator_result_t<G>>;

	template<generator_modulus_representable G>
	consteval uintmax_t get_generator_modulus()
	{
		return uintmax_t{std::remove_reference_t<G>::max()} - uintmax_t{std::remove_reference_t<G>::min()} + uintmax_t{1};
	}



	template<class G, class T>
	concept distribution_result_constructible_between = constructible_between<T, distribution_result_t<G>>;

	template<class G, class T>
	concept generator_result_constructible_to = std::constructible_from<T, generator_result_t<G>>;

	template<class G, class T>
	concept distribution_result_constructible_to = std::constructible_from<T, distribution_result_t<G>>;

	template<class G, class T>
	concept generator_modulus_representable_by = (numeric_digits<T>() >= std::bit_width(get_generator_modulus<G>()));

}
