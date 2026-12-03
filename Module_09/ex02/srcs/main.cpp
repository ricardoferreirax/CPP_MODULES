/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 10:25:12 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <ctime>

// goal is to implement Ford-Johnson sorting algorithm, also known as Merge-Insertion Sort, 
// using two different containers: `std::vector` and `std::deque`.
// program receives a sequence of ints, validates and sorts them in ascending order, and 
// measures the execution time of each container.
// Ford-Johnson aims to minimize the number of element comparisons. It combines pairwise 
// comparisons, recursive sorting of winners and binary insertion of losers.
// Jacobsthal sequence determines an efficient insertion order, keeping binary search ranges within 
// optimal limits of the form 2^k − 1. Additionally, each loser is searched only before its associated 
// winner, taking advantage of information obtained from previous comparisons.
// main objective is to understand how to reduce unnecessary comparisons and how different container 
// structures affect the performance of the same sorting algorithm.

void	compareJacobsthal(const PmergeMe &pmerge, int ac, char **av)
{
	PmergeMe sequential;

	sequential.setDebug(true);
	sequential.setJacobsthal(false);
	for (int i = 1; i < ac; i++)
		sequential.addNumber(av[i], VECTOR);
	sequential.fordJohnsonSortVector(1);
	std::cout << "\nWith Jacobsthal   :";
	pmerge.printNbrs(VECTOR);
	std::cout << "Without Jacobsthal:";
	sequential.printNbrs(VECTOR);
	std::cout << "\nWith Jacobsthal comparisons   : " << pmerge.getComparisons(VECTOR) << std::endl;
	std::cout << "Without Jacobsthal comparisons: " << sequential.getComparisons(VECTOR) << std::endl;
	std::cout << "Ford-Johnson max comparisons  : " << pmerge.getMaxComparisons() << std::endl;
	std::cout << "Comparisons saved             : " << static_cast<long>(sequential.getComparisons(VECTOR)) - static_cast<long>(pmerge.getComparisons(VECTOR)) << std::endl;
}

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
		std::cout << "\nBefore:";
		pmerge.printNbrs(VECTOR);
		std::cout << std::endl;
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
		std::cout << "After :";
		pmerge.printNbrs(VECTOR);
		std::cout << std::fixed << std::setprecision(5);
		std::cout << "Time to process a range of " << ac - 1 << " elements with std::vector : " << vec_time << " us" << std::endl;
		std::cout << "Time to process a range of " << ac - 1 << " elements with std::deque  : " << deq_time << " us" << std::endl;
		compareJacobsthal(pmerge, ac, av);
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	return (0);
}

void PmergeMe::printGroup(size_t pos, bool is_pending, ContainerType type) const
{
	if (type == VECTOR)
	{
		const t_vec_group &group = is_pending ? this->_vec_losers[pos] : this->_vec_main_chain[pos];
		std::cout << "(" << group.id << ")[";
		for (size_t i = 0; i < group.nbrs.size(); i++)
			std::cout << (i > 0 ? " " : "") << group.nbrs[i];
	}
	else
	{
		const t_deq_group &group = is_pending ? this->_deq_losers[pos] : this->_deq_main_chain[pos];
		std::cout << "(" << group.id << ")[";
		for (size_t i = 0; i < group.nbrs.size(); i++)
			std::cout << (i > 0 ? " " : "") << group.nbrs[i];
	}
	std::cout << "]";
}

void PmergeMe::printChains(ContainerType type, bool after_insertion) const
{
	size_t losers_size;
	size_t main_size;

	losers_size = (type == VECTOR) ? this->_vec_losers.size() : this->_deq_losers.size();
	main_size = (type == VECTOR) ? this->_vec_main_chain.size() : this->_deq_main_chain.size();
	std::cout << "Pend chain: ";
	if (after_insertion || losers_size == 0)
		std::cout << "Empty";
	else
	{
		for (size_t i = 0; i < losers_size; i++)
		{
			this->printGroup(i, true, type);
			std::cout << " ";
		}
	}
	std::cout << "\nMain chain: ";
	for (size_t i = 0; i < main_size; i++)
	{
		this->printGroup(i, false, type);
		std::cout << " ";
	}
	std::cout << std::endl;
}

