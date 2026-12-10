#pragma once

// Nerealizuojame algoritmų, kurie netikrintų ar masyvas tuščias, nes tą patį galime pasiekti su įprastais algoritmais ir atributo assume naudojimu. Nerealizuojame fixed_string, type_name, log, nes tokį funkcionalumą suteikia žurnalavimo (spdlog) ir tokios kaip nameof bibliotekos. Nerealizuojame savo lexer, nes galime naudoti tiesiog populiarų formatą kaip json. Nerealizuojame print ir read, nes galime naudoti bibliotekas fmt ir scn. Nerealizuojame AA_IF_DEBUG, AA_TRACE_ASSERT, timekeeper, nes jie realizuoti tokiose bibliotekose kaip Boost. Nerealizuojame to_array, nes galime naudoti std::to_array arba std::array<T, 0>{}. Nerealizuojame int_math, nes galime tiesiogiai naudoti math funkcijas (klaidinga bandyti išrašyti math funkcijų visas kombinacijas, o tą ir darėme). Neturime ptr_v ir out_v, nes tokie globalūs kintamieji padidina programos dydį, ko be problemų galima išvengti. Nerealizuojame enum bitwise operacijų, nes galime naudoti biblioteką magic_enum.

// Filosofija bibliotekos tokia, visos funkcijos žymimos constexpr ir tiek. Nesvarbu gali ar negali būti funkcija
// naudojama constexpr kontekste, ji bus pažymėta constexpr. Gal naudotojams kiek neaišku gali būti ar jie gali
// funkciją naudoti constexpr kontekste, bet aš nenoriu mąstyti apie tai ar funkcijos realizacija gali būti constexpr.

// constexpr ir consteval funkcijos specifikatoriai implikuoja inline, todėl nereikia naudoti jų kartu.
// Atitinkamai constexpr kintamojo specifikatorius implikuoja inline ir const specifikatorius.
// Reikia stengtis turėti ir naudoti kuo mažiau macros.
// Reikia stengtis vietoje constexpr kintamųjų naudoti consteval funkcijas, nes tai geriausia alternatyva, kol neturime consteval kintamųjų. NTTPs yra consteval kintamieji.

// Nenaudojame atributo "always_inline", nes standartinėje bibliotekoje atributas nenaudojamas, trukdo derintuvei
// atributas, gali būti, kad tik kenkiu greitaveikai naudodamas tą atributą, geriau už kompiliatorių nenuspręsiu,
// kur jį reikia naudoti, o kur ne, galiausiai išprotėčiau jei dar reiktų prižiūrėti ar visur tvarkingai sudėtas jis.

// Nenaudojame decltype ir auto, bet galime naudoti auto ir decltype(auto) nurodant gražinamos reikšmės tipą, galime naudoti auto nurodant deducing this tipą, galime naudoti auto nurodant kintamojo tipą, jei jis inicializuojamas su explicit konstruktoriumi.
// Nenaudojame const nurodant bevardžių parametrų tuščius tipus, nes tokie parametrai nepanaudojami ir viršutinio lygio const nekeičia funkcijos tipo tai tik sutaupome vietos nerašydami const.

// AA bibliotekos failuose elgiamasi lyg būtų įterpti toliau išdėstyti failai, nes tie failai suteikia galimybę
// sklandžiai programuoti naudojantis esminėmis C++ kalbos savybėmis. Tie failai yra ir jų įterpimo priežastys:
// • <cstddef> ir <cstdint>, failai įterpti, kad nereiktų naudoti daug raktažodžių, kad aprašyti pamatinius tipus.
// • <cstdio> ir <print>, failai įterpti, kad galėtume naudotis moderniomis ir greičiausiomis išvedimo funkcijomis.
// • <span> ir <array> (<compare>, <initializer_list>), failai įterpti, kad nereiktų naudoti C stiliaus masyvų.
// • <type_traits> ir <concepts>, failai įterpti, kad išeitų lengvai protauti apie tipus.
// • <utility> (<compare>, <initializer_list>), failas įterptas, kad išeitų lengvai protauti apie išraiškas.
// • <limits>, failas įterptas, kad išeitų lengvai naudotis pamatinių tipų savybėmis.
// • <bit>, failas įterptas, kad išeitų lengvai manipuliuoti pamatinių tipų bitus.
// • <functional>, failas įterptas, kad išeitų lengvai protauti apie funkcijų objektus.
// • <string_view>, <string>, <format> (<compare>, <initializer_list>), failai įterpti, kad nereiktų naudoti C stiliaus teksto eilučių.
// • <new> ir <memory> (<compare>), failai įterpti, kad išeitų lengvai protauti apie atmintį.
// Failai paminėti skliausteliuose prie įterpiamo failo nurodo kokie failai yra įterpiami pačio įterpiamo failo.
// Neįterpiame <variant>, nes mums to failo reikėjo būtinai tik dėl std::monostate, o dabar ta struktūra randasi ir <utility> faile.

// Nenurodome ką iš failų naudojame, nes net jei niekas nebūtų naudojama iš failo, failas turėtų būti įterptas.
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <format>
#include <print>
#include <type_traits>
#include <concepts>
#include <limits>
#include <span>
#include <array>
#include <bit>
#include <utility>
#include <functional>
#include <string_view>
#include <string>
#include <iterator>
#include <ranges>
#include <algorithm>
#include <new>
#include <memory>
#include <optional>
#include <expected>
#include <meta>

using namespace std::string_view_literals;

// TODO: https://github.com/microsoft/vscode-cpptools/issues/14234
#define AA_EXPAND(...) __VA_ARGS__...
#define AA_SPLICE(...) [:__VA_ARGS__:]
#define AA_FWD(...) std::forward<decltype(__VA_ARGS__)>(__VA_ARGS__)



namespace aa {

	namespace std_r = std::ranges;
	namespace std_m = std::meta;



	template<class T>
	concept uses_type = requires { typename std::remove_reference_t<T>::type; };

	template<uses_type T>
	using type_in_use_t = typename std::remove_reference_t<T>::type;

	template<class T>
	concept uses_value_type = requires { typename std::remove_reference_t<T>::value_type; };

	template<uses_value_type T>
	using value_type_in_use_t = typename std::remove_reference_t<T>::value_type;

	template<class T>
	concept uses_reference = requires { typename std::remove_reference_t<T>::reference; };

	template<uses_reference T>
	using reference_in_use_t = typename std::remove_reference_t<T>::reference;

	template<class T>
	concept uses_const_reference = requires { typename std::remove_reference_t<T>::const_reference; };

	template<uses_const_reference T>
	using const_reference_in_use_t = typename std::remove_reference_t<T>::const_reference;

	// https://devblogs.microsoft.com/oldnewthing/20190710-00/?p=102678
	template<class T>
	concept complete_like = std_m::is_complete_type(^^T);

	template<class T>
	concept incomplete = !complete_like<T>;

	template<class T>
	concept uses_char_type = requires { typename std::remove_reference_t<T>::char_type; };

	template<class T>
	concept uses_int_type = requires { typename std::remove_reference_t<T>::int_type; };

	template<class T>
	concept uses_off_type = requires { typename std::remove_reference_t<T>::off_type; };

	template<class T>
	concept uses_pos_type = requires { typename std::remove_reference_t<T>::pos_type; };

	template<class T>
	concept uses_state_type = requires { typename std::remove_reference_t<T>::state_type; };

	template<class T>
	concept char_traits_like = uses_char_type<T> && uses_int_type<T> && uses_off_type<T> && uses_pos_type<T> && uses_state_type<T>;

	// Netikriname ar tipo reikšmės using yra toks pat kaip jo traits char_type, nes skirtingi tipai gali skirtingų
	// pavadinimų reikšmės using'us turėti ar gali išviso tokio using neturėti. Patiems tipams paliekama tikrintis ar
	// jų reikšmės using'ai sutampa su jų traits char_type, o dėl šio concept tiesiog galima naudoti traits char_type.
	template<class T>
	concept uses_traits_type = (requires { typename std::remove_reference_t<T>::traits_type; })
		&& char_traits_like<typename std::remove_reference_t<T>::traits_type>;

	template<uses_traits_type T>
	using traits_type_in_use_t = typename std::remove_reference_t<T>::traits_type;

	template<uses_char_type T>
	using char_type_in_use_t = typename std::remove_reference_t<T>::char_type;

	template<uses_int_type T>
	using int_type_in_use_t = typename std::remove_reference_t<T>::int_type;

	template<uses_off_type T>
	using off_type_in_use_t = typename std::remove_reference_t<T>::off_type;

	template<uses_pos_type T>
	using pos_type_in_use_t = typename std::remove_reference_t<T>::pos_type;

	template<uses_state_type T>
	using state_type_in_use_t = typename std::remove_reference_t<T>::state_type;

	template<class T>
	concept uses_view_type = requires { typename std::remove_reference_t<T>::view_type; };

	template<uses_view_type T>
	using view_type_in_use_t = typename std::remove_reference_t<T>::view_type;

	template<class T>
	concept uses_allocator_type = requires { typename std::remove_reference_t<T>::allocator_type; };

	template<uses_allocator_type T>
	using allocator_type_in_use_t = typename std::remove_reference_t<T>::allocator_type;

	template<class T>
	concept uses_iterator = requires { typename std::remove_reference_t<T>::iterator; };

	template<uses_iterator T>
	using iterator_in_use_t = typename std::remove_reference_t<T>::iterator;

	template<class T, class U>
	concept different_from = std::__detail::__different_from<T, U>;

	template<class... A>
	concept same_as_every = (... && std::same_as<A...[0], A>);

	template<class T, class... A>
	concept same_as_any = (... || std::same_as<T, A>);

