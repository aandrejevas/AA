#pragma once

#include "../metaprogramming/general.hpp"



namespace aa {

	template<object_like... T>
		requires (sizeof...(T) != 0)
	struct aligned_storage
	{
		// Member constants
		static consteval std::optional<size_t> default_index()
		{
			return ternary<sizeof...(T) == 1>(0uz, std::nullopt);
		}

		template<class U>
		static consteval size_t index()
		{
			return get_index<U, T...>().value();
		}



		// Member types
		template<size_t I = default_index().value()>
		using value_type = T...[I];



		// Member objects
		alignas(T...) std::array<std::byte, std_r::max({sizeof(T)...})> bytes;



		// Observers
		// Index variants
		template<size_t I = default_index().value()>
		constexpr auto data(constant<I> = default_value)
		{
			return std::bit_cast<value_type<I> *>(bytes.data());
		}

		template<size_t I = default_index().value()>
		constexpr auto & get(constant<I> = default_value)
		{
			return *data<I>();
		}

		// Type variants
		template<class U>
		constexpr auto data(std::type_identity<U> = default_value)
		{
			return data<index<U>()>();
		}

		template<class U>
		constexpr auto & get(std::type_identity<U> = default_value)
		{
			return get<index<U>()>();
		}



		// Modifiers
		// Index variants
		template<size_t I = default_index().value(), class... A>
			requires (std::constructible_from<AA_EXPAND(T)[I], A...>)
		constexpr auto construct(A &&... args)
		{
			return std_r::construct_at(data<I>(), AA_FWD(args)...);
		}

		template<size_t I = default_index().value()>
		constexpr void destroy()
		{
			std_r::destroy_at(data<I>());
		}

		template<size_t I = default_index().value(), size_t J = default_index().value(), class... A>
		constexpr auto reconstruct(A &&... args)
		{
			destroy<I>();
			return construct<J>(AA_FWD(args)...);
		}

		// Type variants
		template<class U, class... A>
		constexpr auto construct(A &&... args)
		{
			return construct<index<U>()>(AA_FWD(args)...);
		}

		template<class U>
		constexpr void destroy()
		{
			destroy<index<U>()>();
		}

		template<class U, class V, class... A>
		constexpr auto reconstruct(A &&... args)
		{
			return reconstruct<index<U>(), index<V>()>(AA_FWD(args)...);
		}
	};

}
