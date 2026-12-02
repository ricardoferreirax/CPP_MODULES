/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/02 03:22:23 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <iostream>

int	main(int ac, char **av)
{
	if (ac < 2)
	{
		std::cerr << "Error: No numbers provided." << std::endl;
		return (1);
	}
	try
	{
		PmergeMe pmerge;

		for (int i = 1; i < ac; i++)
			pmerge.addNumber(av[i]);
		pmerge.print_nbrs(0);
		pmerge.ford_johnson_sort(1);
		std::cout << "\nfinal result:" << std::endl;
		pmerge.print_nbrs(0);
		if (pmerge.isSorted())
			std::cout << "vector is sorted." << std::endl;
		else
			std::cout << "vector is not sorted." << std::endl;
		std::cout << "comparisons: " << pmerge.getComparisons() << std::endl;
		std::cout << "max comparisons: " << pmerge.getMaxComparisons() << std::endl;
		if (pmerge.getComparisons() <= pmerge.getMaxComparisons())
			std::cout << "comparison limit respected." << std::endl;
		else
			std::cout << "comparison limit exceeded." << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return (1);
	}
	return (0);
}