	template<class T, class... A>
	concept different_from_every = (... && different_from<T, A>);

	template<class T, class... A>
	concept nude_different_from_every = different_from_every<std::remove_cvref_t<T>, A...>;

	template<class T>
	concept scoped_enum_like = std_m::is_scoped_enum_type(^^T);

	template<class T>
	concept enum_like = std_m::is_enum_type(^^T);

	template<class T>
	concept unscoped_enum_like = enum_like<T> && !scoped_enum_like<T>;

	template<class T>
	concept pointer_like = std_m::is_pointer_type(^^T);

	template<class T>
	concept function_like = std_m::is_function_type(^^std::remove_pointer_t<T>);

	template<class T>
	concept object_like = std_m::is_object_type(^^T);

	template<class T>
	concept forwardable = object_like<std::remove_reference_t<T>> && std::move_constructible<T>;

	template<class T>
	concept class_like = std_m::is_class_type(^^T) && forwardable<T>;

	// https://en.wikipedia.org/wiki/Function_object
	template<class T>
	concept functor_like = std_m::is_operator_function(^^T::operator());

	template<class T>
	concept semi_functor_like = functor_like<T> || std_m::is_operator_function_template(^^T::operator());

	template<class T>
	concept function_ptr_like = pointer_like<T> && function_like<T>;

	template<class T>
	concept member_fnc_ptr_like = std_m::is_member_function_pointer_type(^^T);

	template<class T>
	concept member_obj_ptr_like = std_m::is_member_object_pointer_type(^^T);

	template<class T>
	concept member_ptr_like = member_fnc_ptr_like<T> || member_obj_ptr_like<T>;

	template<class T>
	concept invocable_ptr_like = function_ptr_like<T> || member_ptr_like<T>;

	template<class T, bool HAS_ARGS = true>
	concept invocable_like = class_like<T> || (HAS_ARGS ? invocable_ptr_like<T> : function_ptr_like<T>);

	template<class T, class O, class... A>
	concept invocable_ptr =
		(function_ptr_like<T> && std::invocable<T, A...>) ||
		(member_ptr_like<T> && std::invocable<T, O, A...>);

	template<class T, class... A>
	concept forwardable_constructible_from = forwardable<T> && std::constructible_from<T, A...>;

	template<class R, class... A>
	using function_t = R(A...);

	template<class R, class... A>
	using func_ptr_t = function_t<R, A...> *;

	// https://en.cppreference.com/cpp/language/list_initialization
	template<class T, class... A>
	concept list_makable_from = (requires(A &&... args) {
		T{AA_FWD(args)...};
	});

	template<class T, class... A>
	concept copy_makable_from = (requires(const func_ptr_t<void, T> f, A &&... args) {
		f({AA_FWD(args)...});
	});

	template<class T>
	concept const_like = std_m::is_const_type(^^T);

	template<class T>
	concept volatile_like = std_m::is_volatile_type(^^T);

	template<class T>
	concept empty_like = std_m::is_empty_type(^^T);

	template<class T>
	concept free_movable = std::movable<std::remove_cv_t<T>>;

	template<class T>
	concept real_movable = std::movable<std::remove_reference_t<T>>;

	template<class T>
	concept nude_movable = std::movable<std::remove_cvref_t<T>>;

	template<class T>
	concept value_type_forwardable = forwardable<value_type_in_use_t<T>>;

	template<class T>
	concept const_forwardable_defaultable = const_like<T> && forwardable_constructible_from<std::remove_const_t<T>>;

	template<class T>
	concept empty_const_forwardable_defaultable = empty_like<T> && const_forwardable_defaultable<T>;

	template<class T>
	concept reference_like = std_m::is_reference_type(^^T);

	template<class T>
	concept not_reference = !reference_like<T>;

	template<class T>
	concept not_cvr = std::same_as<T, std::remove_cvref_t<T>>;

	template<class T>
	concept not_cvr_forwardable = not_cvr<T> && forwardable<T>;

	template<class T>
	concept not_cvr_not_forwardable = not_cvr<T> && !forwardable<T>;

	template<class T>
	concept lvalue_reference_like = std_m::is_lvalue_reference_type(^^T);

	template<class T>
	concept rvalue_reference_like = std_m::is_rvalue_reference_type(^^T);

	template<class T>
	concept arithmetic_like = std_m::is_arithmetic_type(^^T);

	template<class T>
	concept scalar_like = std_m::is_scalar_type(^^T);

	template<class T>
	concept aggregate_like = std_m::is_aggregate_type(^^T);

	template<class T>
	concept structural_like = std_m::is_structural_type(^^T);

	template<class T>
	concept representable_values_computable = std_m::has_unique_object_representations(^^T) && sizeof(T) < sizeof(uintmax_t);

	template<class T>
	concept trivially_copyable_like = std_m::is_trivially_copyable_type(^^T);

	template<class L, class R>
	concept nude_same_as = std::same_as<std::remove_cvref_t<L>, R>;

	template<class L, class R>
	concept nude_different_from = different_from<std::remove_cvref_t<L>, R>;

	template<class F, class... A>
	concept clad_predicate = std::predicate<const F &, A...>;

	// TODO: https://github.com/cplusplus/papers/issues/1546
	template<class F, class U, class V>
	concept clad_relation = std::relation<const F &, U, V>;

	template<class F, class... A>
	concept clad_invocable = std::invocable<const F &, A...>;

	template<class F, class... A>
	concept invocable_with_one_of = (... || std::invocable<F, A>);

	template<class F, class R, class... A>
	concept invoke_res_same_as = std::same_as<R, std::invoke_result_t<F, A...>>;

	template<class F, class R, class... A>
	concept clad_invoke_res_same_as = invoke_res_same_as<const F &, R, A...>;

	template<class F, class R, class... A>
	concept invoke_res_diff_from = different_from<R, std::invoke_result_t<F, A...>>;

	template<class F, class T>
	concept constructible_to = std::constructible_from<T, F>;

	template<class T, class... A>
	concept constructible_from_smth = (sizeof...(A) != 0) && std::constructible_from<T, A...>;

	template<class F, class T>
	concept clad_constructible_to = constructible_to<const F &, T>;

	template<class F, class T>
	concept constructible_between = (std::constructible_from<T, F> && std::constructible_from<F, T>);

	// https://en.cppreference.com/w/cpp/concepts/boolean-testable.
	template<class B>
	concept bool_testable = std::__detail::__boolean_testable<B> && forwardable<B>;

	template<class B>
	concept not_cvr_bool_testable = not_cvr<B> && bool_testable<B>;

	template<class T, class U>
	concept weakly_equality_comparable_with = std::__detail::__weakly_eq_cmp_with<T, U>;

	template<class T, class U>
	concept partially_ordered_with = std::__detail::__partially_ordered_with<T, U> && weakly_equality_comparable_with<T, U>;

	template<class R, class L>
	concept assignable_to = std::assignable_from<L, R>;

	template<class T, class... F>
	concept constructible_from_every = (... && std::constructible_from<T, F>);

	template<class T>
	concept constructible_from_floating = constructible_from_every<T, float, double, long double>;

	template<class T>
	concept iterator_tag_like = same_as_any<T, std::input_iterator_tag, std::output_iterator_tag, std::forward_iterator_tag,
		std::bidirectional_iterator_tag, std::random_access_iterator_tag, std::contiguous_iterator_tag>;

	template<class T>
	concept uses_iterator_category = (requires { typename std::remove_reference_t<T>::iterator_category; })
		&& iterator_tag_like<typename std::remove_reference_t<T>::iterator_category>;

	template<uses_iterator_category T>
	using iterator_category_in_use_t = typename std::remove_reference_t<T>::iterator_category;

	template<class T>
	concept uses_iterator_concept = (requires { typename std::remove_reference_t<T>::iterator_concept; })
		&& iterator_tag_like<typename std::remove_reference_t<T>::iterator_concept>;

	template<uses_iterator_concept T>
	using iterator_concept_in_use_t = typename std::remove_reference_t<T>::iterator_concept;

	template<class T>
	concept uses_pointer = requires { typename std::remove_reference_t<T>::pointer; };

	template<uses_pointer T>
	using pointer_in_use_t = typename std::remove_reference_t<T>::pointer;

	template<class T>
	concept uses_const_pointer = requires { typename std::remove_reference_t<T>::const_pointer; };

	template<uses_const_pointer T>
	using const_pointer_in_use_t = typename std::remove_reference_t<T>::const_pointer;

	template<class T>
	concept uses_difference_type = requires { typename std::remove_reference_t<T>::difference_type; };

	template<uses_difference_type T>
	using difference_type_in_use_t = typename std::remove_reference_t<T>::difference_type;

	template<class T>
	concept uses_size_type = requires { typename std::remove_reference_t<T>::size_type; };

	template<uses_size_type T>
	using size_type_in_use_t = typename std::remove_reference_t<T>::size_type;

	template<class T, not_cvr U>
	using copy_const_t = std::conditional_t<const_like<std::remove_reference_t<T>>, const U, U>;

	template<std::integral T, std::signed_integral U>
	using copy_unsigned_t = std::conditional_t<std::unsigned_integral<T>, std::make_unsigned_t<U>, U>;

	template<std::integral T, std::unsigned_integral U>
	using copy_signed_t = std::conditional_t<std::signed_integral<T>, std::make_signed_t<U>, U>;

	template<class T, class U>
	using forward_like_t = std::__like_t<T, U>;

	template<class T>
	using add_const_lvalue_ref_t = std::add_lvalue_reference_t<std::add_const_t<T>>;

	template<class T>
	using add_const_rvalue_ref_t = std::add_rvalue_reference_t<std::add_const_t<T>>;