void PmergeMe::printGroups(size_t group_len, ContainerType type, bool show_pairs, bool show_vector) const
{
	size_t size;
	size_t half;

	if (group_len == 0)
		return ;
	size = (type == VECTOR) ? this->_vecnbrs.size() : this->_deqnbrs.size();
	half = group_len / 2;
	if (show_pairs && half > 0)
	{
		for (size_t side = 0; side < 2; side++)
		{
			std::cout << (side == 0 ? "Losers : " : "Winners: ");
			for (size_t i = side * half; i < (size / group_len) * group_len; 
				i += group_len)
			{
				std::cout << "[";
				for (size_t j = i; j < i + half; j++)
					std::cout << (j > i ? " " : "") << (type == VECTOR ? this->_vecnbrs[j] : this->_deqnbrs[j]);
				std::cout << "] ";
			}
			std::cout << std::endl;
		}
	}
	if (!show_vector)
		return ;
	std::cout << (type == VECTOR ? "Vector : " : "Deque  : ");
	for (size_t i = 0; i < size; i++)
	{
		std::cout << (i % group_len == 0 ? "[" : " ") << (type == VECTOR ? this->_vecnbrs[i] : this->_deqnbrs[i]);
		if ((i + 1) % group_len == 0 || i == size - 1)
			std::cout << "] ";
	}
	std::cout << std::endl;
}

// implementing same algorithm with two different containers allows us to understand how memory 
// organization and operations affect the overall performance, even when using same sorting strategy.

