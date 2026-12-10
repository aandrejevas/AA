#pragma once

#include "../metaprogramming/general.hpp"
#include "../system/error.hpp"



#define AA_V(id) AA_VAR_##id

// https://github.com/boostorg/leaf/blob/bd58aa238cd389e23a456f0d7ad1422834818496/include/boost/leaf/error.hpp#L64
// https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2023/p2561r2.html
// https://gcc.gnu.org/onlinedocs/gcc/Statement-Exprs.html, "the result value of a statement expression <...> is returned by value to the enclosing expression".
#define AA_TRY(C, operand,  ...) __extension__ ({\
	auto AA_V(C) = (operand);\
	if (aa::should_break(std::as_const(AA_V(C)))) { __VA_ARGS__; }\
	aa::extract_continue(std::move(AA_V(C)));\
})

// TODO: https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2026/p3568r3.html
#define AA_OR_EXTRACT_IMPL(C, o)		AA_TRY(C, o, return aa::extract_break(std::move(AA_V(C))))
#define AA_OR_PASS_IMPL(C, o)			AA_TRY(C, o, return auto{std::move(AA_V(C))})
#define AA_OR_RETURN_IMPL(C, o)			AA_TRY(C, o, return)
#define AA_OR_RET_VAL_IMPL(C, o, val)	AA_TRY(C, o, return (val))
#define AA_OR_BREAK_IMPL(C, o)			AA_TRY(C, o, break)
#define AA_OR_CONTINUE_IMPL(C, o)		AA_TRY(C, o, continue)
#define AA_OR_GOTO_IMPL(C, o, label)	AA_TRY(C, o, goto label)

#define AA_OR_EXTRACT(...)				AA_OR_EXTRACT_IMPL(__COUNTER__, (__VA_ARGS__))
#define AA_OR_PASS(...)					AA_OR_PASS_IMPL(__COUNTER__, (__VA_ARGS__))
#define AA_OR_RETURN(...)				AA_OR_RETURN_IMPL(__COUNTER__, (__VA_ARGS__))
#define AA_OR_RET_VAL(val, ...)			AA_OR_RET_VAL_IMPL(__COUNTER__, (__VA_ARGS__), val)
#define AA_OR_BREAK(...)				AA_OR_BREAK_IMPL(__COUNTER__, (__VA_ARGS__))
#define AA_OR_CONTINUE(...)				AA_OR_CONTINUE_IMPL(__COUNTER__, (__VA_ARGS__))
#define AA_OR_GOTO(label, ...)			AA_OR_GOTO_IMPL(__COUNTER__, (__VA_ARGS__), label)



namespace aa {

	template<std::movable>
	struct basic_try_traits;

	template<class T>
	struct basic_try_traits<std::optional<T>> {
		using continue_type = T;
		using break_type = void;
		using try_type = std::optional<continue_type>;

		static constexpr bool should_break(const try_type & o) { return !o.has_value(); }

		// extractors
		template<nude_same_as<try_type> O>
		static constexpr auto && extract_continue(O && o) { return *AA_FWD(o); }

		static consteval break_type extract_break(const try_type &) {}

		// factories
		template<class... A>
			requires (std::constructible_from<continue_type, A...>)
		static constexpr try_type from_continue(A &&... args) {
			return try_type{std::in_place, AA_FWD(args)...};
		}

		static consteval try_type from_break(std::type_identity<break_type> = default_value) {
			return value<std::nullopt>;
		}
	};

	template<class T, class E>
	struct basic_try_traits<std::expected<T, E>> {
		using continue_type = T;
		using break_type = E;
		using try_type = std::expected<continue_type, break_type>;

		static constexpr bool should_break(const try_type & o) { return !o.has_value(); }

		// extractors
		template<nude_same_as<try_type> O>
		static constexpr auto && extract_continue(O && o) { return *AA_FWD(o); }

		template<nude_same_as<try_type> O>
		static constexpr auto && extract_break(O && o) { return AA_FWD(o).error(); }

		// factories
		template<class... A>
			requires (std::constructible_from<continue_type, A...>)
		static constexpr try_type from_continue(A &&... args) {
			return try_type{std::in_place, AA_FWD(args)...};
		}