	template<not_cvr T>
	[[nodiscard, gnu::always_inline]]
	constexpr std::add_lvalue_reference_t<T> as(std::add_lvalue_reference_t<T> x) { return x; }

	template<not_cvr T>
	[[nodiscard, gnu::always_inline]]
	constexpr aa::add_const_lvalue_ref_t<T> as(aa::add_const_lvalue_ref_t<T> x) { return x; }

	template<not_cvr T>
	[[nodiscard, gnu::always_inline]]
	constexpr std::add_rvalue_reference_t<T> as(std::add_rvalue_reference_t<T> x) { return std::move(x); }

	template<not_cvr T>
	[[nodiscard, gnu::always_inline]]
	constexpr aa::add_const_rvalue_ref_t<T> as(aa::add_const_rvalue_ref_t<T> x) { return std::move(x); }

	// Nieko tokio, kad kopijuojame konstantas, kadangi viskas vyksta kompiliavimo metu.
	//
	// Negalime konstantų pakeisti funkcijomis, nes neišeina gauti adreso funkcijos
	// rezultato. Tai reiškia, kad šitoks sprendimas yra universalesnis.
	//
	// constant_t alias neturėtų prasmės, nes, kad juo naudotis jau reiktų nurodyti ką norime gauti.
	template<auto V>
	using t = decltype(V);

	template<not_cvr T, class... A>
		requires (std::constructible_from<T, A...>)
	[[gnu::always_inline]]
	constexpr T * reconstruct_at(T * const location, A &&... args)
	{
		std_r::destroy_at(location);
		return std_r::construct_at(location, AA_FWD(args)...);
	}

	// Naudinga funkcija, kad pakeisti narrowing konversijas. Taip pat naudinga, kad pakeisti atvejus, kada privalome iškviesti konstruktorius naudojant apvalius skliaustelius.
	template<forwardable_constructible_from T, class... A>
		requires (std::constructible_from<T, A...>)
	[[nodiscard, gnu::always_inline]]
	constexpr T init(A &&... args)
	{
		T t;
		reconstruct_at(std::addressof(t), AA_FWD(args)...);
		return t;
	}

	template<class U>
	struct converter_base_t {
		// Vietoj operatorių apibrėžimo galėtume paveldėti iš monostate, bet kitur negalime paveldėti ir nepaveldime tai čia taip pat taip elgiamės, kad būtume nuoseklūs. Taip pat nebūtų teisinga paveldėti, nes vietoje monostate galėtų būtų naudojamos šios klasės.
		// Turime apibrėžti ir operator==, nes todėl, kad turime kitą operator==, iš operator<=> nėra sukuriamas automatiškai tas operatorius.
		friend consteval bool operator==(converter_base_t, converter_base_t) = default;
		friend consteval std::strong_ordering operator<=>(converter_base_t, converter_base_t) = default;

		// Reikia funkcijų ir šios klasės apskritai, nes be jos, getter'ių negalima lyginti tik su fundamental tipais kažkodėl.
		// Comparison operators
		template<different_from<U> T>
		friend constexpr bool operator==(const U self, const T & t) { return self.operator T() == t; }

		template<different_from<U> T>
		friend constexpr auto operator<=>(const U self, const T & t) { return self.operator T() <=> t; }

		// Arithmetic operators
		template<different_from<U> T>
		friend constexpr decltype(auto) operator+(const U self, const T & t) { return self.operator T() + t; }
		template<different_from<U> T>
		friend constexpr decltype(auto) operator+(const T & t, const U self) { return t + self.operator T(); }

		template<different_from<U> T>
		friend constexpr decltype(auto) operator-(const U self, const T & t) { return self.operator T() - t; }
		template<different_from<U> T>
		friend constexpr decltype(auto) operator-(const T & t, const U self) { return t - self.operator T(); }

		template<different_from<U> T>
		friend constexpr decltype(auto) operator*(const U self, const T & t) { return self.operator T() * t; }
		template<different_from<U> T>
		friend constexpr decltype(auto) operator*(const T & t, const U self) { return t * self.operator T(); }

		template<different_from<U> T>
		friend constexpr decltype(auto) operator/(const U self, const T & t) { return self.operator T() / t; }
		template<different_from<U> T>
		friend constexpr decltype(auto) operator/(const T & t, const U self) { return t / self.operator T(); }

		template<different_from<U> T>
		friend constexpr decltype(auto) operator%(const U self, const T & t) { return self.operator T() % t; }
		template<different_from<U> T>
		friend constexpr decltype(auto) operator%(const T & t, const U self) { return t % self.operator T(); }

		template<different_from<U> T>
		friend constexpr decltype(auto) operator&(const U self, const T & t) { return self.operator T() & t; }
		template<different_from<U> T>
		friend constexpr decltype(auto) operator&(const T & t, const U self) { return t & self.operator T(); }

		template<different_from<U> T>
		friend constexpr decltype(auto) operator|(const U self, const T & t) { return self.operator T() | t; }
		template<different_from<U> T>
		friend constexpr decltype(auto) operator|(const T & t, const U self) { return t | self.operator T(); }

		template<different_from<U> T>
		friend constexpr decltype(auto) operator^(const U self, const T & t) { return self.operator T() ^ t; }
		template<different_from<U> T>
		friend constexpr decltype(auto) operator^(const T & t, const U self) { return t ^ self.operator T(); }
	};

	template<class U = void>
	struct incomplete_converter_t {
		template<different_from<U> T>
		consteval operator T() const;
	};

	template<class T>
	concept converter_compatible = forwardable<T>
		&& (scalar_like<T> || aggregate_like<T> || !copy_makable_from<T, incomplete_converter_t<T>>);

	// T tipas nesiskiria kai esame const T & kontekste ar T kontekste. Tai reiškia, kad
	// privalome pasirinkti grąžinti const T & arba T visiems atvejams. Yra pasirinkta grąžinti T,
	// nes buvo nuspręsta, kad šias klases turi būti įmanoma naudoti ir ne su constexpr konstruktorius
	// turinčiomis klasėmis ir joms neišeitų grąžinti const T &. Jei vis dėlto reikia const T &
	// tipo, galima dirbti su atitinkamais constexpr kintamaisiais, kurie yra apibrėžti po šių klasių.
	template<auto... A>
	struct converter_to_value_t : converter_base_t<converter_to_value_t<A...>> {
		// T turi būti movable, nes mums reikia žinoti ar galime iš gražinamos reikšmės sukonstruoti T.
		// consteval, nes taip priversime naudotojus patiems sukonstruoti reikšmę, jei jos neišeina sukonstruoti kompiliavimo metu.
		template<converter_compatible T>
		consteval operator T() const { return init<T>(A...); }
	};

	using converter_to_default_value_t = converter_to_value_t<>;

	template<bool MAX>
	struct converter_to_numeric_extrema_t : converter_base_t<converter_to_numeric_extrema_t<MAX>> {
		// Tipą turime galėti palyginti, kitaip min ir max neturi prasmės. Bet nebūtinai mes norime į semantiką atsižvelgti.
		template<converter_compatible T>
		consteval operator T() const {
			return MAX ? std::numeric_limits<T>::max() : std::numeric_limits<T>::min();
		}
	};

	using converter_to_numeric_max_t = converter_to_numeric_extrema_t<true>;
	using converter_to_numeric_min_t = converter_to_numeric_extrema_t<false>;

	// Galėtų struktūra būti pakeista globaliu kintamuoju, bet tada padidėtų programos dydis ir mes su šia realizacija neprarandame greitaveikos.
	template<uintptr_t N>
	struct converter_to_address_t : converter_base_t<converter_to_address_t<N>> {
		template<class T>
		constexpr operator T * () const {
			if constexpr (!!N)	return std::bit_cast<T *>(N);
			else				return nullptr;
		}
	};

	template<auto... A>
	constexpr converter_to_value_t<A...> value;
	constexpr converter_to_default_value_t default_value;

	template<bool MAX>
	constexpr converter_to_numeric_extrema_t<MAX> numeric_extrema;
	constexpr converter_to_numeric_max_t numeric_max;
	constexpr converter_to_numeric_min_t numeric_min;

	template<uintptr_t N>
	constexpr converter_to_address_t<N> address;

	// Išmeta klaidą parašius šią išraišką constant<AAA{}>, jei tik movable uždėtas constraint.
	// struct AAA {
	// 	constexpr AAA & operator=(AAA &&) = default;
	// 	constexpr AAA(AAA &&) = default;
	// 	constexpr AAA(const AAA &) = delete;
	// 	constexpr AAA() = default;
	// };
	// Integral, yes, very important constant :).
	// https://jhellings.nl/article?articleid=1
	template<auto V>
	using constant = std::integral_constant<t<V>, V>;

	// https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2025/p2781r9.html
	template<forwardable T>
	consteval T c(T value = default_value.operator T()) {
		return std::move(value);
	}

	template<size_t N>
	consteval std::make_index_sequence<N> get_index_sequence() { return default_value; }

	template<class T>
	consteval std::type_identity<T> get_tw() { return default_value; }

	template<auto V>
	consteval constant<V> get_cw() { return default_value; }

	struct noop {
		static consteval void operator()() {}
	};

	template<auto V>
	using type_in_c_t = type_in_use_t<t<V>>;



	// Nedarome cast operacijos ant rezultato (kad, pavyzdžiui, leisti naudotojui pasirinkti gauti didesnį integral tipą),
	// nes tokia realizacija yra visados klaidinga. Naudotojas galės, jei norės pats tokią operaciją atlikti.
	template<std::integral X>
	constexpr auto unsign(const X x) {
		return std::bit_cast<std::make_unsigned_t<X>>(x);
	}

