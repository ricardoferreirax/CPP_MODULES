/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 04:54:54 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 10:49:50 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <climits>
#include <cstddef>
#include <deque>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include <ctime>

enum	ContainerType
{
	VECTOR,
	DEQUE
};

typedef struct s_vec_group
{
	std::vector<int> nbrs;
	size_t			 id;
}	t_vec_group;

typedef struct s_vec_pair
{
	t_vec_group	loser;
	t_vec_group	winner;
	size_t		pair_id;
}	t_vec_pair;

typedef struct s_deq_group
{
	std::deque<int> nbrs;
	size_t			id;
}	t_deq_group;

typedef struct s_deq_pair
{
	t_deq_group	loser;
	t_deq_group	winner;
	size_t		pair_id;
}	t_deq_pair;

class	PmergeMe
{
	private:
		std::vector<int>	     _vecnbrs;
		std::vector<t_vec_pair>  _vec_pairs;
		std::vector<t_vec_group> _vec_main_chain;
		std::vector<t_vec_group> _vec_losers;
		size_t 					 _vec_comparisons;

		std::deque<int> 		 _deqnbrs;
		std::deque<t_deq_pair>   _deq_pairs;
		std::deque<t_deq_group>  _deq_main_chain;
		std::deque<t_deq_group>  _deq_losers;
		size_t                   _deq_comparisons;

		// bool _debug;
		bool _use_jacobsthal;

		t_vec_group createGroupVector(size_t pos, size_t group_len) const;
		int 		convertToInt(const std::string &token);
		void 		sortPairsVector(size_t group_len);
		size_t 		findInsertPos(const t_vec_group &loser, size_t limit);
		void 		insertPendLosersVector();
		std::vector<size_t> jacobsthalOrderVector() const;

		t_deq_group createGroupDeque(size_t pos, size_t group_len) const;
		void 		sortPairsDeque(size_t group_len);
		size_t 		findInsertPos(const t_deq_group &loser, size_t limit);
		void 		insertPendLosersDeque();
		std::deque<size_t> jacobsthalOrderDeque() const;

		// void 		printGroups(size_t group_len, ContainerType type, bool show_pairs, bool show_vector) const;
		// void 		printGroup(size_t pos, bool is_pending, ContainerType type) const;
		// void 		printChains(ContainerType type, bool after_insertion) const;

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

		void		addNumber(const std::string &token, ContainerType type);
		void		printNbrs(ContainerType type) const;
		size_t 		getComparisons(ContainerType type) const;
		size_t 		getMaxComparisons() const;
		void 		fordJohnsonSortVector(size_t group_len);
		void 		fordJohnsonSortDeque(size_t group_len);

		//void 		setDebug(bool debug);
		//void 		setJacobsthal(bool use_jacobsthal);
};

#endif
