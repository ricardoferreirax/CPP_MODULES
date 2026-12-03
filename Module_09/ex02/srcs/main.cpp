/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 11:25:00 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <ctime>

// goal is to implement Ford-Johnson algorithm (Merge-Insertion Sort), using two containers: std::vector 
// and std::deque ->program validates and sorts a sequence of ints in ascending order and measures 
// execution time of each container.
// Ford-Johnson aims to minimize element comparisons by combining pair comparisons, recursive sorting 
// of winners and binary insertion of losers.
// jacobsthal determines efficient insertion order, keeping binary search ranges within 
// limits of form 2^k - 1. each paired loser is searched only before its associated winner, 
// avoiding unnecessary comparisons.
// vector is faster cause it stores all its elements in a single contiguous block of memory. 
// deque stores its elements in multiple separate memory blocks. accessing an element requires 
// determining which block contains the element and its position within that block, introducing additional access.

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
		for (int i = 1; i < ac; i++)
			pmerge.addNumber(av[i], VECTOR);
		end = std::clock();
		vec_time = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000000.0;
		std::cout << "Before:";
		pmerge.printNbrs(VECTOR);
		start = std::clock();
		pmerge.fordJohnsonSortVector(1);
		end = std::clock();
		vec_time += static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000000.0;
		start = std::clock();
		for (int i = 1; i < ac; i++)
			pmerge.addNumber(av[i], DEQUE);
		pmerge.fordJohnsonSortDeque(1);
		end = std::clock();
		deq_time = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000000.0;
		std::cout << "After:";
		pmerge.printNbrs(VECTOR);
		std::cout << std::fixed << std::setprecision(5);
		std::cout << "Time to process a range of " << ac - 1 << " elements with std::vector : " << vec_time << " us" << std::endl;
		std::cout << "Time to process a range of " << ac - 1 << " elements with std::deque : " << deq_time << " us" << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	return (0);
}

// void PmergeMe::printGroup(size_t pos, bool is_pending, ContainerType type) const
// {
// 	if (type == VECTOR)
// 	{
// 		const t_vec_group &group = is_pending ? this->_vec_losers[pos] : this->_vec_main_chain[pos];
// 		std::cout << "(" << group.id << ")[";
// 		for (size_t i = 0; i < group.nbrs.size(); i++)
// 			std::cout << (i > 0 ? " " : "") << group.nbrs[i];
// 	}
// 	else
// 	{
// 		const t_deq_group &group = is_pending ? this->_deq_losers[pos] : this->_deq_main_chain[pos];
// 		std::cout << "(" << group.id << ")[";
// 		for (size_t i = 0; i < group.nbrs.size(); i++)
// 			std::cout << (i > 0 ? " " : "") << group.nbrs[i];
// 	}
// 	std::cout << "]";
// }

// void PmergeMe::printChains(ContainerType type, bool after_insertion) const
// {
// 	size_t losers_size;
// 	size_t main_size;

// 	losers_size = (type == VECTOR) ? this->_vec_losers.size() : this->_deq_losers.size();
// 	main_size = (type == VECTOR) ? this->_vec_main_chain.size() : this->_deq_main_chain.size();
// 	std::cout << "Pend chain: ";
// 	if (after_insertion || losers_size == 0)
// 		std::cout << "Empty";
// 	else
// 	{
// 		for (size_t i = 0; i < losers_size; i++)
// 		{
// 			this->printGroup(i, true, type);
// 			std::cout << " ";
// 		}
// 	}
// 	std::cout << "\nMain chain: ";
// 	for (size_t i = 0; i < main_size; i++)
// 	{
// 		this->printGroup(i, false, type);
// 		std::cout << " ";
// 	}
// 	std::cout << std::endl;
// }

// void PmergeMe::printGroups(size_t group_len, ContainerType type, bool show_pairs, bool show_vector) const
// {
// 	size_t size;
// 	size_t half;

// 	if (group_len == 0)
// 		return ;
// 	size = (type == VECTOR) ? this->_vecnbrs.size() : this->_deqnbrs.size();
// 	half = group_len / 2;
// 	if (show_pairs && half > 0)
// 	{
// 		for (size_t side = 0; side < 2; side++)
// 		{
// 			std::cout << (side == 0 ? "Losers : " : "Winners: ");
// 			for (size_t i = side * half; i < (size / group_len) * group_len; 
// 				i += group_len)
// 			{
// 				std::cout << "[";
// 				for (size_t j = i; j < i + half; j++)
// 					std::cout << (j > i ? " " : "") << (type == VECTOR ? this->_vecnbrs[j] : this->_deqnbrs[j]);
// 				std::cout << "] ";
// 			}
// 			std::cout << std::endl;
// 		}
// 	}
// 	if (!show_vector)
// 		return ;
// 	std::cout << (type == VECTOR ? "Vector : " : "Deque  : ");
// 	for (size_t i = 0; i < size; i++)
// 	{
// 		std::cout << (i % group_len == 0 ? "[" : " ") << (type == VECTOR ? this->_vecnbrs[i] : this->_deqnbrs[i]);
// 		if ((i + 1) % group_len == 0 || i == size - 1)
// 			std::cout << "] ";
// 	}
// 	std::cout << std::endl;
// }