// FORD-JOHNSON ALGORITHM:
//
// - CREATE AND SORT PAIRS: divide input sequence into pairs of elements and perform one comparison
//   between two elements of each pair. if first element is greater than second, swap their positions so
//   that smaller element is always on left and larger on right. smaller element is called loser (b), 
//   while larger element is called winner (a) -> b <= a.
//   if there is an odd nbr of elements ->last element remains unpaired and will be processed later as a straggler.
//
// - RECURSIVELY SORT WINNERS: once each pair is ordered, next objective is to sort all winners in ascending 
//   order while preserving their associated losers ->to achieve this, we recursively apply same pairing process, 
//   but instead of comparing individual elements, we compare entire groups according to their largest elements.
//   if maximum element of left group is greater than maximum element of right group, swap entire groups instead 
//   of swapping only their maximum elements. recursion stops and starts returning to previous levels.
//   while returning from recursion, pending groups are inserted into their correct positions using Jacobsthal insertion 
//   order and binary search. this sorts winners while keeping each loser attached to its associated winner.
//
// - BUILD MAIN CHAIN AND PENDING CHAIN: when returning from recursion, all winners are already sorted in ascending
//   order according to their maximum values -> main chain is built by inserting first loser (b1), followed by all sorted
//   winners (a1, a2, a3, ...). since b1 <= a1 and a1 is smallest winner, b1 can be placed at beginning of main chain 
//   without additional comparisons. remaining losers (b2, b3, b4, ...) are stored in pending chain, waiting
//   to be inserted into their correct positions.
//
//       Main chain: [3 4 6 8 9]  -> [b1 a1 a2 a3 a4]
//       Pend chain: [1 2 5]      -> [b2 b3 b4]
//
// - HANDLE THE STRAGGLER: if nbr of complete groups is odd ->last complete group cannot form a pair. this unpaired 
//   group is called straggler and is added at end of pending chain. unlike other pending groups, straggler has no associated winner.
//   remaining elements that cannot form a complete group at current recursive level are preserved at end of sequence and processed
//   later, when returning to smaller group sizes.
//
// - DETERMINE INSERTION ORDER USING JACOBSTHAL: instead of inserting pending groups sequentially, Ford-Johnson uses
//   Jacobsthal sequence to determine an insertion order that reduces maximum number of comparisons required by binary search.
//   Jacobsthal numbers define boundaries of insertion blocks. within each block, pending groups are inserted in reverse order.
//   Complete insertion order: b1 -> b3 -> b2 -> b5 -> b4 -> b11 -> b10 -> b9 ...
//   since b1 is already in main chain, actual binary insertion starts at b3, or at last available loser if there are not enough pending groups.
//   this insertion strategy takes advantage of optimal binary search range sizes. Jacobsthal insertion order helps keep bounded search ranges 
//   within these limits, allowing more groups to be considered without increasing maximum number of comparisons.
//   remaining losers are inserted in reverse order within each Jacobsthal block. this strategy helps keep binary search ranges close to sizes of form 2^k - 1, 
//   reducing maximum number of comparisons required during insertion.
//
// - INSERT PENDING GROUPS USING BINARY SEARCH: once main chain is built, remaining losers must be inserted into their correct positions, following 
//   Jacobsthal insertion order. since each loser is smaller than or equal to its associated winner, there is no need to search beyond that winner.
//   instead of performing binary search across entire main chain, we use current position of associated winner as upper search limit.
//
//   Main chain: [1 6 7 8] | Pend chain: [2 3] -> Loser:  b3 = 3 and Winner: a3 = 8 -> Main chain:   [1 6 7 | 8] -> search range: [0, 3[
//
//   winner itself does not need to be compared again, since we already know that b3 <= a3. binary search compares loser with middle element of search range:
//
//   left = 0, right = 3 -> mid = 1 (idx) -> compare 3 with 6 -> 3 < 6  -> search left half (right = mid)
//   left = 0, right = 1 -> mid = 0 (idx) -> compare 3 with 1 -> 3 >= 1 -> search right half (left = mid + 1)
//   left = 1, right = 1 -> left = 1 -> insertion position found (idx = 1)
//	 Before insertion: [1 6 7 8] -> After insertion:  [1 3 6 7 8]
//
//   when working with groups of multiple elements, binary search compares only their maximum values, but inserts entire group to preserve
//   relationships established at previous recursive levels. associated winner is identified through its unique group ID rather
//   than its value, allowing correct identification even with duplicates. winner's position must be found again before each insertion, since
//   previous insertions may have shifted its position inside main chain. if pending group is a straggler, there is no associated winner.
//   therefore, binary search considers entire main chain.
// 	  
//  - REBUILD THE SEQUENCE: after inserting all pending groups, rebuild sequence by copying every element from main chain into a
//    temporary container. any remaining elements that could not form a complete group at current recursive level are preserved at the end.
//    the reconstructed sequence replaces original sequence. this process is repeated while returning from recursion, reducing group size till 
//    individual elements are sorted. ->group_len = ... 8 -> 4 -> 2 -> 1
// 
//  - COMPARISON COUNTING: number of element comparisons is counted independently for each container.
//    the theoretical worst-case number of comparisons required by Ford-Johnson:
// 
// 		   5 elements ->     7 comparisons
// 		  10 elements ->    22 comparisons
// 		 100 elements ->   534 comparisons
// 		1000 elements ->  8641 comparisons
// 		3000 elements -> 30546 comparisons
// 
//    this theoretical limit allows us to evaluate if implementation respects expected comparison bound.
// 
//  std::vector: - Stores elements in contiguous memory.
//  			 - Supports efficient insertion at the end.
//  			 - Inserting elements in middle may require shifting subsequent elements.
// 
//  std::deque: - Typically stores elements in multiple memory blocks.
//  			- Supports efficient insertion at both ends.
//  			- Inserting elements in the middle may also require moving existing elements.
// 
//  both containers implement same sorting strategy independently, allowing us to compare their execution 
//  times and understand how different memory organizations and container operations affect algorithm performance.