	template<enum_like X>
	constexpr auto unsign(const X x) {
		return unsign(std::to_underlying(x));
	}

	template<std::integral X>
	constexpr auto sign(const X x) {
		return std::bit_cast<std::make_signed_t<X>>(x);
	}

	template<enum_like X>
	constexpr auto sign(const X x) {
		return sign(std::to_underlying(x));
	}



	// <><><><><><><><><><><><><><><><><><><><><><><><> STR RANGES <><><><><><><><><><><><><><><><><><><><><><><><>

	template<class B, class I>
	concept bool_auxiliary_range_for = (std_r::random_access_range<B> && std_r::output_range<B, bool>
		&& bool_testable<std_r::range_reference_t<B>> && constructible_between<I, std_r::range_difference_t<B>>);

	template<class R>
	concept sized_random_access_range = std_r::random_access_range<R> && std_r::sized_range<R>;

	template<class T>
	concept sized_contiguous_range = std_r::contiguous_range<T> && std_r::sized_range<T>;

	template<class T>
	concept sized_input_range = std_r::input_range<T> && std_r::sized_range<T>;

	template<class R>
	concept not_range = !std_r::range<R>;

	template<class R>
	concept permutable_range = (sized_random_access_range<R> && std::permutable<std_r::iterator_t<R>>);

	template<class I>
	using iter_size_t = std::make_unsigned_t<std::iter_difference_t<I>>;

	template<class I>
	using iter_pointer_t = std::add_pointer_t<std::iter_reference_t<I>>;

	template<class R>
	using range_pointer_t = std::add_pointer_t<std_r::range_reference_t<R>>;

	template<class T>
	concept reverse_range = requires(T & t) {
		std_r::rbegin(t);
		std_r::rend(t);
	};

	// Galėtume realizuoti taip: function_result_t<t<&t<std_r::rbegin>::operator()<T &>>>;
	// Bet yra draudžiama gauti std funkcijos adresą: https://en.cppreference.com/w/cpp/language/extending_std.html.
	// Jeigu jau bandytume tai daryt tai reiktų naudoti static_cast, kad gauti tinkamą užklojimą, ir mes to nenorime daryti.
	template<class T>
	using reverse_iterator_t = std::invoke_result_t<t<std_r::rbegin>, T &>;

	template<reverse_range R>
	using reverse_sentinel_t = std::invoke_result_t<t<std_r::rend>, R &>;

	template<class T>
	concept member_back_exists = requires(T & t) { { t.back() } -> std::same_as<std_r::range_reference_t<T>>; };

	template<class R>
	concept prev_end_accessible_by_end = std_r::bidirectional_range<R>
		&& std::constructible_from<std_r::iterator_t<R>, std_r::sentinel_t<R>>;

	template<class R>
	concept prev_end_accessible_by_back = member_back_exists<R>
		&& std::constructible_from<std_r::iterator_t<R>, range_pointer_t<R>>;

	// common_range negalime naudoti, nes mano ranges nėra common.
	template<class R>
	concept prev_end_accessible_range = prev_end_accessible_by_back<R>
		|| prev_end_accessible_by_end<R> || sized_random_access_range<R>;

	// Nėra atitinkamos funkcijos rend iteratoriui, nes jis nėra svarbus.
	// get_rdata nėra funkcijos, nes iš šios funkcijos galima gauti rodyklę.
	// Čia turėtų būti O(1) sudėtingumo funkcija, todėl netinka naudoti distance.
	// Algoritmai priima ranges kur tik įmanoma. Jei turime tik iteratorius tai galima paduoti iš jų sukurtą range.
	template<prev_end_accessible_range R>
	constexpr std_r::iterator_t<R> get_prev_end(R && r)
	{
		/*  */ if constexpr (prev_end_accessible_by_back<R>) {
			return std_r::iterator_t<R>{std::addressof(r.back())};

		} else if constexpr (prev_end_accessible_by_end<R>) {
			return std_r::prev(std_r::iterator_t<R>{std_r::end(r)});

		} else {
			return std_r::next(std_r::begin(r), std_r::ssize(r) - 1);
		}
	}

	template<class S, class I>
	concept comparable_distance_sentinel_for = std::sentinel_for<S, I> && requires(const I & i, const S & s) {
		{ i - s } -> partially_ordered_with<std::iter_difference_t<I>>;
		{ s - i } -> partially_ordered_with<std::iter_difference_t<I>>;
	};

	template<bool POSITIVE>
	struct infinity_t {
		friend consteval bool operator==(infinity_t, infinity_t) = default;
		friend consteval std::strong_ordering operator<=>(infinity_t, infinity_t) = default;


		template<different_from<infinity_t> T>
		friend consteval bool operator==(infinity_t, const T &) { return false; }

		template<different_from<infinity_t> T>
		friend consteval std::strong_ordering operator<=>(infinity_t, const T &) {
			return POSITIVE ? std::strong_ordering::greater : std::strong_ordering::less;
		}


		template<different_from<infinity_t> T>
		friend consteval infinity_t<POSITIVE> operator-(infinity_t, const T &) { return default_value; }

		template<different_from<infinity_t> T>
		friend consteval infinity_t<!POSITIVE> operator-(const T &, infinity_t) { return default_value; }


		template<different_from<infinity_t> T>
		friend consteval infinity_t<POSITIVE> operator+(infinity_t, const T &) { return default_value; }

		template<different_from<infinity_t> T>
		friend consteval infinity_t<POSITIVE> operator+(const T &, infinity_t) { return default_value; }


		friend consteval infinity_t<POSITIVE> operator+(infinity_t) { return default_value; }
		friend consteval infinity_t<!POSITIVE> operator-(infinity_t) { return default_value; }
	};

	using positive_infinity_t = infinity_t<true>;
	using negative_infinity_t = infinity_t<false>;

	template<bool TOP>
	constexpr infinity_t<TOP> infinity;
	constexpr positive_infinity_t positive_infinity;
	constexpr negative_infinity_t negative_infinity;

	template<std::random_access_iterator I, std::sized_sentinel_for<I> S>
	constexpr I get_next(const I i, const S bound)
	{
		return get_next(i, c(unsign(c<std::iter_difference_t<I>>(numeric_max))), bound);
	}

	template<std::random_access_iterator I, comparable_distance_sentinel_for<I> S>
	constexpr I get_next(const I i, const iter_size_t<I> count, const S bound = positive_infinity)
	{
		const std::iter_difference_t<I> n = sign(count);
		const auto difference = bound - i;

		if (n >= difference) {
			/**/ if constexpr (std::constructible_from<I, S>)		return bound;
			else if constexpr (std::sized_sentinel_for<S, I>)		return i + difference;
			else for (I j = i; true; ++j) if (j == bound)			return j;

		} else
			return i + n;
	}

	template<std::random_access_iterator I, std::sized_sentinel_for<I> S>
	constexpr I get_prev(const I i, const S bound)
	{
		return get_prev(i, c(unsign(c<std::iter_difference_t<I>>(numeric_max))), bound);
	}

	template<std::random_access_iterator I, comparable_distance_sentinel_for<I> S>
	constexpr I get_prev(const I i, const iter_size_t<I> count, const S bound = negative_infinity)
	{
		const std::iter_difference_t<I> n = sign(count);
		const auto difference = i - bound;

		if (n >= difference) {
			/**/ if constexpr (std::constructible_from<I, S>)		return bound;
			else if constexpr (std::sized_sentinel_for<S, I>)		return i - difference;
			else for (I j = i; true; --j) if (j == bound)			return j;

		} else
			return i - n;
	}

	// <><><><><><><><><><><><><><><><><><><><><><><><> END RANGES <><><><><><><><><><><><><><><><><><><><><><><><>

	// Apskritai šitokių esybių reikia, nes ne constexpr kontekstuose, mes norime būti tikri, kad mes naudojame constexpr reikšmes. constexpr kontekstuose nėra būtina šitokių esybių naudoti.
	// Dabar neišeina naudoti default_v su fundamentaliais tipais, bet tokiais atvejais galima naudoti value_v.
	template<forwardable T>
	consteval size_t numeric_digits() {
		return std::numeric_limits<T>::digits;
	}



	// Kartais patogiau naudoti lambda su generic tipo parametru, bet ne atvejais, kai skiriasi parametrų skaičiai.
	// Negalime tikrinti ar F turi operator(), nes gal ta funkcija yra templated ir mes neturime kaip to patikrinti.
	// https://www.cppstories.com/2019/02/2lines3featuresoverload.html
	template<semi_functor_like... F>
	struct overload : F... {
		using F::operator()...;
	};

	// Lambdos ne consteval, nes nereikia constexpr kontekstuose to žymėti. Analogiškos lambdos taip pat neturi tokio specifikatoriaus.
	template<member_ptr_like F>
	using member_pointer_class_t = AA_SPLICE(
		([]<class U, class T>(std::type_identity<U T:: *>) static { return ^^T; })(c<std::type_identity<F>>()));

	template<member_ptr_like F>
	using member_pointer_member_t = AA_SPLICE(
		([]<class U, class T>(std::type_identity<U T:: *>) static { return ^^U; })(c<std::type_identity<F>>()));

	template<class T>
	concept general_func_type_deducible = functor_like<T> || function_like<T> || member_ptr_like<T>;

