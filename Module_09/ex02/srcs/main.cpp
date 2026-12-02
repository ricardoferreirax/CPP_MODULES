/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/02 03:31:10 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <iostream>
#include <iomanip>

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
		pmerge.printNbrs(0);
		pmerge.fordJohnsonSort(1);
		std::cout << "\nfinal result:" << std::endl;
		pmerge.printNbrs(0);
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

void PmergeMe::printNbrs(size_t group_len) const
{
	std::cout << "Vector:";
	for (size_t i = 0; i < this->_nbrs.size(); i++)
	{
		if (group_len > 0 && i % group_len == 0)
			std::cout << " [";
		else
			std::cout << " ";
		std::cout << std::setw(2) << this->_nbrs[i];
		if (group_len > 0 && ((i + 1) % group_len == 0 || i == this->_nbrs.size() - 1))
			std::cout << "]";
	}
	std::cout << std::endl;
	std::cout << "Index: ";
	for (size_t i = 0; i < this->_nbrs.size(); i++)
	{
		if (group_len > 0 && i % group_len == 0)
			std::cout << " [";
		else
			std::cout << " ";
		std::cout << std::setw(2) << i;
		if (group_len > 0 && ((i + 1) % group_len == 0 || i == this->_nbrs.size() - 1))
			std::cout << "]";
	}
	std::cout << std::endl << std::endl;
}

void PmergeMe::printGroup(const t_group &group) const
{
	std::cout << "(" << group.id << ")[";
	for (size_t i = 0; i < group.nbrs.size(); i++)
	{
		if (i > 0)
			std::cout << " ";
		std::cout << group.nbrs[i];
	}
	std::cout << "]";
}

void PmergeMe::printChains(bool show_pairs) const
{
	if (show_pairs)
	{
		for (size_t i = 0; i < this->_pairs.size(); i++)
		{
			std::cout << "Pair " << this->_pairs[i].pair_id << ": ";
			std::cout << "Loser ";
			printGroup(this->_pairs[i].loser);
			std::cout << " | Winner ";
			printGroup(this->_pairs[i].winner);
			std::cout << std::endl;
		}
		std::cout << "\nPend groups: ";
		for (size_t i = 0; i < this->_losers.size(); i++)
		{
			printGroup(this->_losers[i]);
			std::cout << " ";
		}
		std::cout << std::endl;
	}
	if (show_pairs)
		std::cout << "Main chain before: ";
	else
		std::cout << "Main chain after: ";
	for (size_t i = 0; i < this->_main_chain.size(); i++)
	{
		printGroup(this->_main_chain[i]);
		std::cout << " ";
	}
	std::cout << std::endl;
}
