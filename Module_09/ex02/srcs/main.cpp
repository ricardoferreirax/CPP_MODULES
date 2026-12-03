/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 11:46:43 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <ctime>

/* goal is to implement Ford-Johnson algorithm (Merge-Insertion Sort), using two containers: std::vector 
and std::deque ->program validates and sorts a sequence of ints in ascending order and measures 
execution time of each container.
Ford-Johnson aims to minimize element comparisons by combining pair comparisons, recursive sorting 
of winners and binary insertion of losers.
jacobsthal determines efficient insertion order, keeping binary search ranges within 
limits of form 2^k - 1. each paired loser is searched only before its associated winner, 
avoiding unnecessary comparisons.
vector is faster cause it stores all its elements in a single contiguous block of memory. 
deque stores its elements in multiple separate memory blocks. accessing an element requires 
determining which block contains the element and its position within that block, introducing additional access. */


// void	compareJacobsthal(const PmergeMe &pmerge, int ac, char **av)
// {
// 	PmergeMe sequential;

// 	sequential.setDebug(true);
// 	sequential.setJacobsthal(false);
// 	for (int i = 1; i < ac; i++)
// 		sequential.addNumber(av[i], VECTOR);
// 	sequential.fordJohnsonSortVector(1);
// 	std::cout << "\nWith Jacobsthal   :";
// 	pmerge.printNbrs(VECTOR);
// 	std::cout << "Without Jacobsthal:";
// 	sequential.printNbrs(VECTOR);
// 	std::cout << "\nWith Jacobsthal comparisons   : " << pmerge.getComparisons(VECTOR) << std::endl;
// 	std::cout << "Without Jacobsthal comparisons: " << sequential.getComparisons(VECTOR) << std::endl;
// 	std::cout << "Ford-Johnson max comparisons  : " << pmerge.getMaxComparisons() << std::endl;
// 	std::cout << "Comparisons saved             : " << static_cast<long>(sequential.getComparisons(VECTOR)) - static_cast<long>(pmerge.getComparisons(VECTOR)) << std::endl;
// }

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
		//compareJacobsthal(pmerge, ac, av);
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
// 		const t_vec_group *group;

// 		if (is_pending)
// 			group = &this->_vec_losers[pos];
// 		else
// 			group = &this->_vec_main_chain[pos];
// 		std::cout << "(" << group->id << ")[";
// 		for (size_t i = 0; i < group->nbrs.size(); i++)
// 		{
// 			if (i > 0)
// 				std::cout << " ";
// 			std::cout << group->nbrs[i];
// 		}
// 	}
// 	else
// 	{
// 		const t_deq_group *group;
// 		if (is_pending)
// 			group = &this->_deq_losers[pos];
// 		else
// 			group = &this->_deq_main_chain[pos];
// 		std::cout << "(" << group->id << ")[";
// 		for (size_t i = 0; i < group->nbrs.size(); i++)
// 		{
// 			if (i > 0)
// 				std::cout << " ";
// 			std::cout << group->nbrs[i];
// 		}
// 	}
// 	std::cout << "]";
// }

// void PmergeMe::printChains(ContainerType type, bool after_insertion) const
// {
// 	size_t losers_size;
// 	size_t main_size;

// 	if (type == VECTOR)
// 	{
// 		losers_size = this->_vec_losers.size();
// 		main_size = this->_vec_main_chain.size();
// 	}
// 	else
// 	{
// 		losers_size = this->_deq_losers.size();
// 		main_size = this->_deq_main_chain.size();
// 	}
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
// 	size_t complete_size;
// 	int nbr;

// 	if (group_len == 0)
// 		return ;
// 	if (type == VECTOR)
// 		size = this->_vecnbrs.size();
// 	else
// 		size = this->_deqnbrs.size();
// 	half = group_len / 2;
// 	complete_size = (size / group_len) * group_len;
// 	if (show_pairs && half > 0)
// 	{
// 		for (size_t side = 0; side < 2; side++)
// 		{
// 			if (side == 0)
// 				std::cout << "Losers : ";
// 			else
// 				std::cout << "Winners: ";
// 			for (size_t i = side * half; i < complete_size; i += group_len)
// 			{
// 				std::cout << "[";
// 				for (size_t j = i; j < i + half; j++)
// 				{
// 					if (type == VECTOR)
// 						nbr = this->_vecnbrs[j];
// 					else
// 						nbr = this->_deqnbrs[j];
// 					if (j > i)
// 						std::cout << " ";
// 					std::cout << nbr;
// 				}
// 				std::cout << "] ";
// 			}
// 			std::cout << std::endl;
// 		}
// 	}
// 	if (!show_vector)
// 		return ;
// 	if (type == VECTOR)
// 		std::cout << "Vector : ";
// 	else
// 		std::cout << "Deque  : ";
// 	for (size_t i = 0; i < size; i++)
// 	{
// 		if (type == VECTOR)
// 			nbr = this->_vecnbrs[i];
// 		else
// 			nbr = this->_deqnbrs[i];
// 		if (i % group_len == 0)
// 			std::cout << "[";
// 		else
// 			std::cout << " ";
// 		std::cout << nbr;
// 		if ((i + 1) % group_len == 0 || i == size - 1)
// 			std::cout << "] ";
// 	}
// 	std::cout << std::endl;
// }