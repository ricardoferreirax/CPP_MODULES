/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 17:54:41 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <ctime>

/* goal is implement ford johnson (Merge-Insertion Sort) using two containers
program validates a ints sequence, sorts them in ascending order and measures 
execution time of each container.
ford johnson minimize comparisons nbrs by compare elements in pairs, identify
winners/losers, recursively sorting winners while preserving losers, build a
chain with first loser and all sorted winners and a pending chain with remaining 
losers and straggler to finally insert into chain using binary search and an 
insertion order based jacobsthal.
jacobsthal helps keep binary search ranges within worst-case limits of 2^k - 1, 
minimizing max cmp required for insertion. */

int	main(int ac, char **av)
{
	std::clock_t start;
	std::clock_t end;
	double 		 vec_time;
	double 		 deq_time;

	if (ac < 2)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	try
	{
		PmergeMe pmerge;

		start = std::clock();
		pmerge.fillVector(ac, av);
		end = std::clock();
		vec_time = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000000;
		std::cout << "Before:";
		pmerge.printNbrs();
		start = std::clock();
		pmerge.fordJohnsonSortVector(1);
		end = std::clock();
		vec_time += static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000000;
		start = std::clock();
		pmerge.fillDeque(ac, av);
		pmerge.fordJohnsonSortDeque(1);
		end = std::clock();
		deq_time = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000000;
		std::cout << "After:";
		pmerge.printNbrs();
		std::cout << std::fixed << std::setprecision(5);
		std::cout << "Time to process a range of " << ac - 1 << " elements with std::vector : " << vec_time << " us" << std::endl;
		std::cout << "Time to process a range of " << ac - 1 << " elements with std::deque : " << deq_time << " us" << std::endl;
		// std::cout << "\nVector comparisons: "  << pmerge.getVectorCmp() << std::endl;
		// std::cout << "deque comparisons:  "  << pmerge.getDequeCmp() << std::endl;
		// std::cout << "maximum comparisons: " << pmerge.getMaxComparisons() << std::endl;
		// if (pmerge.isSorted())
		//     std::cout << "Sorted: YES" << std::endl;
		// else
		//     std::cout << "Sorted: NO" << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return (1);
	}
	return (0);
}
