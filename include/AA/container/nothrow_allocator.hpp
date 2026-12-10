#pragma once

#include "../metaprogramming/general.hpp"
#include "../algorithm/arithmetic.hpp"



namespace aa {

	// We do not use operator new (__builtin_operator_new https://gcc.gnu.org/onlinedocs/gcc/New_002fDelete-Builtins.html) and so on because there is no standard-compliant way to get the size of the allocated memory and implement allocate_at_least. So we just use the UCRT functions all the way, and they can be optimized in identical ways also.
	// TODO: https://developercommunity.visualstudio.com/t/Add-_aligned_expand-function/599947
	template<object_like T>
	struct nothrow_allocator {
		// Member types
		using value_type = T;
		using size_type = size_t;
		using difference_type = ptrdiff_t;
		using pointer = value_type *;
		using const_pointer = const value_type *;



		// Member functions
		static consteval size_type min_size() { return 0uz; }

		static consteval size_type max_size()
		{
			return std_r::min(
				c<size_type>(numeric_max) / sizeof(value_type),
				unsign(c<difference_type>(numeric_max)));
		}

		template<bool CHECKED = true>
		static constexpr pointer allocate(const size_type n)
		{
			if constexpr (CHECKED) {
				if (n > max_size()) return nullptr;
			}
			// This creates value_type[n] because it is an implicit-lifetime type and this allocating function can create such types. GCC does the same.
			// https://en.cppreference.com/w/cpp/language/objects.html#Object_creation
			if constexpr (overaligned<value_type>) {
				return std::bit_cast<pointer>(::_aligned_offset_malloc(product<sizeof(value_type)>(n), alignof(value_type), 0));
			} else {
				return std::bit_cast<pointer>(::malloc(product<sizeof(value_type)>(n)));
			}
		}

		static constexpr void deallocate(const pointer p)
		{
			if constexpr (overaligned<value_type>) {
				::_aligned_free(p);
			} else {
				::free(p);
			}
		}

		static constexpr void deallocate(const pointer p, const size_type)
		{
			deallocate(p);
		}

		template<bool CHECKED = true>
		static constexpr std::optional<size_type> size(const pointer p)
		{
			if constexpr (CHECKED) {
				if (p == nullptr) return std::nullopt;
			}
			if constexpr (overaligned<value_type>) {
				return quotient<sizeof(value_type)>(::_aligned_msize(p, alignof(value_type), 0));
			} else {
				return quotient<sizeof(value_type)>(::_msize(p));
			}
		}

		template<bool CHECKED = true>
		static constexpr std::allocation_result<pointer> allocate_at_least(const size_type n)
		{
			std::allocation_result<pointer> res;
			res.ptr = allocate<CHECKED>(n);
			if (res.ptr != nullptr) {
				res.count = *size<false>(res.ptr);
			}
			return res;
		}

		template<bool CHECKED = true>
		static constexpr bool expand(const pointer p, const size_type n)
			requires (!overaligned<value_type>)
		{
			if constexpr (CHECKED) {
				if (n > max_size() || p == nullptr) return false;
			}
			return ::_expand(p, product<sizeof(value_type)>(n)) != nullptr;
		}

		template<bool CHECKED = true>
		static constexpr std::optional<size_type> expand_at_least(const pointer p, const size_type n)
		{
			return expand<CHECKED>(p, n) ? size<false>(p) : std::nullopt;
		}
	};

}
