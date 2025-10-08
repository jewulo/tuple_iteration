#pragma once

#include <iostream>
#include <tuple>

// https://www.cppstories.com/2022/tuple-iteration-apply/

namespace std_apply_approach_h
{
	int sum(int a, int b, int c)
	{
		return a + b + c;
	}

	void print(std::string_view a, std::string_view b)
	{
		std::cout << "(" << a << ", " << b << ")" << "\n";
	}

	void run_1()
	{
		std::tuple numbers { 1, 2, 3 };
		std::cout << std::apply(sum, numbers) << '\n';

		std::tuple strs{ "Hello", "World" };
		std::apply(print, strs);
	}

	template <typename T>
	void printElem(const T& x)
	{
		std::cout << x << ", ";
	}

	//namespace wrong
	//{
	//	template <typename... Args>
	//	void printImpl(const Args&... tupleArgs)
	//	{
	//		std::size_t index = 0;
	//		auto printElem = [&index](const auto& x) {
	//			if (index++ > 0)
	//				std::cout << ", ";
	//			std::cout << x;
	//			};

	//		(printElem(tupleArgs), ...); // fold expression, c++17
	//	}

	//	template <typename... Args>
	//	void printTupleApplyFn(const std::tuple<Args...>& tp)
	//	{
	//		std::cout << "(";
	//		// this causes a compilation error
	//		// you need to specify template arguments explicitly, see correct version below
	//		std::apply(printImpl, tp);	// missing template arguments
	//		std::cout << ")";
	//	}

	//	void run()
	//	{
	//		std::tuple tp{ 10, 20, 3.14 };
	//		printTupleApplyFn(tp); // this casues a compilation error
	//		std::cout << "\n";
	//	}
	//}

	namespace correct
	{
		template <typename... Args>
		void printImpl(const Args&... tupleArgs)
		{
			std::size_t index = 0;
			auto printElem = [&index](const auto& x) {
				if (index++ > 0)
					std::cout << ", ";
				std::cout << x;
			};

			(printElem(tupleArgs), ...); // fold expression, c++17
		}

		template <typename... Args>
		void printTupleApplyFn(const std::tuple<Args...>& tp)
		{
			std::cout << "(";
			std::apply(printImpl<Args...>, tp);	// specify template arguments explicitly
			std::cout << ")";
		}

		void run()
		{
			std::tuple tp{ 10, 20, 3.14 };
			printTupleApplyFn(tp); 
			std::cout << "\n";
		}
	}

	namespace helper_callable
	{
		struct HelperCallable
		{
			template <typename... Args>
			void operator()(const Args&... tupleArgs) {
				std::size_t index = 0;
				auto printElem = [&index](const auto& x) {
					if (index++ > 0)
						std::cout << ", ";
					std::cout << x;
				};

				(printElem(tupleArgs), ...); // fold expression, c++17
			}
		};

		template <typename... Args>
		void printImpl(const Args&... tupleArgs)
		{
			std::size_t index = 0;
		}

		template <typename... Args>
		void printTupleApplyFn(const std::tuple<Args...>& tp)
		{
			std::cout << "(";
			// no need to specify template arguments explicitly because,
			// the template argument is only required by the operator()
			// of the object instansiatied by the object HelperCallable()
			std::apply(HelperCallable(), tp);
			std::cout << ")";
		}

		void run()
		{
			std::tuple tp{ 10, 20, 3.14 };
			printTupleApplyFn(tp);
			std::cout << "\n";
		}
	}

	namespace lambda
	{
		template <typename... Args>
		void printImpl(const Args&... tupleArgs)
		{
			std::size_t index = 0;
			auto printElem = [&index](const auto& x) {
				if (index++ > 0)
					std::cout << ", ";
				std::cout << x;
			};

			(printElem(tupleArgs), ...); // fold expression, c++17
		}

		template <typename TupleT>
		void printTupleApply(const TupleT& tp)
		{
			std::cout << "(";
			std::apply([](const auto&... tupleArgs) {
				std::size_t index = 0;
				auto printElem = [&index](const auto& x) {
					if (index++ > 0)
						std::cout << ", ";
					std::cout << x;
				};

				(printElem(tupleArgs), ...); // fold expression, c++17
			}, tp);
			std::cout << ")";
		}

		void run()
		{
			std::tuple tp{ 10, 20, 3.14, 42, "hello" };
			printTupleApply(tp);
			std::cout << "\n";
		}
	}

	namespace printing_simplification
	{
		template <typename TupleT>
		void printTupleApply(const TupleT& tp)
		{
			std::apply([](const auto& first, const auto&... restArgs)
				{
					auto printElem = [](const auto& x) {
						std::cout << ", " << x;
					};

					std::cout << "(" << first;
					(printElem(restArgs), ...);
				}, tp);

			std::cout << ")";
		}

		void run()
		{
			std::tuple tp{ 10, 20, 3.14, 42, "hello" };
			printTupleApply(tp);
			std::cout << "\n";
		}
	}

	namespace make_it_more_generic
	{
		// renamed from printTupleApply
		template <typename TupleT>
		void printTuple(const TupleT& tp) {
			std::cout << "(";
			std::apply([](const auto&... tupleArgs) {
				size_t index = 0;
				auto printElem = [&index](const auto& x) {
					if (index++ > 0)
						std::cout << ", ";
					std::cout << x;
					};

				(printElem(tupleArgs), ...);
				}, tp
			);
			std::cout << ")\n";
		}

		template <typename TupleT, typename Fn, std::size_t... Is>
		void for_each_tuple_impl(TupleT&& tp, Fn&& fn, std::index_sequence<Is...>)
		{
			(fn(std::get<Is>(std::forward<TupleT>(tp))), ...);
		}

		template <typename TupleT, typename Fn,
			std::size_t TupSize = std::tuple_size_v<std::remove_cvref_t<TupleT>>>
		void for_each_tuple(TupleT&& tp, Fn&& fn)
		{
			for_each_tuple_impl(std::forward<TupleT>(tp), std::forward<Fn>(fn),
				std::make_index_sequence<TupSize>{});
		}

		void run()
		{
			std::tuple tp{ 10, 20, 30.0 };
			printTuple(tp);
			for_each_tuple(tp, [](auto&& x) { x *= 2; });
			printTuple(tp);
		}
	}

	namespace generic_std_apply_version
	{
	}
}