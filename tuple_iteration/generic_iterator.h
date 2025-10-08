#pragma once

#include <iostream>
#include <tuple>

// https://www.cppstories.com/2022/tuple-iteration-basics/

// Meet Index Sequence

namespace generic_iterator_h
{
	// helper alias template
	template <class T, T... Ints>
	class integer_sequence;

	// utilising the helper alias template to generate index sequences
	template <std::size_t... Is>
	using index_sequence = integer_sequence<std::size_t, Is...>;

	// using the standard library template to generate index sequences
	template <typename T>
	void printElem(const T& x)
	{
		std::cout << x << ", ";
	}

	template <typename TupleT, std::size_t... Is>
	void printTupleManual(const TupleT& tp, std::index_sequence<Is...>)
	{
		(printElem(std::get<Is>(tp)), ...); // fold expression, c++17
		std::cout << "\n";
	}

	void run_1()
	{
		std::tuple tp{ 42, 10.5, "hello" };
		printTupleManual(tp, std::index_sequence<0, 1, 2>{}); // this works

		// or use helper function std::make_index_sequence
		printTupleManual(tp, std::make_index_sequence<3>{}); // this works

		// or get the size of the tuple automatically
		printTupleManual(tp, std::make_index_sequence<std::tuple_size<decltype(tp)>::value>{}); // this is similar to the above but more generic
		printTupleManual(tp, std::make_index_sequence<std::tuple_size_v<decltype(tp)>>{}); // same thing but more sussinct
	}

	// printTupleGetSize
	// A more generic version using printTupleManual
	template <typename TupleT, std::size_t TupSize = std::tuple_size_v<TupleT>>
	void printTupleGetSize(const TupleT& tp)
	{
		printTupleManual(tp, std::make_index_sequence<TupSize>{});
		std::cout << "\n";
	}

	void run_2()
	{
		std::tuple tp{ 42, 10.5, "hello" };

		printTupleGetSize(tp); // this works
	}
}
