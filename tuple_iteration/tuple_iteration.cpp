// tuple_iteration.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "the_basics.h"
#include "how_to_iterate.h"
#include "generic_iterator.h"
#include "printing_std_tuple.h"
#include "std_apply_approach.h"

// https://www.cppstories.com/2022/tuple-iteration-basics/
// https://www.cppstories.com/2022/tuple-iteration-apply/

int main()
{

	the_basics_h::run_1();
	the_basics_h::run_2();

	how_to_iterate_h::run_1();
	how_to_iterate_h::run_2();

	generic_iterator_h::run_1();
	generic_iterator_h::run_2();

	printing_std_tuple_h::run_1();
	printing_std_tuple_h::run_2();

	printing_std_tuple_index_h::run();

	std_apply_approach_h::run_1();
	// //std_apply_approach_h::wrong::run();
	std_apply_approach_h::correct::run();
	std_apply_approach_h::helper_callable::run();
	std_apply_approach_h::lambda::run();

	std_apply_approach_h::printing_simplification::run();
	
	std_apply_approach_h::make_it_more_generic::run();

	/************** CONTINUE FROM HERE *********************/
	// https://www.cppstories.com/2022/tuple-iteration-apply/
	std_apply_approach_h::generic_std_apply_version::run();
	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
