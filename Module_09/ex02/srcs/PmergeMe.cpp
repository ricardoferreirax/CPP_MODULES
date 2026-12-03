/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 04:55:32 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 17:44:14 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"

PmergeMe::PmergeMe()
{
	this->_vec_cmp = 0;
	this->_deq_cmp = 0;
}

PmergeMe::PmergeMe(const PmergeMe &other)
{
	*this = other;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		this->_vecnbrs = other._vecnbrs;
		this->_deqnbrs = other._deqnbrs;
		this->_vec_cmp = other._vec_cmp;
		this->_deq_cmp = other._deq_cmp;
	}
	return (*this);
}

PmergeMe::~PmergeMe()
{
}

const char *PmergeMe::EmptyArgumentException::what() const throw()
{
	return ("Empty argument.");
}

const char *PmergeMe::InvalidNumberException::what() const throw()
{
	return ("Invalid number.");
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
	if (nbr == 0)
		throw InvalidNumberException();
	return (nbr);
}

bool PmergeMe::isSorted() const
{
	if (this->_vecnbrs.size() != this->_deqnbrs.size())
		return (false);
	for (size_t i = 0; i < this->_vecnbrs.size(); i++)
	{
		if (this->_vecnbrs[i] != this->_deqnbrs[i])
			return (false);
		if (i > 0 && this->_vecnbrs[i - 1] > this->_vecnbrs[i])
			return (false);
	}
	return (true);
}

void PmergeMe::fillVector(int ac, char **av)
{
	this->_vecnbrs.clear();
	for (int i = 1; i < ac; i++)
		this->_vecnbrs.push_back(this->convertToInt(av[i]));
}

void PmergeMe::fillDeque(int ac, char **av)
{
	this->_deqnbrs.clear();
	for (int i = 1; i < ac; i++)
		this->_deqnbrs.push_back(this->convertToInt(av[i]));
}

void PmergeMe::printNbrs() const
{
	for (size_t i = 0; i < this->_vecnbrs.size(); i++)
		std::cout << " " << this->_vecnbrs[i];
	std::cout << std::endl;
}

size_t PmergeMe::getVectorCmp() const
{
	return (this->_vec_cmp);
}

size_t PmergeMe::getDequeCmp() const
{
	return (this->_deq_cmp);
}