	// Reflection and not a function type because just having the type is not useful, we need to have a reflection to be able to deconstruct it with other standard functions.
	template<class OBJECT, general_func_type_deducible F = std::remove_cvref_t<OBJECT>>
	consteval std_m::info reflect_general_func_type()
	{
		if constexpr (function_like<F>) {
			return ^^std::remove_pointer_t<F>;

		} else if constexpr (member_ptr_like<F>) {
			constexpr std_m::info class_reflection = ^^member_pointer_class_t<F>;
			constexpr std_m::info member_reflection = ^^member_pointer_member_t<F>;

			if constexpr (std_m::is_function_type(member_reflection)) {
				constexpr std::vector params = std_m::parameters_of(member_reflection);
				constexpr auto [...I] = get_index_sequence<params.size()>();

				return std_m::substitute(^^function_t, {
					std_m::return_type_of(member_reflection),
					class_reflection,
					params[I]...});
			} else {
				return std_m::substitute(^^function_t, {
					member_reflection,
					class_reflection});
			}

		} else {
			using call_op_type = t<&F::operator()>;

			if constexpr (function_like<call_op_type>) {
				return ^^std::remove_pointer_t<call_op_type>;
			} else {
				return ^^member_pointer_member_t<call_op_type>;
			}
		}
	}

	template<general_func_type_deducible F>
	using function_result_t = AA_SPLICE(std_m::return_type_of(reflect_general_func_type<F>()));

	template<class F>
	consteval std::optional<size_t> get_function_arity()
	{
		if constexpr (general_func_type_deducible<F>) {
			return std_m::parameters_of(reflect_general_func_type<F>()).size();
		} else {
			return std::nullopt;
		}
	}

	// Gaila C++ neturi https://en.wikipedia.org/wiki/Bottom_type
	template<general_func_type_deducible F, size_t I = 0>
	using function_argument_t = AA_SPLICE(I < get_function_arity<F>().value()
		? std_m::parameters_of(reflect_general_func_type<F>())[I] : ^^void);

	template<class F, class... A>
	concept func_res_same_as_any = (sizeof...(A) != 0) && same_as_any<function_result_t<F>, A...>;



	template<class T, size_t = 0>
	struct tuple_unit {
		// Member types
		using value_type = T;
		using reference = value_type &;
		using const_reference = const value_type &;
		using pointer = std::remove_reference_t<value_type> *;
		using const_pointer = const std::remove_reference_t<value_type> *;

		// Comparisons
		friend constexpr bool operator==(const tuple_unit &, const tuple_unit &) = default;
		friend constexpr auto operator<=>(const tuple_unit &, const tuple_unit &) = default;

		// Special member functions
		constexpr tuple_unit() requires (!const_forwardable_defaultable<value_type>) = default;

		constexpr tuple_unit() requires (const_forwardable_defaultable<value_type>) : value{default_value} {}

		template<class... A>
			requires (constructible_from_smth<value_type, A...>)
		constexpr tuple_unit(A &&... args) : value{AA_FWD(args)...} {}

		// Member objects
		// Atributas no_unique_address sumažina tuple dydį, kai naudojami tušti objektai, bet nesumažina iki minimalaus dydžio.
		// Pvz: 'sizeof(aa::tuple<std::monostate, int, std::monostate, int, std::monostate, double, std::monostate>)', šio tuple dydis be atributo yra 40 baitų, su atributu dydis tampa 24 baitai, o minimalus dydis yra 16 baitų.
		template<class H>
		constexpr auto && operator()(this H && self) {
			return AA_FWD(self).value;
		}

		template<size_t = 0, class H>
		constexpr auto && get(this H && self) {
			return AA_FWD(self).value;
		}

		static consteval size_t tuple_size() { return 1; }

		[[no_unique_address]] value_type value;
	};

	// Negalime paveldėti iš T ar iš kokio kito tuščio tipo, nes kažkodėl tada tuple dydis padidėja.
	template<empty_const_forwardable_defaultable T, size_t I>
	struct tuple_unit<T, I> {
		// Member types
		using value_type = T;
		using reference = value_type;
		using const_reference = value_type;
		using pointer = const value_type *;
		using const_pointer = const value_type *;

		// Comparisons
		friend consteval bool operator==(tuple_unit, tuple_unit) = default;
		friend consteval std::strong_ordering operator<=>(tuple_unit, tuple_unit) = default;

		// Member objects
		static consteval value_type operator()() { return default_value; }

		template<size_t = 0>
		static consteval value_type get() { return default_value; }

		static consteval size_t tuple_size() { return 1; }

		// Special member functions
		template<class... A>
			requires (std::constructible_from<value_type, A...>)
		consteval tuple_unit(A &&...) {}
	};

	template<class T>
	concept complete_tuple_size = complete_like<std::tuple_size<std::remove_reference_t<T>>>;

	template<complete_tuple_size T>
	consteval size_t get_tuple_size() { return std::tuple_size_v<std::remove_reference_t<T>>; }

	template<class T, size_t I>
	concept complete_tuple_element = complete_like<std::tuple_element<I, std::remove_reference_t<T>>>;

	template<size_t I, complete_tuple_element<I> T>
	using tuple_element_t = std::tuple_element_t<I, std::remove_reference_t<T>>;



	// https://docs.libreoffice.org/o3tl/html/temporary_8hxx_source.html
	template<not_cvr_forwardable T>
	[[nodiscard, gnu::always_inline]]
	constexpr T & stay(T && x = default_value)
	{
		// Turime atlikti cast, kitaip meta klaidą.
		return AA_FWD((x));
	}

	// T čia neturi būti tuple_like, nes tuple_like tipo visi get validūs, o čia tikrinamas tik vienas get.
	template<class T, size_t I>
	concept member_get_exists = requires(T && t) {
		AA_FWD(t).template get<I>();
	};

	template<class T, size_t I>
	concept adl_get_exists = requires(T && t) {
		get<I>(AA_FWD(t));
	};

	template<class T, size_t I>
	concept structure_bindable = requires(T && t) {
		{
			([&t] {
				[[maybe_unused]] auto && [...elems] = AA_FWD(t);
				return get_cw<(I) < sizeof...(elems)>();
			})()
		} -> std::same_as<constant<true>>;
	};

	template<class T, size_t I>
	concept gettable_like = class_like<T>
		&& (member_get_exists<T, I> || adl_get_exists<T, I> || structure_bindable<T, I>);

	// Negalime turėti funkcijos, nes neišeina turėti function aliases patogių.
	// https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2023/p2769r1.html
	template<size_t I, gettable_like<I> T>
	constexpr decltype(auto) get_element(T && t)
	{
		// Negalime tiesiog naudoti structured bindings, nes taip negalėtume atskirti atvejo, kai get gražina value, o ne reference tipą. Tokiu atveju structured binding sukuria rvalue reference kintamąjį, o ne value tipo kintamąjį. Ir taip pat su šia realizacija galime naudoti tipus, kurie pilnai nerealizuoja tuple protokolo.
		/**/ if constexpr (member_get_exists<T, I>)		return AA_FWD(t).template get<I>();
		else if constexpr (adl_get_exists<T, I>)		return get<I>(AA_FWD(t));
		else {
			auto && [...elems] = AA_FWD(t);
			return std::forward_like<T>(AA_EXPAND(elems)[I]);
		}
	}

	template<class T> constexpr decltype(auto) get_0(T && t) { return get_element<0>(AA_FWD(t)); }
	template<class T> constexpr decltype(auto) get_x(T && t) { return get_element<0>(AA_FWD(t)); }
	template<class T> constexpr decltype(auto) get_key(T && t) { return get_element<0>(AA_FWD(t)); }

	template<class T> constexpr decltype(auto) get_1(T && t) { return get_element<1>(AA_FWD(t)); }
	template<class T> constexpr decltype(auto) get_y(T && t) { return get_element<1>(AA_FWD(t)); }
	template<class T> constexpr decltype(auto) get_val(T && t) { return get_element<1>(AA_FWD(t)); }

	template<class T> constexpr decltype(auto) get_2(T && t) { return get_element<2>(AA_FWD(t)); }
	template<class T> constexpr decltype(auto) get_z(T && t) { return get_element<2>(AA_FWD(t)); }

	template<class T> constexpr decltype(auto) get_3(T && t) { return get_element<3>(AA_FWD(t)); }

	template<size_t I, gettable_like<I> T>
	using get_result_t = std::invoke_result_t<t<&get_element<I, T>>, T>;

	template<auto... A>
	consteval auto get_call() {
		return ([]<class_like F>(const F &) static consteval { return &F::template operator()<A...>; });
	}

	template<class... A>
	consteval auto get_call() {
		return ([]<class_like F>(const F &) static consteval { return &F::template operator()<A...>; });
	}

	consteval auto get_call() {
		return ([]<class_like F>(const F &) static consteval { return &F::template operator()<>; });
	}

	// https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2024/p2989r2.pdf
	// Nepaverčiame konstantos į consteval funkciją, nes tada dar turėtume apibrėžti constexpr funkciją tai vienu ir kitu atveju turėtume tiek pat materialių esybių.
	template<auto C, class_like F, class... A>
		requires (invocable_ptr<std::invoke_result_t<t<C>, const F &>, F, A...>)
	[[gnu::always_inline]]
	constexpr decltype(auto) invoke(F && f = default_value, A &&... args)
	{
		/*  */ if constexpr (member_fnc_ptr_like<std::invoke_result_t<t<C>, const F &>>) {
			return (AA_FWD(f).*C(std::as_const(f)))(AA_FWD(args)...);

		} else if constexpr (member_obj_ptr_like<std::invoke_result_t<t<C>, const F &>>) {
			return AA_FWD(f).*C(std::as_const(f));

		} else {
			return C(std::as_const(f))(AA_FWD(args)...);
		}
	}