		template<class... A>
			requires (std::constructible_from<break_type, A...>)
		static constexpr try_type from_break(A &&... args) {
			return try_type{std::unexpect, AA_FWD(args)...};
		}
	};

	template<class E>
	struct basic_try_traits<std::expected<void, E>> {
		using continue_type = void;
		using break_type = E;
		using try_type = std::expected<continue_type, break_type>;

		static constexpr bool should_break(const try_type & o) { return !o.has_value(); }

		// extractors
		static consteval continue_type extract_continue(const try_type &) {}

		template<nude_same_as<try_type> O>
		static constexpr auto && extract_break(O && o) { return AA_FWD(o).error(); }

		// factories
		static consteval try_type from_continue(std::type_identity<continue_type> = default_value) {
			return value<std::in_place>;
		}

		template<class... A>
			requires (std::constructible_from<break_type, A...>)
		static constexpr try_type from_break(A &&... args) {
			return try_type{std::unexpect, AA_FWD(args)...};
		}
	};

	template<>
	struct basic_try_traits<bool> {
		using continue_type = void;
		using break_type = void;
		using try_type = bool;

		static constexpr bool should_break(const try_type o) { return !o; }

		// extractors
		// Important. Negali būti bool tipo parametras, nes tada kažkodėl metamos klaidos "call to consteval function <...> is not a constant expression", reiškia buvo bandoma padaryti funkciją consteval ir nebuvo galima to padaryti, dėl šito parametro. Na, nes ne const kintamasis buvo paduodamas kažkur procese į šitą funkciją ir gal buvo kopijuojamas ir tos operacijos kažkodėl constexpr metu negali būti padarytos.
		static consteval continue_type extract_continue(const try_type &) {}

		static consteval break_type extract_break(const try_type &) {}

		// factories
		static consteval try_type from_continue(std::type_identity<continue_type> = default_value) { return true; }

		static consteval try_type from_break(std::type_identity<break_type> = default_value) { return false; }
	};

	template<class T>
	using try_traits = basic_try_traits<std::remove_cvref_t<T>>;



	template<class O>
	constexpr bool should_break(const O & o) {
		return try_traits<O>::should_break(o);
	}

	// extractors
	template<class O>
	constexpr decltype(auto) extract_continue(O && o) {
		return try_traits<O>::extract_continue(AA_FWD(o));
	}

	template<class O>
	constexpr decltype(auto) extract_break(O && o) {
		return try_traits<O>::extract_break(AA_FWD(o));
	}

	// factories
	template<not_cvr O, class... A>
	constexpr decltype(auto) from_continue(O & o, A &&... args) {
		return (o = try_traits<O>::from_continue(AA_FWD(args)...));
	}

	template<not_cvr O, class... A>
	constexpr decltype(auto) from_break(O & o, A &&... args) {
		return (o = try_traits<O>::from_break(AA_FWD(args)...));
	}



	template<class O, class F, class... A>
	[[gnu::always_inline]]
	constexpr decltype(auto) or_try(O && o, F && f, A &&... args)
	{
		if (should_break(std::as_const(o))) {
			rev_greedy_invoke(AA_FWD(f), o, AA_FWD(args)...);
		}
		return extract_continue(AA_FWD(o));
	}

	template<class O>
	[[gnu::always_inline]]
	constexpr decltype(auto) or_default(O && o)
	{
		return or_try(AA_FWD(o), [&] -> void {
			from_continue(o, default_value);
		});
	}

	template<class O, class... A>
	[[gnu::always_inline]]
	constexpr decltype(auto) or_value(O && o, A &&... args)
	{
		return or_try(AA_FWD(o), [&] -> void {
			from_continue(o, AA_FWD(args)...);
		});
	}

	template<class O, unwrappable_for_log F = std::identity>
	[[gnu::always_inline]]
	constexpr decltype(auto) or_abort(O && o,
		F && f = default_value,
		std::FILE * const stream = stderr,
		std::source_location && l = std::source_location::current())
	{
		return or_try(AA_FWD(o), [&] -> void {
			aa::abort(AA_FWD(f), stream, std::move(l));
		});
	}

}