size_t PmergeMe::getMaxComparisons() const
{
	size_t total;
	size_t power;

	total = 0;
	for (size_t k = 1; k <= this->_vecnbrs.size(); k++)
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

void PmergeMe::sortPairsVector(size_t len)
{
	size_t	pair_len;
	size_t	pos;
	int		temp;

	pair_len = len * 2;
	for (size_t i = 0; i < this->_vecnbrs.size() / pair_len; i++)
	{
		pos = i * pair_len;
		this->_vec_cmp++;
		if (this->_vecnbrs[pos + len - 1] > this->_vecnbrs[pos + pair_len - 1])
		{
			for (size_t j = 0; j < len; j++)
			{
				temp = this->_vecnbrs[pos + j];
				this->_vecnbrs[pos + j] = this->_vecnbrs[pos + len + j];
				this->_vecnbrs[pos + len + j] = temp;
			}
		}
	}
}

void PmergeMe::sortPairsDeque(size_t len)
{
	size_t	pair_len;
	size_t	pos;
	int		temp;

	pair_len = len * 2;
	for (size_t i = 0; i < this->_deqnbrs.size() / pair_len; i++)
	{
		pos = i * pair_len;
		this->_deq_cmp++;
		if (this->_deqnbrs[pos + len - 1] > this->_deqnbrs[pos + pair_len - 1])
		{
			for (size_t j = 0; j < len; j++)
			{
				temp = this->_deqnbrs[pos + j];
				this->_deqnbrs[pos + j] = this->_deqnbrs[pos + len + j];
				this->_deqnbrs[pos + len + j] = temp;
			}
		}
	}
}

std::vector<size_t> PmergeMe::jacobsthalOrderVector(size_t len) const
{
	std::vector<size_t> order;
	size_t 				prev;
	size_t 				curr;
	size_t 				next;
	size_t 				end;

	prev = 1;
	curr = 3;
	while (prev <= len)
	{
		end = curr;
		if (end > len + 1)
			end = len + 1;
		for (size_t i = end; i > prev; i--)
			order.push_back(i - 2);
		if (curr >= len + 1)
			break ;
		next = curr + 2 * prev;
		prev = curr;
		curr = next;
	}
	return (order);
}

std::deque<size_t> PmergeMe::jacobsthalOrderDeque(size_t len) const
{
	std::deque<size_t> order;
	size_t 			   prev;
	size_t 			   curr;
	size_t 			   next;
	size_t 			   end;

	prev = 1;
	curr = 3;
	while (prev <= len)
	{
		end = curr;
		if (end > len + 1)
			end = len + 1;
		for (size_t i = end; i > prev; i--)
			order.push_back(i - 2);
		if (curr >= len + 1)
			break ;
		next = curr + 2 * prev;
		prev = curr;
		curr = next;
	}
	return (order);
}

void PmergeMe::insertPendLosersVector(std::vector<size_t> &chain, const std::vector<size_t> &losers, size_t len)
{
	std::vector<size_t> order;
	size_t 				loser;
	size_t 				winner;
	size_t 				limit;
	size_t 				left;
	size_t 				mid;
	int 				target;

	order = this->jacobsthalOrderVector(losers.size());
	for (size_t i = 0; i < order.size(); i++)
	{
		loser = losers[order[i]];
		winner = loser + len;
		limit = chain.size();
		left = 0;
		target = this->_vecnbrs[loser];
		for (size_t j = 0; j < chain.size(); j++)
		{
			if (chain[j] == winner)
			{
				limit = j;
				break ;
			}
		}
		// std::cout << "\ninserting: " << target << std::endl;
		// if (limit < chain.size())
		// 	std::cout << "winner: " << this->_vecnbrs[winner] << std::endl;
		// else
		// 	std::cout << "winner: None (straggler)" << std::endl;
		// std::cout << "search range: [ ";
		// for (size_t j = 0; j < limit; j++)
		// 	std::cout << this->_vecnbrs[chain[j]] << " ";
		// std::cout << "]" << std::endl;
		while (left < limit)
		{
			mid = left + (limit - left) / 2;
			this->_vec_cmp++;
			// std::cout << "compare: " << target << " < " << this->_vecnbrs[chain[mid]] << std::endl;
			if (target < this->_vecnbrs[chain[mid]])
				limit = mid;
			else
				left = mid + 1;
		}
		// std::cout << "insert pos: " << left << std::endl;
		chain.insert(chain.begin() + left, loser);
		// std::cout << "main chain: ";
		// for (size_t j = 0; j < chain.size(); j++)
		// {
		// 	std::cout << "[ ";
		// 	for (size_t k = 0; k < len; k++)
		// 		std::cout << this->_vecnbrs[chain[j] - len + 1 + k] << " ";
		// 	std::cout << "] ";
		// }
		// std::cout << std::endl;
	}
}

void PmergeMe::insertPendLosersDeque(std::deque<size_t> &chain, const std::deque<size_t> &losers, size_t len)
{
	std::deque<size_t> order;
	size_t			   loser;
	size_t			   winner;
	size_t			   limit;
	size_t			   left;
	size_t			   mid;
	int				   target;

	order = this->jacobsthalOrderDeque(losers.size());
	for (size_t i = 0; i < order.size(); i++)
	{
		loser = losers[order[i]];
		winner = loser + len;
		limit = chain.size();
		left = 0;
		target = this->_deqnbrs[loser];
		for (size_t j = 0; j < chain.size(); j++)
		{
			if (chain[j] == winner)
			{
				limit = j;
				break ;
			}
		}
		while (left < limit)
		{
			mid = left + (limit - left) / 2;
			this->_deq_cmp++;
			if (target < this->_deqnbrs[chain[mid]])
				limit = mid;
			else
				left = mid + 1;
		}
		chain.insert(chain.begin() + left, loser);
	}
}

void PmergeMe::fordJohnsonSortVector(size_t len)
{
	std::vector<int>    sorted; 
	std::vector<size_t> chain;
	std::vector<size_t> losers;
	size_t				pair_len;
	size_t				groups;
	size_t				pos;
	size_t				straggler;

	if (len == 1)
		this->_vec_cmp = 0;
	if (len == 0 || len > this->_vecnbrs.size() / 2)
		return ;
	// std::cout << "\nrecursion: " << len << std::endl;
	// printGroups(len);
	pair_len = len * 2;
	this->sortPairsVector(len);
	// std::cout << "\nafter pair sorting: " << std::endl;
	// printGroups(len, true);
	this->fordJohnsonSortVector(pair_len);
	// std::cout << "\nreturn: " << len << std::endl;
	// printGroups(len, true);
	groups = this->_vecnbrs.size() / len;
	for (size_t i = 0; i < groups / 2; i++)
	{
		pos = i * pair_len + len - 1;
		if (i == 0)
			chain.push_back(pos);
		else
			losers.push_back(pos);
		chain.push_back(pos + len);
	}
	if (groups % 2 != 0)
	{
		straggler = groups * len - 1;
		losers.push_back(straggler);
	}
	// std::cout << "\nbefore inserting pend losers; " << std::endl;
	// printGroups(len, false, chain, losers);
	this->insertPendLosersVector(chain, losers, len);
	// std::cout << "\nafter inserting pend losers; " << std::endl;
	// printGroups(len, false, chain);
	for (size_t i = 0; i < chain.size(); i++)
	{
		pos = chain[i] - (len - 1);
		for (size_t j = 0; j < len; j++)
			sorted.push_back(this->_vecnbrs[pos + j]);
	}
	for (size_t i = groups * len; i < this->_vecnbrs.size(); i++)
		sorted.push_back(this->_vecnbrs[i]);
	this->_vecnbrs = sorted;
}

void PmergeMe::fordJohnsonSortDeque(size_t len)
{
	std::deque<int>    sorted;
	std::deque<size_t> chain;
	std::deque<size_t> losers;
	size_t			   pair_len;
	size_t			   groups;
	size_t			   pos;
	size_t			   straggler;

	if (len == 1)
		this->_deq_cmp = 0;
	if (len == 0 || len > this->_deqnbrs.size() / 2)
		return ;
	pair_len = len * 2;
	this->sortPairsDeque(len);
	this->fordJohnsonSortDeque(pair_len);
	groups = this->_deqnbrs.size() / len;
	for (size_t i = 0; i < groups / 2; i++)
	{
		pos = i * pair_len + len - 1;
		if (i == 0)
			chain.push_back(pos);
		else
			losers.push_back(pos);
		chain.push_back(pos + len);
	}
	if (groups % 2 != 0)
	{
		straggler = groups * len - 1;
		losers.push_back(straggler);
	}
	this->insertPendLosersDeque(chain, losers, len);
	for (size_t i = 0; i < chain.size(); i++)
	{
		pos = chain[i] - (len - 1);
		for (size_t j = 0; j < len; j++)
			sorted.push_back(this->_deqnbrs[pos + j]);
	}
	for (size_t i = groups * len; i < this->_deqnbrs.size(); i++)
		sorted.push_back(this->_deqnbrs[i]);
	this->_deqnbrs = sorted;
}

// void PmergeMe::printGroups(size_t len, bool show_pairs,
// 	const std::vector<size_t> &chain, const std::vector<size_t> &losers) const
// {
// 	size_t pos;
// 	size_t pair_len;

// 	if (len == 0)
// 		return ;
// 	std::cout << "Vector:     ";
// 	for (size_t i = 0; i < this->_vecnbrs.size(); i++)
// 	{
// 		if (i % len == 0)
// 			std::cout << "[ ";
// 		std::cout << this->_vecnbrs[i] << " ";
// 		if ((i + 1) % len == 0 || i + 1 == this->_vecnbrs.size())
// 			std::cout << "] ";
// 	}
// 	std::cout << std::endl;
// 	if (show_pairs)
// 	{
// 		pair_len = len * 2;
// 		for (size_t side = 0; side < 2; side++)
// 		{
// 			if (side == 0)
// 				std::cout << "\nLosers:     ";
// 			else
// 				std::cout << "Winners:    ";

// 			for (size_t i = 0; i < this->_vecnbrs.size() / pair_len; i++)
// 			{
// 				pos = i * pair_len + side * len;
// 				std::cout << "[ ";
// 				for (size_t j = 0; j < len; j++)
// 					std::cout << this->_vecnbrs[pos + j] << " ";
// 				std::cout << "] ";
// 			}
// 			std::cout << std::endl;
// 		}
// 	}
// 	if (chain.empty() && losers.empty())
// 		return ;
// 	std::cout << "Main chain: ";
// 	for (size_t i = 0; i < chain.size(); i++)
// 	{
// 		pos = chain[i] - (len - 1);
// 		std::cout << "[ ";
// 		for (size_t j = 0; j < len; j++)
// 			std::cout << this->_vecnbrs[pos + j] << " ";
// 		std::cout << "] ";
// 	}
// 	std::cout << std::endl;
// 	std::cout << "Pend chain: ";
// 	for (size_t i = 0; i < losers.size(); i++)
// 	{
// 		pos = losers[i] - (len - 1);
// 		std::cout << "[ ";
// 		for (size_t j = 0; j < len; j++)
// 			std::cout << this->_vecnbrs[pos + j] << " ";
// 		std::cout << "] ";
// 	}
// 	if (losers.empty())
// 		std::cout << "Empty";
// 	std::cout << std::endl;
// }