	template<class F, class... A>
		requires (sizeof...(A) != 0)
	consteval std::optional<size_t> get_greedy_invoke_arity()
	{
		constexpr auto [...ARGS_INDEXES] = get_index_sequence<sizeof...(A) + 1>();
		template for (constexpr size_t I : {ARGS_INDEXES...})
		{
			constexpr auto [...J] = get_index_sequence<sizeof...(A) - I>();
			if constexpr (std::invocable<F, AA_EXPAND(A)[J]...>) {
				return sizeof...(J);
			}
		}
		return std::nullopt;
	}

	template<class F, class... A>
		requires (sizeof...(A) != 0)
	consteval std::optional<size_t> get_rev_greedy_invoke_arity()
	{
		constexpr auto [...ARGS_INDEXES] = get_index_sequence<sizeof...(A) + 1>();
		template for (constexpr size_t I : {ARGS_INDEXES...})
		{
			constexpr auto [...J] = get_index_sequence<sizeof...(A) - I>();
			if constexpr (std::invocable<F, AA_EXPAND(A)[J + I]...>) {
				return sizeof...(J);
			}
		}
		return std::nullopt;
	}

	// Nesijaudinant galima naudoti tag tipus kaip funkcijų parametrus.
	// https://www.fluentcpp.com/2021/03/05/stdindex_sequence-and-its-improvement-in-c20/
	// Jei lambdą iškeltume į funkciją, tai ji jokio funkcionalumo nesuteiktų, nes patogiau kiekvienu atveju būtų ne ją naudoti, o atitinkamą invoke.
	// apply ir invoke funktoriai, o ne funkcijos, nes sutaupome vieną funkcijos iškvietimą:
	// Funkcijos atvejis: apply -> invoke -> f
	// Funktoriaus atvejis: apply (invoke) -> f
	// Taip pat mažiau kompiliatoriui tenka generuoti esybių, nes pernaudojami template parametrai.
	// Negalime tiesiog naudoti __integer_pack(N)... vietoje I, nes meta klaidą:
	// sorry, unimplemented: '__integer_pack(N)' is not the entire pattern of the pack expansion
	template<class F, class... A>
		requires (get_greedy_invoke_arity<F, A...>().has_value())
	[[gnu::always_inline]]
	constexpr decltype(auto) greedy_invoke(F && f = default_value, A &&... args)
	{
		[[maybe_unused]] constexpr auto [...J] =
			get_index_sequence<get_greedy_invoke_arity<F, A...>().value()>();

		return std::invoke(AA_FWD(f), AA_FWD(AA_EXPAND(args)[J])...);
	}

	template<class F, class... A>
		requires (get_rev_greedy_invoke_arity<F, A...>().has_value())
	[[gnu::always_inline]]
	constexpr decltype(auto) rev_greedy_invoke(F && f = default_value, A &&... args)
	{
		[[maybe_unused]] constexpr auto [...J] =
			get_index_sequence<get_rev_greedy_invoke_arity<F, A...>().value()>();
		[[maybe_unused]] constexpr size_t I = (sizeof...(A) - sizeof...(J));

		return std::invoke(AA_FWD(f), AA_FWD(AA_EXPAND(args)[J + I])...);
	}



	template<class W, class... A>
		requires (invoke_res_diff_from<W, void, A...> || (sizeof...(A) == 0))
	[[nodiscard, gnu::always_inline]]
	constexpr decltype(auto) unwrap(W && w = default_value, A &&... args)
	{
		if constexpr (invoke_res_diff_from<W, void, A...>) {
			return std::invoke(AA_FWD(w), AA_FWD(args)...);
		} else {
			return AA_FWD(w);
		}
	}

	template<class W, class... A>
	using unwrap_result_t = std::invoke_result_t<t<&unwrap<W, A...>>, W, A...>;

	template<class W, class... A>
	concept unwrap_res_bool_testable = bool_testable<unwrap_result_t<W, A...>>;

	template<bool COND, class L, class R, class... A>
	[[nodiscard, gnu::always_inline]]
	constexpr decltype(auto) ternary(L && l = default_value, R && r = default_value, A &&... args)
	{
		if constexpr (COND)		return unwrap(AA_FWD(l), AA_FWD(args)...);
		else					return unwrap(AA_FWD(r), AA_FWD(args)...);
	}

	// statement-expressions are not allowed outside functions nor in template-argument lists
	template<class T, size_t N = 0>
	concept tuple_like = (get_tuple_size<T>() >= N) && ([] static {
		constexpr auto [...I] = get_index_sequence<get_tuple_size<T>()>();
		return (... && std::constructible_from<tuple_element_t<I, T>, get_result_t<I, T>>);
	})();

	template<class F, class T, class... A>
		requires (std::invocable<F, T &, A...>)
	[[nodiscard, gnu::always_inline]]
	constexpr T & extend(T & t, F && f = default_value, A &&... args)
	{
		std::invoke(AA_FWD(f), t, AA_FWD(args)...);
		return t;
	}

	template<class F, class T, size_t... I>
	concept constructible_to_tuple = nude_different_from<F, T>
		&& (... && std::constructible_from<tuple_element_t<I, T>, get_result_t<I, F>>);



	// Naudojame constexpr algoritmą, kad surasti indeksą, nes lygiai taip pat ir GCC daro.
	template<class U, class... T>
	consteval std::optional<size_t> get_index()
	{
		constexpr auto [...INDEXES] = get_index_sequence<sizeof...(T)>();
		template for (constexpr size_t I : {INDEXES...})
		{
			if constexpr (std::same_as<U, AA_EXPAND(T)[I]>) {
				return I;
			}
		}
		return std::nullopt;
	}

	template<auto V, auto... A>
	consteval std::optional<size_t> get_index()
	{
		return get_index<constant<V>, constant<A>...>();
	}

	template<auto V, t<V>... A>
	consteval std::optional<size_t> get_index_alike()
	{
		return get_index<constant<V>, constant<A>...>();
	}

	template<class, class...>
	struct basic_tuple;

	template<>
	struct basic_tuple<std::index_sequence<>> {
		// Member types
		using tuple_type = basic_tuple;

		// Capacity
		static consteval size_t tuple_size() { return 0; }

		// Comparisons
		friend consteval std::strong_ordering operator<=>(tuple_type, tuple_type) = default;
	};

	// https://danlark.org/2020/04/13/why-is-stdpair-broken/
	// https://en.wikipedia.org/wiki/Tuple
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpadded"
	template<size_t... S, class... T>
	struct basic_tuple<std::index_sequence<S...>, T...> : tuple_unit<T, S>... {
#pragma GCC diagnostic pop
		// Member types
		using tuple_type = basic_tuple;

		template<size_t I>
		using unit_type = tuple_unit<T...[I], I>;

		template<size_t I>
		using value_type = value_type_in_use_t<unit_type<I>>;

		template<size_t I>
		using reference = reference_in_use_t<unit_type<I>>;

		template<size_t I>
		using const_reference = const_reference_in_use_t<unit_type<I>>;

		template<size_t I>
		using pointer = pointer_in_use_t<unit_type<I>>;

		template<size_t I>
		using const_pointer = const_pointer_in_use_t<unit_type<I>>;

		// Member constants
		template<class U>
		static consteval size_t index() { return get_index<U, T...>().value(); }

		// Capacity
		static consteval size_t tuple_size() { return sizeof...(T); }

		// Comparisons
		friend constexpr bool operator==(const tuple_type &, const tuple_type &) = default;
		friend constexpr auto operator<=>(const tuple_type &, const tuple_type &) = default;

		// Element access
		template<size_t I, class H>
		constexpr decltype(auto) operator[](this H && self, constant<I> = default_value) {
			return AA_FWD(self).template get<I>();
		}

		template<size_t I, class H>
			requires (!empty_const_forwardable_defaultable<value_type<I>>)
		constexpr auto && get(this H && self, constant<I> = default_value) {
			return AA_FWD(self).unit_type<I>::value;
		}

		template<size_t I>
			requires (empty_const_forwardable_defaultable<value_type<I>>)
		static consteval auto get(constant<I> = default_value) { return unit_type<I>::operator()(); }


		template<class U, class H>
		constexpr decltype(auto) operator[](this H && self, std::type_identity<U> = default_value) {
			return AA_FWD(self).template get<U>();
		}

		template<class U, class H>
			requires (!empty_const_forwardable_defaultable<value_type<index<U>()>>)
		constexpr auto && get(this H && self, std::type_identity<U> = default_value) {
			return AA_FWD(self).unit_type<index<U>()>::value;
		}

		template<class U>
			requires (empty_const_forwardable_defaultable<value_type<index<U>()>>)
		static consteval auto get(std::type_identity<U> = default_value) { return unit_type<index<U>()>::operator()(); }

		// Special member functions
		template<constructible_to<value_type<S>>... U>
		constexpr basic_tuple(U &&... u) : unit_type<S>{AA_FWD(u)}... {}

		template<size_t... I, constructible_to<value_type<I>>... U>
			requires (!!sizeof...(I))
		constexpr basic_tuple(std::index_sequence<I...>, U &&... u) : unit_type<I>{AA_FWD(u)}... {}

		// Pvz: tuple<unit<int>> a = tuple{tuple{unit{1}}}; Neįmanoma šio konstruktoriaus sumaišyti su kitu konstruktoriumi.
		template<constructible_to_tuple<tuple_type, S...> U>
		constexpr basic_tuple(U && u) : unit_type<S>{get_element<S>(AA_FWD(u))}... {}

		constexpr basic_tuple() = default;
	};

	template<class... T>
	using tuple = basic_tuple<std::make_index_sequence<sizeof...(T)>, T...>;

	// Reikia deduction guide, kitaip nesikompiliuos toks kodas: aa::tuple _ = {2, 4u, 5.0, 8.f};
	template<class... T>
	basic_tuple(T &&...) -> tuple<T...>;

