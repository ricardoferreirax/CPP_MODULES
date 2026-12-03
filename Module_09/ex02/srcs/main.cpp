/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 16:08:54 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <ctime>

/* goal is to implement Ford-Johnson algorithm (Merge-Insertion Sort), using two containers: std::vector
and std::deque->program validates and sorts a sequence of ints in ascending order and measures
execution time of each container.
Ford-Johnson aims to minimize element comparisons by combining pair comparisons,recursive sorting
of winners and binary insertion of losers.
jacobsthal determines efficient insertion order, keeping binary search ranges within
limits of form 2^k - 1. each paired loser is searched only before its associated winner,
avoiding unnecessary comparisons.
vector is faster cause it stores all its elements in a single contiguous block of memory.
deque stores its elements in multiple separate memory blocks. accessing an element requires
determining which block contains the element and its position within that block, introducing additional access. */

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
		if (pmerge.isSorted())
    		std::cout << "Sorted: YES" << std::endl;
		else
    		std::cout << "Sorted: NO" << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return (1);
	}
	return (0);
}
