#pragma once

#include "../metaprogramming/general.hpp"
#include <source_location>
#include <chrono>
#include <thread>
#include <stacktrace>



namespace aa {

#ifdef NDEBUG
	consteval bool is_ndebug_defined() { return true; }
#else
	consteval bool is_ndebug_defined() { return false; }
#endif

	// Neturime versijos, kuri naudotų std::longjmp, nes labai nepatogu naudoti tuos įrankius ir jie sumažina greitaveiką.
	// Atrodo, kad nėra bibliotekos, kuri galėtų pakeisti šitą funkciją. Arba jos nenaudoja std::source_location, arba jos nepateikia galimybės išspausdinti stulpelį, arba jos naudoja macros, arba jos neturi sąlyginio spausdinimo.
	// We do not print the current working directory bc we would need to allocate memory to get it. And it is not really useful.
	// We do not print the name of the executable or the command line bc those should be printed once at the beginning of the program.
	template<unwrappable_for_log F = std::identity>
	constexpr void log(
		F && f = default_value,
		std::FILE * const stream = stdout,
		std::source_location && l = std::source_location::current())
	{
		::_lock_file(stream);

		// https://stackoverflow.com/questions/76106361/stdformating-stdchrono-seconds-without-fractional-digits
		std::print(stream, "{} [{} {}] {}:{}:{} '{}': ",
			std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()},
			::_getpid(), std::this_thread::get_id(),
			l.file_name(), l.line(), l.column(), l.function_name());

		unwrap_log(AA_FWD(f), stream);
		std::println(stream);

		::_fflush_nolock(stream);
		::_unlock_file(stream);
	}

	template<bool ADD_STACKTRACE = true, unwrappable_for_log F = std::identity>
	[[nodiscard, gnu::always_inline]]
	constexpr auto with_stacktrace(F && f = default_value)
	{
		if constexpr (ADD_STACKTRACE) {
			return ([&]<class... A>(std::FILE * const stream = stdout, A &&... args) -> void
			{
				unwrap_log(AA_FWD(f), stream, AA_FWD(args)...);
				std::println(stream);
				std::print(stream, "{}", std::stacktrace::current());
			});
		} else {
			return AA_FWD(f);
		}
	}

	template<int EXIT_CODE = EXIT_FAILURE, bool ADD_STACKTRACE = true, unwrappable_for_log F = std::identity>
	[[noreturn]]
	constexpr void abort(
		F && f = default_value,
		std::FILE * const stream = stderr,
		std::source_location && l = std::source_location::current())
	{
		log(with_stacktrace<ADD_STACKTRACE>(AA_FWD(f)), stream, std::move(l));
		std::exit(EXIT_CODE);
	}

	// Neužtenka assert, nes nenaudoja __VA_ARGS__ ir nespausdina reikiamų dalykų
	// Gaila C++ neturi kažko tokio kaip CallerArgumentExpression, kad pakartoti tą funkcionalumą, turėtume naudoti macros. Tai fuck it, nereikia ir taip šito funkcionalumo, susiras naudotojas kode klaidą.
	template<bool CHECKED, unwrap_res_bool_testable U, unwrappable_for_log F = std::identity>
	[[gnu::always_inline]]
	constexpr bool verify(U && u = default_value,
		F && f = default_value,
		std::FILE * const stream = stderr,
		std::source_location && l = std::source_location::current())
	{
		if constexpr (CHECKED) {
			return unwrap(AA_FWD(u));

		} else if constexpr (!is_ndebug_defined()) {
			if (!unwrap(AA_FWD(u))) {
				aa::abort(AA_FWD(f), stream, std::move(l));
			}
		}
		return true;
	}



	template<bool INVERT, not_cvr_bool_testable C, class U, unwrappable_for_log F = std::identity>
	constexpr auto to_expected(C && cond,
		U && u = default_value,
		F && f = default_value,
		std::FILE * const stream = stdout,
		std::source_location && l = std::source_location::current())
	{
		if constexpr (INVERT)	if (std::as_const(cond)) goto UNEXPECTED; else goto EXPECTED;
		else					if (std::as_const(cond)) goto EXPECTED; else goto UNEXPECTED;

		using return_type = std::expected<C, std::remove_cvref_t<unwrap_result_t<U>>>;
		if (false) {
		UNEXPECTED:
			log(AA_FWD(f), stream, std::move(l));

			return return_type{std::unexpect, unwrap(AA_FWD(u))};
		}
		if (false) {
		EXPECTED:
			return return_type{std::in_place, std::move(cond)};
		}
	}

	template<not_cvr_bool_testable C, class U, unwrappable_for_log F = std::identity>
	[[gnu::always_inline]]
	constexpr auto alway_exp(C && cond,
		U && u = default_value,
		F && f = default_value,
		std::FILE * const stream = stdout,
		std::source_location && l = std::source_location::current())
	{
		return to_expected<false>(std::move(cond), AA_FWD(u), AA_FWD(f), stream, std::move(l));
	}

	template<not_cvr_bool_testable C, class U, unwrappable_for_log F = std::identity>
	[[gnu::always_inline]]
	constexpr auto never_exp(C && cond,
		U && u = default_value,
		F && f = default_value,
		std::FILE * const stream = stdout,
		std::source_location && l = std::source_location::current())
	{
		return to_expected<true>(std::move(cond), AA_FWD(u), AA_FWD(f), stream, std::move(l));
	}



	template<bool INVERT, not_cvr_bool_testable C, unwrappable_for_log F = std::identity>
	constexpr auto to_optional(C && cond,
		F && f = default_value,
		std::FILE * const stream = stdout,
		std::source_location && l = std::source_location::current())
	{
		if constexpr (INVERT)	if (std::as_const(cond)) goto UNEXPECTED; else goto EXPECTED;
		else					if (std::as_const(cond)) goto EXPECTED; else goto UNEXPECTED;

		using return_type = std::optional<C>;
		if (false) {
		UNEXPECTED:
			log(AA_FWD(f), stream, std::move(l));

			return return_type{std::nullopt};
		}
		if (false) {
		EXPECTED:
			return return_type{std::in_place, std::move(cond)};
		}
	}

	template<not_cvr_bool_testable C, unwrappable_for_log F = std::identity>
	[[gnu::always_inline]]
	constexpr auto alway_opt(C && cond,
		F && f = default_value,
		std::FILE * const stream = stdout,
		std::source_location && l = std::source_location::current())
	{
		return to_optional<false>(std::move(cond), AA_FWD(f), stream, std::move(l));
	}

	template<not_cvr_bool_testable C, unwrappable_for_log F = std::identity>
	[[gnu::always_inline]]
	constexpr auto never_opt(C && cond,
		F && f = default_value,
		std::FILE * const stream = stdout,
		std::source_location && l = std::source_location::current())
	{
		return to_optional<true>(std::move(cond), AA_FWD(f), stream, std::move(l));
	}

}
