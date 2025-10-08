#pragma once

#include <tuple>
#include <utility>
#include <iostream>

// https://www.cppstories.com/2022/tuple-iteration-basics/

namespace the_basics_h
{
	void run_1()
	{
		std::pair<int, double> intDouble { 10, 42.42 };

		// or with CTAD, c++17
		std::pair deducedIntDouble{ 10, 42.42 };	// deduced as std::pair<int, double>!
		std::cout << std::get<0>(deducedIntDouble) << std::endl;

		std::tuple <int, double, const char*> tup { 42, 10.5, "hello" };

		// or with CTAD, c++17
		std::tuple deducedTup { 42, 10.5, "hello" }; // deduced as std::tuple<int, double, const char*>
		auto deducedTup1 = std::make_tuple(42, 10.5, "hello"); // deduced as std::tuple<int, double, const char*>

		// with CTAD, c++17
		std::pair intDouble2{ 10, 42.2 }; // deduced as std::pair<int, double>
		intDouble2.first *= 10;

		std::cout << std::get<0>(intDouble2) << std::endl;
	}

	void run_2()
	{
		std::tuple tp { 42, 10.5, "hello" };

		// by index:
		std::get<0>(tp) *= 100;
		std::cout << std::get<0>(tp) << '\n';
		std::cout << std::get<2>(tp) << '\n';

		// by type:
		std::cout << std::get<double>(tp) << '\n';
	}
}