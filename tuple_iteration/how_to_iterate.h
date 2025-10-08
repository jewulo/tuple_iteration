#pragma once
#include <tuple>
#include <iostream>

// https://www.cppstories.com/2022/tuple-iteration-basics/

namespace how_to_iterate_h
{
	void run_1()
	{
		std::tuple tp{ 42, 10.5, "hello" };

		// imaginary code - this does not compile,
		// you cannot loop directly over a tuple
		// error: no viable 'begin' function available
		/*
		for (auto& elem : tp)
		{
			std::cout << elem << ", ";
		}
		*/

		// instead, you have to access each element by index
		std::cout << std::get<0>(tp) << ", ";
		std::cout << std::get<1>(tp) << ", ";
		std::cout << std::get<2>(tp) << "\n";
	}

	//... but you can use tempale techniques to iterate over a tuple
	template <typename T>
	void printElem(const T& elem)
	{
		std::cout << elem << ", ";
	}

	template <typename TupleT, std::size_t... Is>
	void printTupleManual(const TupleT& tp)
	{
		(printElem(std::get<Is>(tp)), ...); // fold expression, c++17
		std::cout << "\n";
	}

	void run_2()
	{
		std::tuple tp{ 42, 10.5, "hello" };

		printTupleManual<decltype(tp), 0, 1, 2>(tp);	// this works
		printTupleManual<std::tuple<int, double, const char*>, 0, 1, 2>(tp); // this will work
		printTupleManual(tp);							// this also works
	}
}