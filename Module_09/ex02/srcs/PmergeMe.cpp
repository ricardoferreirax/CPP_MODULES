/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 04:55:32 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 10:22:32 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"

PmergeMe::PmergeMe()
{
	this->_vec_comparisons = 0;
	this->_deq_comparisons = 0;
	this->_debug = false;
	this->_use_jacobsthal = true;
}

PmergeMe::PmergeMe(const PmergeMe &other)
{
	this->_vecnbrs = other._vecnbrs;
	this->_vec_pairs = other._vec_pairs;
	this->_vec_main_chain = other._vec_main_chain;
	this->_vec_losers = other._vec_losers;
	this->_vec_comparisons = other._vec_comparisons;
	this->_deqnbrs = other._deqnbrs;
	this->_deq_pairs = other._deq_pairs;
	this->_deq_main_chain = other._deq_main_chain;
	this->_deq_losers = other._deq_losers;
	this->_deq_comparisons = other._deq_comparisons;
	this->_debug = other._debug;
	this->_use_jacobsthal = other._use_jacobsthal;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		this->_vecnbrs = other._vecnbrs;
		this->_vec_pairs = other._vec_pairs;
		this->_vec_main_chain = other._vec_main_chain;
		this->_vec_losers = other._vec_losers;
		this->_vec_comparisons = other._vec_comparisons;
		this->_deqnbrs = other._deqnbrs;
		this->_deq_pairs = other._deq_pairs;
		this->_deq_main_chain = other._deq_main_chain;
		this->_deq_losers = other._deq_losers;
		this->_deq_comparisons = other._deq_comparisons;
	}
	return (*this);
}

PmergeMe::~PmergeMe()
{

}

void PmergeMe::setDebug(bool debug)
{
	this->_debug = debug;
}

void PmergeMe::setJacobsthal(bool use_jacobsthal)
{
	this->_use_jacobsthal = use_jacobsthal;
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
	return (nbr);
}

void PmergeMe::addNumber(const std::string &token, ContainerType type)
{
	int	nbr;

	nbr = this->convertToInt(token);
	if (type == VECTOR)
		this->_vecnbrs.push_back(nbr);
	else if (type == DEQUE)
		this->_deqnbrs.push_back(nbr);
}

