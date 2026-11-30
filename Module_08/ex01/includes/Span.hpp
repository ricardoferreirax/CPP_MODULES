/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:19:04 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/30 14:23:39 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SPAN_HPP
#define SPAN_HPP

#include <algorithm>
#include <iostream>
#include <vector>

class	Span
{
	private:
		unsigned int 	 _n; // max nbrs of ints that span is allowed to store
		std::vector<int> _nbrs;

	public:
		Span();
		Span(unsigned int n);
		Span(const Span &other);
		Span &operator=(const Span &other);
		~Span();

		void addNumber(int nbr);
		void printNumbers();
		unsigned int longestSpan();
		unsigned int shortestSpan();

		template <typename T> 
		void addNumbers(T first, T last)
		{
			T 			 it;
			unsigned int count;

			count = 0;
			for (it = first; it != last; it++)
			{
				if (count >= this->_n - this->_nbrs.size())
					throw CapacityExceededException(); // if add more nbrs than capacity allows ->throw exception
				count++;
			}
			this->_nbrs.insert(this->_nbrs.end(), first, last); // insert range of elements into the end of vector
		}

		class CapacityExceededException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class EmptySpanException : public std::exception
		{
			public:
				const char *what() const throw();
		};
};

#endif
