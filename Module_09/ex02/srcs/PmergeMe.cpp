/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:50:12 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/02 03:39:55 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <iomanip>

PmergeMe::PmergeMe()
{
	// std::cout << "PmergeMe constructor called." << std::endl;
	this->_comparisons = 0;
}

PmergeMe::PmergeMe(const PmergeMe &other)
{
	this->_nbrs = other._nbrs;
	this->_pairs = other._pairs;
	this->_main_chain = other._main_chain;
	this->_losers = other._losers;
	this->_comparisons = other._comparisons;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		this->_nbrs = other._nbrs;
		this->_pairs = other._pairs;
		this->_main_chain = other._main_chain;
		this->_losers = other._losers;
		this->_comparisons = other._comparisons;
	}
	return (*this);
}

PmergeMe::~PmergeMe()
{
	// std::cout << "PmergeMe destructor called." << std::endl;
}

size_t PmergeMe::getComparisons() const
{
	return (this->_comparisons);
}

const char *PmergeMe::EmptyArgumentException::what() const throw()
{
	return ("Empty argument.");
}

const char *PmergeMe::InvalidNumberException::what() const throw()
{
	return ("Invalid number.");
}

const char *PmergeMe::NonPositiveNumberException::what() const throw()
{
	return ("Input numbers must be positive.");
}

const char *PmergeMe::OverflowException::what() const throw()
{
	return ("Integer overflow.");
}

int PmergeMe::convertToInt(const std::string &token)
{
	size_t i;
	int    nbr;
	int    digit;

	if (token.empty())
		throw EmptyArgumentException();
	i = 0;
	nbr = 0;
	while (i < token.size())
	{
		if (token[i] < '0' || token[i] > '9')
			throw InvalidNumberException();
		digit = token[i] - '0';
		if (nbr > (INT_MAX - digit) / 10)
			throw OverflowException();
		nbr = nbr * 10 + digit;
		i++;
	}
	if (nbr <= 0)
		throw NonPositiveNumberException();
	return (nbr);
}

void PmergeMe::addNumber(const std::string &token)
{
	int nbr;

	nbr = this->convertToInt(token);
	this->_nbrs.push_back(nbr);
}

bool PmergeMe::isSorted() const
{
	size_t i;

	i = 1;
	while (i < this->_nbrs.size())
	{
		if (this->_nbrs[i - 1] > this->_nbrs[i])
			return (false);
		i++;
	}
	return (true);
}

void PmergeMe::sortPairs(size_t group_len)
{
	size_t pair_len;
	size_t pos;
	int temp;

	pair_len = group_len * 2;
	for (size_t i = 0; i < this->_nbrs.size() / pair_len; i++)
	{
		pos = i * pair_len;
		this->_comparisons++;
		if (this->_nbrs[pos + group_len - 1] > this->_nbrs[pos + pair_len - 1])
		{
			for (size_t j = 0; j < group_len; j++)
			{
				temp = this->_nbrs[pos + j];
				this->_nbrs[pos + j] = this->_nbrs[pos + group_len + j];
				this->_nbrs[pos + group_len + j] = temp;
			}
		}
	}
}

size_t PmergeMe::getMaxComparisons() const
{
	size_t total;
	size_t power;

	total = 0;
	for (size_t k = 1; k <= this->_nbrs.size(); k++)
	{
		power = 4;
		while (power < 3 * k)
		{
			power *= 2;
			total++;
		}
	}
	return (total);
}

t_group PmergeMe::createGroup(size_t pos, size_t group_len) const
{
	t_group group;

	group.id = pos;
	for (size_t i = 0; i < group_len; i++)
		group.nbrs.push_back(this->_nbrs[pos + i]);
	return (group);
}

// Every loser belongs to a pair: b1 <= a1, b2 <= a2, b3 <= a3
// Since loser cannot be greater than its associated winner, we need to search before winner.
// Limit represents winner's curr idx -> binary search uses range [0, limit[.
// The function returns pos where loser should be inserted to keep main chain ordered.
size_t PmergeMe::findInsertPos(const t_group &loser, size_t limit)
{
	size_t left;
	size_t right;
	size_t mid;
	int    mid_max;
	int    loser_max;

	left = 0;
	right = limit; // set limit to winner idx or if no winner set to chain size
	loser_max = loser.nbrs[loser.nbrs.size() - 1]; // get max nbr of loser group
	while (left < right) // continue till we find pos to insert loser group
	{
		mid = left + (right - left) / 2; // get mid idx of main chain
		mid_max = this->_main_chain[mid].nbrs[this->_main_chain[mid].nbrs.size() - 1]; // get max nbr of mid group
		this->_comparisons++; // count comparison
		if (loser_max < mid_max)
			right = mid; // belongs before mid->continue search in left half
		else
			left = mid + 1; // belongs after mid->continue search in right half
	}
	return (left); // left is where loser should be inserted to keep main chain ordered
}

