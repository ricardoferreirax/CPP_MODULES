/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/02 05:58:15 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <iomanip>
#include <iostream>

#include "../includes/PmergeMe.hpp"
#include <ctime>

int main(int ac, char **av)
{
    std::clock_t    start;
    std::clock_t    end;
    double          vec_time;
    double          deq_time;

    if (ac < 2)
    {
        std::cerr << "Error: No numbers provided." << std::endl;
        return (1);
    }
    try
    {
        PmergeMe pmerge;

        start = std::clock();
        for (int i = 1; i < ac; i++)
            pmerge.addNumber(av[i], VECTOR);
		// pmerge.printNbrs(0, VECTOR);
        pmerge.fordJohnsonSortVector(1);
		// std::cout << "\nFinal vector:" << std::endl;
		// pmerge.printNbrs(0, VECTOR);
        end = std::clock();
        vec_time = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000000.0;
        start = std::clock();
        for (int i = 1; i < ac; i++)
            pmerge.addNumber(av[i], DEQUE);
		// pmerge.printNbrs(0, DEQUE);
        pmerge.fordJohnsonSortDeque(1);
		// std::cout << "Final deque:" << std::endl;
		// pmerge.printNbrs(0, DEQUE);
        end = std::clock();
        deq_time = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000000.0;
        pmerge.printNbrs(0, VECTOR);
        pmerge.printNbrs(0, DEQUE);
        std::cout << "vector comparisons: " << pmerge.getComparisons(VECTOR) << std::endl;
        std::cout << "deque comparisons : " << pmerge.getComparisons(DEQUE) << std::endl;
        std::cout << "max comparisons   : " << pmerge.getMaxComparisons() << std::endl;
        std::cout << std::fixed << std::setprecision(5);
        std::cout << "\nTime to process a range of " << ac - 1 << " elements with std::vector: " << vec_time << " us" << std::endl;
        std::cout << "Time to process a range of " << ac - 1 << " elements with std::deque: " << deq_time << " us" << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return (1);
    }
    return (0);
}

void PmergeMe::printNbrs(size_t group_len, ContainerType type) const
{
	size_t size;
	int nbr;

	if (type == VECTOR)
	{
		size = this->_vecnbrs.size();
		std::cout << "Vector:";
	}
	else
	{
		size = this->_deqnbrs.size();
		std::cout << "Deque: ";
	}
	for (size_t i = 0; i < size; i++)
	{
		if (type == VECTOR)
			nbr = this->_vecnbrs[i];
		else
			nbr = this->_deqnbrs[i];
		if (group_len > 0 && i % group_len == 0)
			std::cout << " [";
		else
			std::cout << " ";
		std::cout << std::setw(2) << nbr;
		if (group_len > 0 && ((i + 1) % group_len == 0 || i == size - 1))
			std::cout << "]";
	}
	std::cout << std::endl;
	std::cout << "Index: ";
	for (size_t i = 0; i < size; i++)
	{
		if (group_len > 0 && i % group_len == 0)
			std::cout << " [";
		else
			std::cout << " ";
		std::cout << std::setw(2) << i;
		if (group_len > 0 && ((i + 1) % group_len == 0 || i == size - 1))
			std::cout << "]";
	}
	std::cout << std::endl << std::endl;
}

// void PmergeMe::printGroup(const t_vec_group &group) const
// {
// 	std::cout << "(" << group.id << ")[";
// 	for (size_t i = 0; i < group.nbrs.size(); i++)
// 	{
// 		if (i > 0)
// 			std::cout << " ";
// 		std::cout << group.nbrs[i];
// 	}
// 	std::cout << "]";
// }

// void PmergeMe::printGroup(const t_deq_group &group) const
// {
// 	std::cout << "(" << group.id << ")[";
// 	for (size_t i = 0; i < group.nbrs.size(); i++)
// 	{
// 		if (i > 0)
// 			std::cout << " ";
// 		std::cout << group.nbrs[i];
// 	}
// 	std::cout << "]";
// }

// void PmergeMe::printChains(bool show_pairs, ContainerType type) const
// {
// 	size_t pairs_size;
// 	size_t losers_size;
// 	size_t main_size;
// 	size_t pair_id;

// 	if (type == VECTOR)
// 	{
// 		pairs_size = this->_vec_pairs.size();
// 		losers_size = this->_vec_losers.size();
// 		main_size = this->_vec_main_chain.size();
// 	}
// 	else
// 	{
// 		pairs_size = this->_deq_pairs.size();
// 		losers_size = this->_deq_losers.size();
// 		main_size = this->_deq_main_chain.size();
// 	}
// 	if (show_pairs)
// 	{
// 		for (size_t i = 0; i < pairs_size; i++)
// 		{
// 			if (type == VECTOR)
// 				pair_id = this->_vec_pairs[i].pair_id;
// 			else
// 				pair_id = this->_deq_pairs[i].pair_id;
// 			std::cout << "Pair " << pair_id << ": ";
// 			std::cout << "Loser ";
// 			if (type == VECTOR)
// 				this->printGroup(this->_vec_pairs[i].loser);
// 			else
// 				this->printGroup(this->_deq_pairs[i].loser);
// 			std::cout << " | Winner ";
// 			if (type == VECTOR)
// 				this->printGroup(this->_vec_pairs[i].winner);
// 			else
// 				this->printGroup(this->_deq_pairs[i].winner);
// 			std::cout << std::endl;
// 		}
// 		std::cout << "\nPend groups: ";
// 		for (size_t i = 0; i < losers_size; i++)
// 		{
// 			if (type == VECTOR)
// 				this->printGroup(this->_vec_losers[i]);
// 			else
// 				this->printGroup(this->_deq_losers[i]);
// 			std::cout << " ";
// 		}
// 		std::cout << std::endl;
// 	}
// 	if (show_pairs)
// 		std::cout << "Main chain before: ";
// 	else
// 		std::cout << "Main chain after: ";
// 	for (size_t i = 0; i < main_size; i++)
// 	{
// 		if (type == VECTOR)
// 			this->printGroup(this->_vec_main_chain[i]);
// 		else
// 			this->printGroup(this->_deq_main_chain[i]);
// 		std::cout << " ";
// 	}
// 	std::cout << std::endl;
// }