	template<class T1>
	using unit = tuple<T1>;

	template<class T1, class T2 = T1>
	using pair = tuple<T1, T2>;

	template<class T1, class T2 = T1, class T3 = T2>
	using triplet = tuple<T1, T2, T3>;

	template<class T1, class T2 = T1, class T3 = T2, class T4 = T3>
	using quartet = tuple<T1, T2, T3, T4>;

	template<class T1, class T2 = T1, class T3 = T2, class T4 = T3, class T5 = T4>
	using quintet = tuple<T1, T2, T3, T4, T5>;

	template<class T1, class T2 = T1, class T3 = T2, class T4 = T3, class T5 = T4, class T6 = T5>
	using sextet = tuple<T1, T2, T3, T4, T5, T6>;



	template<auto... A>
	struct sequence {
		template<size_t I>
		using value_type = t<A...[I]>;

		template<auto V>
		static consteval size_t index() { return get_index<V, A...>().value(); }

		static consteval size_t tuple_size() { return sizeof...(A); }

		template<size_t I>
		static consteval auto operator[](constant<I> = default_value) { return A...[I]; }

		template<size_t I>
		static consteval auto get(constant<I> = default_value) { return A...[I]; }

		friend consteval std::strong_ordering operator<=>(sequence, sequence) = default;
	};

	template<>
	struct sequence<> {
		static consteval size_t tuple_size() { return 0; }

		friend consteval std::strong_ordering operator<=>(sequence, sequence) = default;
	};



	// https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2020/p2098r1.pdf
	template<class T, template<class...> class F>
	concept specialization_of = ([]<class... A>(std::type_identity<F<A...>>) static { return true; })(get_tw<std::remove_cvref_t<T>>());

	template<sized_contiguous_range T>
	using range_char_traits_t = type_in_c_t<([] static {
		if constexpr (uses_traits_type<T>) {
			return get_tw<traits_type_in_use_t<T>>();
		} else {
			// Darome prielaidą, kad char_traits yra apibrėžtas su visais tipais.
			return get_tw<std::char_traits<std_r::range_value_t<T>>>();
		}
	})()>;

	template<class T, class U>
	concept same_range_char_traits_as = std::same_as<range_char_traits_t<T>, U>;

	template<class T>
	concept range_uses_traits_type = sized_contiguous_range<T> &&
		std::same_as<char_type_in_use_t<range_char_traits_t<T>>, std_r::range_value_t<T>>;

	template<class T>
	concept regular_unsigned_integral = std::unsigned_integral<T> && std::has_single_bit(numeric_digits<T>());

	// Nors galėtume paveldėti tiesiog iš first, bet to nedarome, kad nekurti nereikalingų paveldėjimo ryšių.
	template<class T, class... A>
	using first_not_t = A...[get_index_alike<false, std::same_as<T, A>...>().value()];

	// Reikia using šio, nes testavimui reikėjo sukurti tuple su 100 elementų ir nėra variantas turėti 100 using'ų.
	template<template<class...> class T, auto F, size_t N>
	using filled_t = type_in_c_t<([] static {
		constexpr auto [...I] = get_index_sequence<N>();
		return get_tw<T<type_in_c_t<invoke<get_call<I>()>(F)>...>>();
	})()>;

	// GCC 15.1.0 BUG: ICE with 'return (... && requires { requires std::constructible_from<typename T::value_type<I>, get_result_t<I, T>>; })'
	// Netikriname ar 'std::constructible_from<typename T::value_type<I>, get_result_t<I, T>>', nes tai patikrins tuple_like.
	template<class T>
	concept new_tuple_like = (requires { { T::tuple_size() } -> nude_same_as<size_t>; }) && ([] static {
		[[maybe_unused]] constexpr auto [...I] = get_index_sequence<T::tuple_size()>();
		return (... && requires { typename T::value_type<I>; });
	})();

	template<class T, size_t N = 0>
	concept uniform_tuple_like = (tuple_like<T, N> && ([] static {
		constexpr auto [...I] = get_index_sequence<get_tuple_size<T>()>();
		return same_as_every<tuple_element_t<I, T>...>;
	})());

	template<class T, size_t N = 0>
	concept fixed_string_like = range_uses_traits_type<T> && uniform_tuple_like<T, N>;

	template<class F, size_t N>
	concept constexprifier_like = (N != 0) && ([] static {
		constexpr auto [...I] = get_index_sequence<N>();
		return same_as_every<std::invoke_result_t<t<get_call<I>()>, F>...>;
	})();

	template<size_t N, constexprifier_like<N> F>
	consteval auto get_constexprifier_table(const F & f) {
		constexpr auto [...I] = get_index_sequence<N>();
		return std::array<std::invoke_result_t<t<get_call<0uz>()>, F>, N>{get_call<I>()(f)...};
	}

	template<size_t N, constexprifier_like<N> F, class... A>
		requires (invocable_ptr<std::invoke_result_t<t<get_call<0uz>()>, F>, F, A...>)
	[[gnu::always_inline]]
	constexpr decltype(auto) constexprify(const size_t i, F && f = default_value, A &&... args)
	{
		if constexpr (member_fnc_ptr_like<std::invoke_result_t<t<get_call<0uz>()>, F>>) {
			return (AA_FWD(f).*get_constexprifier_table<N>(f)[i])(AA_FWD(args)...);
		} else {
			return get_constexprifier_table<N>(f)[i](AA_FWD(args)...);
		}
	}



	template<class T>
	using propagate_const_t = type_in_c_t<invoke<get_call<T>()>([]<class U>(this const auto lambda) {
		/*  */ if constexpr (pointer_like<U>) {
			return get_tw<type_in_c_t<invoke<get_call<std::remove_pointer_t<U>>()>(lambda)> *const>();

		} else if constexpr (lvalue_reference_like<U>) {
			return get_tw<type_in_c_t<invoke<get_call<std::remove_reference_t<U>>()>(lambda)> &>();

		} else if constexpr (rvalue_reference_like<U>) {
			return get_tw<type_in_c_t<invoke<get_call<std::remove_reference_t<U>>()>(lambda)> &&>();

		} else {
			return get_tw<const U>();
		}
	})>;

	template<class U, class V, class T>
	concept in_relation_with = clad_relation<T, const U &, const V &>;

	template<class U, class T>
	concept hashable_by = clad_invoke_res_same_as<T, size_t, const U &>;

	template<class U, template<class> class T>
	concept hashable_by_template = (hashable_by<U, T<U>> && forwardable_constructible_from<T<U>>);

	// https://mathworld.wolfram.com/Hypermatrix.html
	template<class T, size_t... N>
		requires (!!sizeof...(N))
	using array_t = type_in_c_t<invoke<get_call<N...>()>([]<size_t I1, size_t... I>(this const auto lambda) {
		if constexpr (sizeof...(I)) {
			return get_tw<std::array<type_in_c_t<invoke<get_call<I...>()>(lambda)>, I1>>();

		} else {
			return get_tw<std::array<T, I1>>();
		}
	})>;

	// Netikriname ar INVOCABLE yra funkcijos rodyklė, nes gali būti naudinga naudoti šiuos tipus ir su objektais.
	// Yra neleidžiama gauti std funkcijų adresų, bet visų atvejų atskirų neišrašysime, kai būtų toks adresas paduotas.
	template<general_func_type_deducible auto FUNC, class FRONT_LIST = sequence<>, class BACK_LIST = sequence<>>
		requires ((FRONT_LIST::tuple_size() + BACK_LIST::tuple_size()) <= get_function_arity<t<FUNC>>().value())
	consteval auto get_lift()
	{
		constexpr auto [...F] = c<FRONT_LIST>();
		constexpr auto [...B] = c<BACK_LIST>();
		constexpr auto [...I] = get_index_sequence<get_function_arity<t<FUNC>>().value() - sizeof...(F) - sizeof...(B)>();

		return ([](function_argument_t<t<FUNC>, I + sizeof...(F)>... args) static-> decltype(auto) {
			return std::invoke(FUNC,
				F...,
				AA_FWD(args)...,
				B...);
		});
	}

	template<auto FUNC, class FRONT_LIST = sequence<>, class BACK_LIST = sequence<>>
	using lift_t = t<get_lift<FUNC, FRONT_LIST, BACK_LIST>()>;



	// https://en.cppreference.com/w/cpp/language/implicit_cast.html#Integral_conversions
	// Kai pirminis tipas yra signed ir rezultato tipas yra unsigned ir jis didesnis, tada reikšmė yra sign-extended. Todėl reikia šios funkcijos.
	template<std::integral T, std::integral X>
	constexpr T sign_cast(const X x) {
		if constexpr (std::unsigned_integral<T>)	return init<T>(unsign(x));
		else										return init<T>(x);
	}

	template<std::integral U = size_t, std::unsigned_integral T>
	constexpr U int_exp2(const T x) {
		return c(U{1}) << x;
	}

	// T yra tipas, kurio bitus skaičiuosime, U nurodo kokiu tipu pateikti rezultatus.
	// [0, digits<T>) ∪ {0b(1)_digits<T>}
	template<std::integral U = size_t, std::unsigned_integral T>
	constexpr U int_log2(const T x) {
		return c(U{numeric_digits<std::make_signed_t<T>>()}) - sign_cast<U>(std::countl_zero(x));
	}

