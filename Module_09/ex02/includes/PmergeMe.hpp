/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:38:43 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 17:55:22 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <climits>
#include <cstddef>
#include <ctime>
#include <deque>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

class	PmergeMe
{
	private:
		std::vector<int> _vecnbrs;
		std::deque<int>  _deqnbrs;
		size_t 			 _vec_cmp;
		size_t 			 _deq_cmp;

		int convertToInt(const std::string &token);
	
		void sortPairsVector(size_t len);
		std::vector<size_t> jacobsthalOrderVector(size_t len) const;
		void insertPendLosersVector(std::vector<size_t> &chain, const std::vector<size_t> &losers, size_t len);
		
		void sortPairsDeque(size_t len);
		std::deque<size_t> jacobsthalOrderDeque(size_t len) const;
		void insertPendLosersDeque(std::deque<size_t> &chain, const std::deque<size_t> &losers, size_t len);
		
		// void printGroups(size_t len, bool show_pairs = false, const std::vector<size_t> &chain = std::vector<size_t>(), 
		// const std::vector<size_t> &losers = std::vector<size_t>()) const;

	public:
		PmergeMe();
		PmergeMe(int ac, char **av);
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
		class OverflowException : public std::exception
		{
			public:
				const char *what() const throw();
		};
		
		size_t	getVectorCmp() const;
		size_t	getDequeCmp() const;
		size_t	getMaxComparisons() const;
		bool 	isSorted() const;
		void 	fillVector(int ac, char **av);
		void 	fillDeque(int ac, char **av);
		void 	printNbrs() const;
		void 	fordJohnsonSortVector(size_t len);
		void 	fordJohnsonSortDeque(size_t len);
	
};

#endif
