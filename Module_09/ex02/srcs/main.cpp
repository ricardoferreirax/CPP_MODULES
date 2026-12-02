/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/02 06:20:23 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <ctime>

int	main(int ac, char **av)
{
	std::clock_t start;
	std::clock_t end;
	double vec_time;
	double deq_time;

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
		// std::cout << "\nFinal vector:" << std::endl;
		// pmerge.printNbrs(VECTOR);
		end = std::clock();
		vec_time += static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000000.0;
		start = std::clock();
		for (int i = 1; i < ac; i++)
			pmerge.addNumber(av[i], DEQUE);
		pmerge.fordJohnsonSortDeque(1);
		// std::cout << "Final deque:" << std::endl;
		// pmerge.printNbrs(DEQUE);
		end = std::clock();
		deq_time = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000000.0;
		std::cout << "After :";
		pmerge.printNbrs(VECTOR);
		std::cout << std::fixed << std::setprecision(5);
		std::cout << "Time to process a range of " << ac - 1 << " elements with std::vector : " << vec_time << " us" << std::endl;
		std::cout << "Time to process a range of " << ac - 1 << " elements with std::deque  : " << deq_time << " us" << std::endl;
		std::cout << "\nvector comparisons: " << pmerge.getComparisons(VECTOR) << std::endl;
        std::cout << "deque  comparisons: " << pmerge.getComparisons(DEQUE) << std::endl;
        std::cout << "max comparisons   : " << pmerge.getMaxComparisons() << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	return (0);
}

void PmergeMe::printNbrs(ContainerType type) const
{
	size_t size;
	size_t limit;
	int nbr;

	if (type == VECTOR)
		size = this->_vecnbrs.size();
	else
		size = this->_deqnbrs.size();
	limit = size;
	if (limit > 10)
		limit = 10;
	for (size_t i = 0; i < limit; i++)
	{
		if (type == VECTOR)
			nbr = this->_vecnbrs[i];
		else
			nbr = this->_deqnbrs[i];
		std::cout << " " << nbr;
	}
	if (size > limit)
		std::cout << " [...]";
	std::cout << std::endl;
}


void PmergeMe::printGroup(size_t pos, bool is_pending, ContainerType type) const
{
	size_t size;
	size_t id;
	int nbr;

	if (type == VECTOR)
	{
		const t_vec_group &group = is_pending ? this->_vec_losers[pos] : this->_vec_main_chain[pos];
		size = group.nbrs.size();
		id = group.id;
	}
	else
	{
		const t_deq_group &group = is_pending ? this->_deq_losers[pos] : this->_deq_main_chain[pos];
		size = group.nbrs.size();
		id = group.id;
	}
	std::cout << "(" << id << ")[";
	for (size_t i = 0; i < size; i++)
	{
		if (type == VECTOR)
		{
			if (is_pending)
				nbr = this->_vec_losers[pos].nbrs[i];
			else
				nbr = this->_vec_main_chain[pos].nbrs[i];
		}
		else
		{
			if (is_pending)
				nbr = this->_deq_losers[pos].nbrs[i];
			else
				nbr = this->_deq_main_chain[pos].nbrs[i];
		}
		if (i > 0)
			std::cout << " ";
		std::cout << nbr;
	}
	std::cout << "]";
}

void PmergeMe::printChains(ContainerType type) const
{
	size_t losers_size;
	size_t main_size;

	if (type == VECTOR)
	{
		losers_size = this->_vec_losers.size();
		main_size = this->_vec_main_chain.size();
	}
	else
	{
		losers_size = this->_deq_losers.size();
		main_size = this->_deq_main_chain.size();
	}
	std::cout << "Pend chain: ";
	for (size_t i = 0; i < losers_size; i++)
	{
		this->printGroup(i, true, type);
		std::cout << " ";
	}
	std::cout << "\nMain chain: ";
	for (size_t i = 0; i < main_size; i++)
	{
		this->printGroup(i, false, type);
		std::cout << " ";
	}
	std::cout << std::endl;
}

void PmergeMe::printGroups(size_t group_len, ContainerType type) const
{
	size_t size;
	int nbr;

	if (group_len == 0)
		return ;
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
		if (i % group_len == 0)
			std::cout << " [";
		else
			std::cout << " ";
		std::cout << std::setw(2) << nbr;
		if ((i + 1) % group_len == 0 || i == size - 1)
			std::cout << "]";
	}
	std::cout << std::endl;
	std::cout << "Index: ";
	for (size_t i = 0; i < size; i++)
	{
		if (i % group_len == 0)
			std::cout << " [";
		else
			std::cout << " ";
		std::cout << std::setw(2) << i;
		if ((i + 1) % group_len == 0 || i == size - 1)
			std::cout << "]";
	}
	std::cout << std::endl << std::endl;
}