	// Naudojamas size_t tipas kaip konstantos tipas, o ne sekančio dydžio integer tipas, nes konstanta
	// turėtų būti naudojama malloc ir panašiuose kontekstuose, o ten reikalaujama size_t tipo išraiška.
	// T turi turėti unique object representations, nes kitaip neišeis patikimai apskaičiuoti konstantos.
	//
	// Vietoje byte negalime naudoti uint8_t, nes jei sistemoje baitas būtų ne 8 bitų, tas tipas nebus apibrėžtas.
	template<representable_values_computable T>
	consteval uintmax_t get_representable_values() {
		return int_exp2(sizeof(T) * numeric_digits<std::byte>());
	}

	template<class F, class... A>
	concept out_unary_invocable = lvalue_reference_like<function_argument_t<F>>
		&& forwardable_constructible_from<std::remove_reference_t<function_argument_t<F>>, A...>;

	template<class F, class... A>
		requires (out_unary_invocable<F, A...>)
	constexpr auto make(F && f = default_value, A &&... args)
	{
		using value_type = std::remove_reference_t<function_argument_t<F>>;
		if constexpr (!sizeof...(A)) {
			value_type d;
			std::invoke(AA_FWD(f), d);
			return d;
		} else {
			value_type d = {AA_FWD(args)...};
			std::invoke(AA_FWD(f), d);
			return d;
		}
	}

	template<auto EMPTY = default_value, class F, class... A>
		requires (out_unary_invocable<F, A...> && clad_constructible_to<t<EMPTY>, std::remove_reference_t<function_argument_t<F>>>)
	constexpr std::remove_reference_t<function_argument_t<F>> make_if(F && f = default_value, A &&... args)
	{
		using value_type = std::remove_reference_t<function_argument_t<F>>;
		if constexpr (!sizeof...(A)) {
			value_type d;
			if (std::invoke_r<bool>(AA_FWD(f), d))
				return d; else return EMPTY;
		} else {
			value_type d = {AA_FWD(args)...};
			if (std::invoke_r<bool>(AA_FWD(f), d))
				return d; else return EMPTY;
		}
	}

	template<class F, class... A>
		requires (out_unary_invocable<F, A...>)
	constexpr std::optional<std::remove_reference_t<function_argument_t<F>>> make_opt(F && f = default_value, A &&... args)
	{
		using value_type = std::remove_reference_t<function_argument_t<F>>;
		if constexpr (!sizeof...(A)) {
			value_type d;
			if (std::invoke_r<bool>(AA_FWD(f), d))
				return d; else return std::nullopt;
		} else {
			value_type d = {AA_FWD(args)...};
			if (std::invoke_r<bool>(AA_FWD(f), d))
				return d; else return std::nullopt;
		}
	}

	template<class T>
	constexpr auto to_pointer(T & t) {
		if constexpr (std::indirectly_readable<T>) {
			return std::to_address(t);
		} else {
			return std::addressof(t);
		}
	}

	template<class T>
	constexpr decltype(auto) to_reference(T & t) {
		if constexpr (std::indirectly_readable<T>) {
			return *t;
		} else {
			return t;
		}
	}



	// Galėtume vietoje _1 naudoti std::ignore. Bet minėtos konstantos tipas nėra tuščias.
	// Taip pat jei reiktų negalėtume to pačio parametro su skirtingomis konstantomis specializuoti.
	//
	// Comparators do not declare is_transparent, nes jų ir taip neišeitų panaudoti su c++ standarto konteineriais.
	//
	// Mes nurodome dešinės pusės operandą su template parametru, nes realizuojame šią gražią elgseną: sakykime turime
	// objektą tipo less<3>, šio objekto operator() grąžins true tik tada kai paduotas kintamasis bus mažesnis už 3.
	template<auto R = get_tw<void>()>
	struct less {
		static consteval t<R> value() { return R; }

		template<std::totally_ordered_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l < R; }
	};

	template<>
	struct less<get_tw<void>()> {
		template<auto R, std::totally_ordered_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l < R; }
	};

	template<auto R = get_tw<void>()>
	struct less_equal {
		static consteval t<R> value() { return R; }

		template<std::totally_ordered_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l <= R; }
	};

	template<>
	struct less_equal<get_tw<void>()> {
		template<auto R, std::totally_ordered_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l <= R; }
	};

	template<auto R = get_tw<void()>>
	struct greater {
		static consteval t<R> value() { return R; }

		template<std::totally_ordered_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l > R; }
	};

	template<>
	struct greater<get_tw<void>()> {
		template<auto R, std::totally_ordered_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l > R; }
	};

	template<auto R = get_tw<void()>>
	struct greater_equal {
		static consteval t<R> value() { return R; }

		template<std::totally_ordered_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l >= R; }
	};

	template<>
	struct greater_equal<get_tw<void>()> {
		template<auto R, std::totally_ordered_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l >= R; }
	};

	template<auto R = get_tw<void>()>
	struct equal_to {
		static consteval t<R> value() { return R; }

		template<std::equality_comparable_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l == R; }
	};

	template<>
	struct equal_to<get_tw<void>()> {
		template<auto R, std::equality_comparable_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l == R; }
	};

	template<auto R = get_tw<void>()>
	struct not_equal_to {
		static consteval t<R> value() { return R; }

		template<std::equality_comparable_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l != R; }
	};

	template<>
	struct not_equal_to<get_tw<void>()> {
		template<auto R, std::equality_comparable_with<t<R>> L>
		static constexpr bool operator()(const L & l) { return l != R; }
	};



	// Parameter pack negali susidėti iš daug elementų todėl šitą funkciją reiktų naudoti tik kai reikia mažai
	// iteracijų. Tačiau toks iteravimas greitesnis, nes nereikia prižiūrėti papildomo ciklo kintamojo.
	//
	// Greitaveika nenukenčia padavinėjant template parametrus todėl neturime funkcijos užklojimo kito.
	// P yra value tipas, nes funktoriai, kurie bus kviečiami daug kartų yra taip padavinėjami. Kitaip P tipas būtų rvalue reference.
	template<size_t N, class F, class... A>
		requires ((N != 0) && invocable_like<F, sizeof...(A)>)
	constexpr void repeat(F && f, A &&... args)
	{
		constexpr auto [...INDEXES] = get_index_sequence<N>();
		if constexpr (std::invocable<F &, A &...>) {
			template for (constexpr size_t _ : {INDEXES...}) {
				std::invoke(f, args...);
			}
		} else {
			template for (constexpr size_t I : {INDEXES...}) {
				aa::invoke<get_call<I>()>(f, args...);
			}
		}
	}



	template<class T, class... A>
	using next_type_t = A...[(get_index<T, A...>().value() + 1)];

	template<std::integral T>
	using next_int_t = next_type_t<T,
		int8_t, int16_t, int32_t, int64_t, void,
		uint8_t, uint16_t, uint32_t, uint64_t, void>;

	template<std::integral T>
	using prev_int_t = next_type_t<T,
		int64_t, int32_t, int16_t, int8_t, void,
		uint64_t, uint32_t, uint16_t, uint8_t, void>;

	template<std::integral X>
	constexpr auto uprank(const X x) {
		return sign_cast<next_int_t<X>>(x);
	}

	template<std::integral X>
	constexpr auto downrank(const X x) {
		return sign_cast<prev_int_t<X>>(x);
	}



	template<class T>
	concept allocator_like = std::__allocator_like<T>;

	template<class T>
	concept overaligned = (alignof(T) > alignof(std::max_align_t));

	template<class A>
	concept unary_deallocate_exists = allocator_like<A> && requires(A && a, const pointer_in_use_t<std::allocator_traits<A>> p) {
		AA_FWD(a).deallocate(p);
	};

	template<allocator_like ALLOC>
	struct default_deallocate {
		// Member types
		using allocator_type = ALLOC;
		using allocator_traits = std::allocator_traits<allocator_type>;
		using value_type = value_type_in_use_t<allocator_traits>;
		using size_type = size_type_in_use_t<allocator_traits>;
		using difference_type = difference_type_in_use_t<allocator_traits>;
		using pointer = pointer_in_use_t<allocator_traits>;
		using const_pointer = const_pointer_in_use_t<allocator_traits>;

		// Member functions
		static constexpr void operator()(const pointer p, const size_type n)
			requires (!unary_deallocate_exists<allocator_type>)
		{
			c<allocator_type>().deallocate(p, n);
		}

		static constexpr void operator()(const pointer p)
			requires (unary_deallocate_exists<allocator_type>)
		{
			c<allocator_type>().deallocate(p);
		}
	};



	// Neturime generic char argumento, nes std::print veikia tik su char.
	template<class F, class... A>
	concept unwrappable_for_log = (std::formattable<F, char> && sizeof...(A) == 0)
		|| get_rev_greedy_invoke_arity<F, std::FILE *, A...>().has_value();

	template<class F, class... A>
		requires (unwrappable_for_log<F, A...>)
	[[gnu::always_inline]]
	constexpr void unwrap_log(F && f = default_value, std::FILE * const stream = stdout, A &&... args)
	{
		if constexpr (std::formattable<F, char> && sizeof...(A) == 0) {
			std::print(stream, "{}", AA_FWD(f));

		} else {
			rev_greedy_invoke(AA_FWD(f), auto{stream}, AA_FWD(args)...);
		}
	}

}



// Negalime tikrinti ar prieš šį momentą tuple_size<T> buvo deklaruotas tipas ar ne, nes įeitume į begalinį
// ciklą. Reiškia turi mums pats tipas pranešti ar jis nori būti laikomas kaip tuple like tipas.
template<aa::new_tuple_like T>
struct std::tuple_size<T> : aa::constant<T::tuple_size()> {};

template<size_t I, aa::new_tuple_like T>
struct std::tuple_element<I, T> : std::type_identity<typename T::value_type<I>> {};

template<aa::enum_like T>
struct std::numeric_limits<T> : std::numeric_limits<std::underlying_type_t<T>> {};
