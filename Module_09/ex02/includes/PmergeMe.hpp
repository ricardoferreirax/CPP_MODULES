/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:48:14 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/02 03:20:19 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <climits>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
#include <exception>

typedef struct s_group
{
	std::vector<int> nbrs;
	size_t	id;
}			t_group;

typedef struct s_pair
{
	t_group	loser;
	t_group	winner;
	size_t	pair_id;
}			t_pair;

class PmergeMe
{
	private:
		std::vector<int>     _nbrs;
		std::vector<t_pair>  _pairs; // store pairs of groups
		std::vector<t_group> _main_chain; // store main chain groups idxs
		std::vector<t_group> _losers; // store losers groups idxs
		size_t 				 _comparisons;

		int 	convertToInt(const std::string &token);
		t_group create_group(size_t pos, size_t group_size) const;
		size_t 	find_insert_pos(const t_group &loser, size_t limit);
		void 	swap_groups(size_t first, size_t second, size_t group_size);
		void 	print_group(const t_group &group) const;
		void 	print_chains(bool show_pairs) const;
		void 	insert_pend_losers();

		std::vector<size_t> jacobsthal_order() const;

	public:
		PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe();

		class EmptyArgumentException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class InvalidNumberException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class NonPositiveNumberException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class OverflowException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		void	addNumber(const std::string &token);
		bool 	isSorted() const;
		void	print_nbrs(size_t group_size) const;
		size_t  getComparisons() const;
		size_t  getMaxComparisons() const;
		void	ford_johnson_sort(size_t group_size);
};

#endif