// J(n) = J(n-1) + 2*J(n-2), J(0) = 0, J(1) = 1  -> 0, 1, 1, 3, 5, 11, 21, 43, 85...
// jacobsthal determines limits of blocks of losers that we need to insert into main chain. 
// We insert each block backwards to reduce nbr of comparisons.
// we order winners: a1 < a2 < a3 and each loser is less than its associated winner: b1 < a1, b2 < a2, b3 < a3. 
// We have to insert b2 and b3. We have two options:
// 1) insert b2 first, we need to find before a2: b1 a1 | a2 a3 (in worst case we have 2 comparisons).
//    After inserting b2, we have to insert b3: b1 a1 b2 a2 | a3 (in worst case we have 3 comparisons).
// 2) insert b3 first, we need to find before a3: b1 a1 a2 | a3 (in worst case we have 2 comparisons).
//    After inserting b3, we have to insert b2: b1 a1 | a2 b3 a3 (in worst case we have 2 comparisons).
// For this, ford johnson uses b3 -> b2 insertion order.
std::vector<size_t> PmergeMe::jacobsthalOrder() const
{
	std::vector<size_t> order; // losers idxs in jacobsthal insertion order
	size_t prev; // J(n-2)
	size_t curr; // J(n-1)
	size_t next; // J(n)
	size_t end; // last nbr to process in curr block

	prev = 1; // J(2)
	curr = 3; // J(3)
	while (prev <= this->_losers.size()) // while there are pend losers
	{
		end = curr; // set end of curr block
		if (end > this->_losers.size() + 1) // last block may contain more losers than we have, we limit it to the last loser
			end = this->_losers.size() + 1;
		for (size_t i = end; i > prev; i--) // insert losers in reverse order to reduce nbr of comparisons
			order.push_back(i - 2);
		if (curr >= this->_losers.size() + 1) // we have processed all losers
			break ;
		next = curr + 2 * prev; // J(n) = J(n-1) + 2*J(n-2)
		prev = curr; // update prev to J(n-1)
		curr = next; // update curr to J(n)
	}
	return (order);
}

void PmergeMe::insertPendLosers()
{
	std::vector<size_t> order;
	size_t 				limit;
	size_t 				insert_pos;
	size_t 				loser_idx;

	order = jacobsthalOrder(); // get losers idxs -> [1, 0, 3, 2] means insert b3, b2, b5, b4.
	for (size_t i = 0; i < order.size(); i++) // process each loser in jacobsthal order
	{
		loser_idx = order[i]; // get next loser idx to insert
		limit = this->_main_chain.size(); // allow search in entire main chain
		for (size_t j = 0; j < this->_pairs.size(); j++)
		{
			if (this->_losers[loser_idx].id == this->_pairs[j].loser.id) // find pair that has the curr loser
			{
				for (size_t k = 0; k < this->_main_chain.size(); k++)
				{
					if (this->_main_chain[k].id == this->_pairs[j].winner.id) // once we find the pair, we locate winner in main chain
					{
						limit = k; // loser cannot be greater than its winner, we limit search to before winner
						break ;
					}
				}
				break ; // we found the pair->stop search
			}
		}
		insert_pos = findInsertPos(this->_losers[loser_idx], limit); // find where to insert loser in main chain
		this->_main_chain.insert(this->_main_chain.begin() + insert_pos, this->_losers[loser_idx]);
	}
}

void PmergeMe::fordJohnsonSort(size_t group_len)
{
	std::vector<int> sorted;
	t_pair 			 pair;
	t_group 		 straggler;
	size_t 			 pair_len;
	size_t 			 pos;
	size_t 			 complete_groups;

	if (group_len == 1)
		this->_comparisons = 0;
	if (group_len == 0 || group_len > this->_nbrs.size() / 2)
		return ;
	pair_len = group_len * 2;
	complete_groups = this->_nbrs.size() / group_len;
	this->sortPairs(group_len);
	this->printNbrs(pair_len);
	this->fordJohnsonSort(pair_len);
	std::cout << "Returning recursion (group " << group_len << "):" << std::endl << std::endl;
	this->printNbrs(group_len);
	this->_pairs.clear();
	this->_main_chain.clear();
	this->_losers.clear();
	for (size_t i = 0; i < this->_nbrs.size() / pair_len; i++)
	{
		pos = i * pair_len;
		pair.pair_id = i;
		pair.loser = this->createGroup(pos, group_len);
		pair.winner = this->createGroup(pos + group_len, group_len);
		this->_pairs.push_back(pair);
		if (i == 0)
			this->_main_chain.push_back(pair.loser);
		else
			this->_losers.push_back(pair.loser);
		this->_main_chain.push_back(pair.winner);
	}
	if (complete_groups % 2 != 0)
	{
		pos = (complete_groups - 1) * group_len;
		straggler = this->createGroup(pos, group_len);
		this->_losers.push_back(straggler);
	}
	this->printChains(true);
	this->insertPendLosers();
	this->printChains(false);
	for (size_t i = 0; i < this->_main_chain.size(); i++)
	{
		for (size_t j = 0; j < this->_main_chain[i].nbrs.size(); j++)
			sorted.push_back(this->_main_chain[i].nbrs[j]);
	}
	for (size_t i = complete_groups * group_len; i < this->_nbrs.size(); i++)
		sorted.push_back(this->_nbrs[i]);
	this->_nbrs = sorted;
	std::cout << "\nRebuilt vector (group " << group_len << "):" << std::endl;
	this->printNbrs(group_len);
}