void PmergeMe::printNbrs(ContainerType type) const
{
	size_t size;
	size_t limit;
	int    nbr;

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

size_t PmergeMe::getComparisons(ContainerType type) const
{
	if (type == VECTOR)
		return (this->_vec_comparisons);
	return (this->_deq_comparisons);
}

size_t PmergeMe::getMaxComparisons() const
{
	size_t nbr_count;
	size_t total;
	size_t power;

	nbr_count = this->_vecnbrs.size();
	total = 0;
	for (size_t k = 1; k <= nbr_count; k++)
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

void PmergeMe::sortPairsVector(size_t group_len)
{
	size_t	pair_len;
	size_t	pos;
	int		temp;

	pair_len = group_len * 2;
	for (size_t i = 0; i < this->_vecnbrs.size() / pair_len; i++)
	{
		pos = i * pair_len;
		this->_vec_comparisons++;
		if (this->_vecnbrs[pos + group_len - 1] > this->_vecnbrs[pos + pair_len - 1])
		{
			for (size_t j = 0; j < group_len; j++)
			{
				temp = this->_vecnbrs[pos + j];
				this->_vecnbrs[pos + j] = this->_vecnbrs[pos + group_len + j];
				this->_vecnbrs[pos + group_len + j] = temp;
			}
		}
	}
}

void PmergeMe::sortPairsDeque(size_t group_len)
{
	size_t	pair_len;
	size_t	pos;
	int		temp;

	pair_len = group_len * 2;
	for (size_t i = 0; i < this->_deqnbrs.size() / pair_len; i++)
	{
		pos = i * pair_len;
		this->_deq_comparisons++;
		if (this->_deqnbrs[pos + group_len - 1] > this->_deqnbrs[pos + pair_len - 1])
		{
			for (size_t j = 0; j < group_len; j++)
			{
				temp = this->_deqnbrs[pos + j];
				this->_deqnbrs[pos + j] = this->_deqnbrs[pos + group_len + j];
				this->_deqnbrs[pos + group_len + j] = temp;
			}
		}
	}
}

t_vec_group PmergeMe::createGroupVector(size_t pos, size_t group_len) const
{
	t_vec_group group;

	group.id = pos;
	for (size_t i = 0; i < group_len; i++)
		group.nbrs.push_back(this->_vecnbrs[pos + i]);
	return (group);
}

t_deq_group PmergeMe::createGroupDeque(size_t pos, size_t group_len) const
{
	t_deq_group group;

	group.id = pos;
	for (size_t i = 0; i < group_len; i++)
		group.nbrs.push_back(this->_deqnbrs[pos + i]);
	return (group);
}

// Every loser belongs to a pair: b1 <= a1, b2 <= a2, b3 <= a3
// Since loser cannot be greater than its associated winner, we need to search before winner.
// Limit represents winner's curr idx -> binary search uses range [0, limit[.
// The function returns pos where loser should be inserted to keep main chain ordered.
size_t PmergeMe::findInsertPos(const t_vec_group &loser, size_t limit)
{
	size_t left;
	size_t right;
	size_t mid;
	int    mid_max;
	int    loser_max;

	left = 0;
	right = limit;
	loser_max = loser.nbrs.back(); // get max nbr of loser group
	if (this->_debug)
	{
		std::cout << "Search range: [0, " << limit << "[" << std::endl;
		std::cout << "Binary search:" << std::endl;
	}
	while (left < right)
	{
		mid = left + (right - left) / 2; // get mid idx of main chain
		mid_max = this->_vec_main_chain[mid].nbrs.back(); // get max nbr of mid group
		this->_vec_comparisons++;
		if (this->_debug)
			std::cout << "  left: " << left << " | right: " << right << " | mid: " << mid << " | compare: " << loser_max << " < " << mid_max;
		if (loser_max < mid_max)
		{
			if (this->_debug)
				std::cout << " -> true" << std::endl;
			right = mid; // belongs before mid -> continue search in left half
		}
		else
		{
			if (this->_debug)
				std::cout << " -> false" << std::endl;
			left = mid + 1; // belongs after mid -> continue search in right half
		}
	}
	if (this->_debug)
		std::cout << "Insertion position: " << left << std::endl;
	return (left);
}

size_t PmergeMe::findInsertPos(const t_deq_group &loser, size_t limit)
{
	size_t	left;
	size_t	right;
	size_t	mid;
	int		mid_max;
	int		loser_max;

	left = 0;
	right = limit;
	loser_max = loser.nbrs.back();
	while (left < right)
	{
		mid = left + (right - left) / 2;
		mid_max = this->_deq_main_chain[mid].nbrs.back();
		this->_deq_comparisons++;
		if (loser_max < mid_max)
			right = mid;
		else
			left = mid + 1;
	}
	return (left);
}

// J(n) = J(n-1) + 2*J(n-2), J(0) = 0, J(1) = 1  -> 0, 1, 1, 3, 5, 11, 21, 43, 85...
// jacobsthal determines limits of blocks of losers that we need to insert into main chain. 
// We insert each block backwards to reduce nbr of comparisons.
// we order winners: a1 < a2 < a3 and each loser is less than its associated winner: b1 < a1, b2 < a2, b3 < a3. 
std::vector<size_t> PmergeMe::jacobsthalOrderVector() const
{
	std::vector<size_t> order; // losers idxs in jacobsthal order
	size_t 				prev; // J(n-2)
	size_t 				curr; // J(n-1)
	size_t 				next; // J(n)
	size_t 				end; // last nbr to process in curr block of losers
	size_t 				nbr_losers;

	nbr_losers = this->_vec_losers.size();
	prev = 1; // J(2)
	curr = 3; // J(3)
	if (nbr_losers == 0)
		return (order);
	if (this->_debug)
		std::cout << "\nJacobsthal sequence: " << prev << " ";
	while (prev <= nbr_losers)
	{
		if (this->_debug)
			std::cout << curr << " ";
		end = curr;
		if (end > nbr_losers + 1)
			end = nbr_losers + 1;
		for (size_t i = end; i > prev; i--)
			order.push_back(i - 2); // insert losers in reverse order
		if (curr >= nbr_losers + 1)
			break ; // we have processed all pend losers
		next = curr + 2 * prev; // J(n) = J(n-1) + 2*J(n-2)
		prev = curr; // update to J(n-1)
		curr = next; // update to J(n)
	}
	if (this->_debug)
		std::cout << std::endl;
	return (order);
}

std::deque<size_t> PmergeMe::jacobsthalOrderDeque() const
{
	std::deque<size_t> order;
	size_t 			   prev;
	size_t 			   curr;
	size_t 			   next;
	size_t 			   end;
	size_t 			   nbr_losers;

	nbr_losers = this->_deq_losers.size();
	prev = 1;
	curr = 3;
	while (prev <= nbr_losers)
	{
		end = curr;
		if (end > nbr_losers + 1)
			end = nbr_losers + 1;
		for (size_t i = end; i > prev; i--)
			order.push_back(i - 2);
		if (curr >= nbr_losers + 1)
			break ;
		next = curr + 2 * prev;
		prev = curr;
		curr = next;
	}
	return (order);
}

void PmergeMe::insertPendLosersVector()
{
	std::vector<size_t> order;
	size_t 				limit;
	size_t 				insert_pos;
	size_t 				loser_idx;

	if (this->_use_jacobsthal)
		order = this->jacobsthalOrderVector();
	else
	{
		for (size_t i = 0; i < this->_vec_losers.size(); i++)
			order.push_back(i);
	}
	if (order.empty())
		return ;
	if (this->_debug)
	{
		std::cout << "Insertion order: ";
		for (size_t i = 0; i < order.size(); i++)
			std::cout << "b" << order[i] + 2 << " ";
		std::cout << std::endl;
	}
	for (size_t i = 0; i < order.size(); i++)
	{
		loser_idx = order[i];
		const t_vec_group &loser = this->_vec_losers[loser_idx];
		limit = this->_vec_main_chain.size();
		for (size_t j = 0; j < this->_vec_pairs.size(); j++)
		{
			if (loser.id != this->_vec_pairs[j].loser.id)
				continue ;
			for (size_t k = 0; k < this->_vec_main_chain.size(); k++)
			{
				if (this->_vec_main_chain[k].id == this->_vec_pairs[j].winner.id)
				{
					limit = k;
					break ;
				}
			}
			break ;
		}
		if (this->_debug)
		{
			std::cout << "\nInserting b" << loser_idx + 2 << ": ";
			this->printGroup(loser_idx, true, VECTOR);
			std::cout << std::endl;
		}
		insert_pos = this->findInsertPos(loser, limit);
		this->_vec_main_chain.insert(this->_vec_main_chain.begin() + insert_pos, loser);
		if (this->_debug)
		{
			std::cout << "\nMain chain: ";
			for (size_t j = 0; j < this->_vec_main_chain.size(); j++)
			{
				this->printGroup(j, false, VECTOR);
				std::cout << " ";
			}
			std::cout << std::endl;
		}
	}
}

void PmergeMe::insertPendLosersDeque()
{
	std::deque<size_t> order;
	size_t			   limit;
	size_t			   insert_pos;
	size_t			   loser_idx;

	order = this->jacobsthalOrderDeque();
	for (size_t i = 0; i < order.size(); i++)
	{
		loser_idx = order[i];
		limit = this->_deq_main_chain.size();
		for (size_t j = 0; j < this->_deq_pairs.size(); j++)
		{
			if (this->_deq_losers[loser_idx].id == this->_deq_pairs[j].loser.id)
			{
				for (size_t k = 0; k < this->_deq_main_chain.size(); k++)
				{
					if (this->_deq_main_chain[k].id == this->_deq_pairs[j].winner.id)
					{
						limit = k;
						break ;
					}
				}
				break ;
			}
		}
		insert_pos = this->findInsertPos(this->_deq_losers[loser_idx], limit);
		this->_deq_main_chain.insert(this->_deq_main_chain.begin() + insert_pos, this->_deq_losers[loser_idx]);
	}
}

void PmergeMe::fordJohnsonSortVector(size_t group_len)
{
	std::vector<int> sorted;
	t_vec_pair 		 pair;
	t_vec_group 	 straggler;
	size_t 			 pair_len;
	size_t 			 pos;
	size_t 			 complete_groups;

	if (group_len == 1)
		this->_vec_comparisons = 0;
	if (group_len == 0 || group_len > this->_vecnbrs.size() / 2)
		return ;
	pair_len = group_len * 2;
	if (this->_debug)
	{
		std::cout << "\n========== RECURSION (group " << group_len << ") ==========\n\n";
		this->printGroups(group_len, VECTOR, false, true);
	}
	this->sortPairsVector(group_len);
	if (this->_debug)
	{
		std::cout << std::endl;
		this->printGroups(pair_len, VECTOR, true, false);
		std::cout << std::endl;
		this->printGroups(pair_len, VECTOR, false, true);
	}
	this->fordJohnsonSortVector(pair_len);
	if (this->_debug)
	{
		std::cout << "\n========== RETURNING RECURSION (group " << group_len << ") ==========\n\n";
		this->printGroups(group_len, VECTOR, false, true);
		std::cout << std::endl;
		this->printGroups(pair_len, VECTOR, true, false);
	}
	complete_groups = this->_vecnbrs.size() / group_len;
	this->_vec_pairs.clear();
	this->_vec_main_chain.clear();
	this->_vec_losers.clear();
	for (size_t i = 0; i < this->_vecnbrs.size() / pair_len; i++)
	{
		pos = i * pair_len;
		pair.pair_id = i;
		pair.loser = this->createGroupVector(pos, group_len);
		pair.winner = this->createGroupVector(pos + group_len, group_len);
		this->_vec_pairs.push_back(pair);
		if (i == 0)
			this->_vec_main_chain.push_back(pair.loser);
		else
			this->_vec_losers.push_back(pair.loser);
		this->_vec_main_chain.push_back(pair.winner);
	}
	if (complete_groups % 2 != 0)
	{
		pos = (complete_groups - 1) * group_len;
		straggler = this->createGroupVector(pos, group_len);
		this->_vec_losers.push_back(straggler);
	}
	if (this->_debug)
	{
		std::cout << "\nBefore insertion:" << std::endl;
		this->printChains(VECTOR, false);
	}
	this->insertPendLosersVector();
	if (this->_debug)
	{
		std::cout << "\nAfter insertion:" << std::endl;
		this->printChains(VECTOR, true);
	}
	for (size_t i = 0; i < this->_vec_main_chain.size(); i++)
	{
		for (size_t j = 0; j < this->_vec_main_chain[i].nbrs.size(); j++)
			sorted.push_back(this->_vec_main_chain[i].nbrs[j]);
	}
	for (size_t i = complete_groups * group_len; i < this->_vecnbrs.size(); i++)
		sorted.push_back(this->_vecnbrs[i]);
	this->_vecnbrs = sorted;
	if (this->_debug)
	{
		std::cout << "\nRebuilt vector:" << std::endl;
		this->printGroups(group_len, VECTOR, false, true);
	}
}

void PmergeMe::fordJohnsonSortDeque(size_t group_len)
{
	std::deque<int> sorted;
	t_deq_pair 		pair;
	t_deq_group 	straggler;
	size_t 			pair_len;
	size_t 			pos;
	size_t 			complete_groups;

	if (group_len == 1)
		this->_deq_comparisons = 0;
	if (group_len == 0 || group_len > this->_deqnbrs.size() / 2)
		return ;
	pair_len = group_len * 2;
	this->sortPairsDeque(group_len);
	this->fordJohnsonSortDeque(pair_len);
	complete_groups = this->_deqnbrs.size() / group_len;
	this->_deq_pairs.clear();
	this->_deq_main_chain.clear();
	this->_deq_losers.clear();
	for (size_t i = 0; i < this->_deqnbrs.size() / pair_len; i++)
	{
		pos = i * pair_len;
		pair.pair_id = i;
		pair.loser = this->createGroupDeque(pos, group_len);
		pair.winner = this->createGroupDeque(pos + group_len, group_len);
		this->_deq_pairs.push_back(pair);
		if (i == 0)
			this->_deq_main_chain.push_back(pair.loser);
		else
			this->_deq_losers.push_back(pair.loser);
		this->_deq_main_chain.push_back(pair.winner);
	}
	if (complete_groups % 2 != 0)
	{
		pos = (complete_groups - 1) * group_len;
		straggler = this->createGroupDeque(pos, group_len);
		this->_deq_losers.push_back(straggler);
	}
	this->insertPendLosersDeque();
	for (size_t i = 0; i < this->_deq_main_chain.size(); i++)
	{
		for (size_t j = 0; j < this->_deq_main_chain[i].nbrs.size(); j++)
			sorted.push_back(this->_deq_main_chain[i].nbrs[j]);
	}
	for (size_t i = complete_groups * group_len; i < this->_deqnbrs.size(); i++)
		sorted.push_back(this->_deqnbrs[i]);
	this->_deqnbrs = sorted;
}
