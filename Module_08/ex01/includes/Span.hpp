/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:19:04 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/28 21:37:48 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SPAN_HPP
#define SPAN_HPP

#include <iostream>
#include <vector>
#include <algorithm>

class Span
{
	private:
		unsigned int _n;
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
		void addNumbers(T first, T last);
};

template <typename T> 
void Span::addNumbers(T first, T last)
{
	T it;
	unsigned int count;

	count = 0;
	for (it = first; it != last; it++)
	{
		if (count >= this->_n - this->_nbrs.size())
			throw std::runtime_error("cannot add more numbers");
		count++;
	}
	this->_nbrs.insert(this->_nbrs.end(), first, last);
}

#endif
