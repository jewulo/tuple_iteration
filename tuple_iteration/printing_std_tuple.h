#pragma once

#include <tuple>
#include <iostream>
#include <ostream>

// https://www.cppstories.com/2022/tuple-iteration-basics/

namespace printing_std_tuple_h
{
	template <typename TupleT, std::size_t... Is>
	void printTupleImp(const TupleT& tp, std::index_sequence<Is...>)
	{
		std::size_t index = 0;

		auto printElem = [&index](const auto& elem) {
			if (index++ > 0)
				std::cout << ", ";
			std::cout << elem;
		};
		
		std::cout << "(";
		(printElem(std::get<Is>(tp)), ...); // fold expression, c++17
		std::cout << ")";
	}

	template <typename TupleT, std::size_t TupSize = std::tuple_size_v<TupleT>>
	void printTuple(const TupleT& tp)
	{
		printTupleImp(tp, std::make_index_sequence<TupSize>{});
		std::cout << "\n";
	}

	void run_1()
	{
		std::tuple tp { 10, 20, "hello" };
		printTuple(tp); // this works
	}	
}

// Overload operator<< for std::tuple
namespace printing_std_tuple_h
{
	template <typename TupleT, std::size_t... Is>
	std::ostream& printTupleImp(std::ostream&  os, const TupleT& tp, std::index_sequence<Is...>)
	{
		std::size_t index = 0;

		auto printElem = [&index, &os](const auto& elem) {
			if (index++ > 0)
				os << ", ";
			os << elem;
		};

		os << "(";
		(printElem(std::get<Is>(tp)), ...); // fold expression, c++17
		os << ")";

		return os;
	}

	template <typename TupleT, std::size_t TupSize = std::tuple_size<TupleT>::value>
	std::ostream& operator <<(std::ostream& os, const TupleT& tp)
	{
		return printTupleImp(os, tp, std::make_index_sequence<TupSize>{});
	}

	void run_2()
	{
		std::tuple tp{ 10, 20, "hello from std::cout" };
		std::cout << tp << "\n"; // this works
	}
}

// Adding Indices for std::tuple
namespace printing_std_tuple_index_h
{
	template <typename TupleT, std::size_t... Is>
	std::ostream& printTupleImpIndices(std::ostream& os, const TupleT& tp, std::index_sequence<Is...>)
	{
		auto printElem = [&os](const auto& elem, std::size_t id) {
			if (id > 0)
				os << ", ";
			os << id << ": " << elem;
		};

		os << "(";
		(printElem(std::get<Is>(tp), Is), ...); // fold expression, c++17
		os << ")";

		return os;
	}

	template <typename TupleT, std::size_t TupSize = std::tuple_size<TupleT>::value>
	std::ostream& operator <<(std::ostream& os, const TupleT& tp)
	{
		return printTupleImpIndices(os, tp, std::make_index_sequence<TupSize>{});
	}

	void run()
	{
		std::tuple tp{ 10, 20, "hello from std::cout with INDEX" };
		std::cout << tp << "\n"; // this works
		std::cout << std::endl;
	}
}
