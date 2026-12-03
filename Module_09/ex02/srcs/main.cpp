/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 15:41:03 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <ctime>

/* goal is to implement Ford-Johnson algorithm (Merge-Insertion Sort),
	using two containers: std::vector
and std::deque
	->program validates and sorts a sequence of ints in ascending order and measures
execution time of each container.
Ford-Johnson aims to minimize element comparisons by combining pair comparisons,
	recursive sorting
of winners and binary insertion of losers.
jacobsthal determines efficient insertion order,
	keeping binary search ranges within
limits of form 2^k
	- 1. each paired loser is searched only before its associated winner,
avoiding unnecessary comparisons.
vector is faster cause it stores all its elements in a single contiguous block of memory.
deque stores its elements in multiple separate memory blocks. accessing an element requires
determining which block contains the element and its position within that block,
	introducing additional access. */

#include "../includes/PmergeMe.hpp"

int	main(int ac, char **av)
{
	if (ac < 2)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	try
	{
		PmergeMe pmerge(ac, av);

		std::cout << "Before:";
		pmerge.printNbrs();
		pmerge.fordJohnsonSortVector(1);
		pmerge.fordJohnsonSortDeque(1);
		std::cout << "After:";
		pmerge.printNbrs();
		std::cout << "\nVector comparisons: " << pmerge.getVectorCmp() << std::endl;
		std::cout << "Deque comparisons: " << pmerge.getDequeCmp() << std::endl;
		std::cout << "Max comparisons: " << pmerge.getMaxComparisons() << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return (1);
	}
	return (0);
}
