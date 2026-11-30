/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:20:20 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/30 14:34:30 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/Span.hpp"
#include <iostream>
#include <algorithm>
#include <vector>

// creates an empty object with a max capacity of 0
Span::Span()
{
	std::cout << "Default constructor called" << std::endl;
	this->_n = 0;
}

Span::Span(unsigned int n)
{
	std::cout << "Parameterized constructor called" << std::endl;
	this->_n = n;
}

Span::Span(const Span &other)
{
	std::cout << "Copy constructor called" << std::endl;
	this->_n = other._n;
	this->_nbrs = other._nbrs;
}

Span &Span::operator=(const Span &other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
	{
		this->_nbrs = other._nbrs;
		this->_n = other._n;
	}
	return (*this);
}

Span::~Span()
{
	std::cout << "Destructor called" << std::endl;
}

const char *Span::CapacityExceededException::what() const throw()
{
	return ("cannot add more numbers");
}

const char *Span::EmptySpanException::what() const throw()
{
	return ("span is empty");
}

// inserts a single int into nbrs vector if capacity is not exceeded
// with push_back() appending nbr to the end of vector
void Span::addNumber(int nbr)
{
	if (this->_nbrs.size() >= this->_n)
		throw CapacityExceededException();
	this->_nbrs.push_back(nbr);
}

void Span::printNumbers()
{
	std::vector<int>::iterator it;
	
	for (it = this->_nbrs.begin(); it != this->_nbrs.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;
}

// calculates the largest numerical distance between any two ints in vector
// largest possible distance is obtained by substracting smallest from largest elements
unsigned int Span::longestSpan()
{
	std::vector<int>::iterator min_it; // iterator point to min element
	std::vector<int>::iterator max_it;
	int						   min; // store min value
	int						   max;
	unsigned int			   span;

	if (this->_nbrs.size() < 2)
		throw EmptySpanException();
	min_it = std::min_element(this->_nbrs.begin(), this->_nbrs.end()); // find smallest in vector ->returns an iterator to smallest
	max_it = std::max_element(this->_nbrs.begin(), this->_nbrs.end()); // find largest in vector ->returns an iterator to largest
	min = *min_it;
	max = *max_it;
	span = static_cast<unsigned int>(max) - static_cast<unsigned int>(min); // convert both to unsigned int to avoid int overflow
	return (span);
}

// calculates the shortest numerical distance between any two ints in vector
// the sorted distance must occur between two consecutive elements in sorted vector
unsigned int Span::shortestSpan()
{
	std::vector<int>::iterator it;
	std::vector<int> 		   sorted;
	int 					   prev;
	int 					   curr;
	unsigned int 			   span;
	unsigned int 			   min_span;

	if (this->_nbrs.size() < 2)
		throw EmptySpanException();
	sorted = this->_nbrs;
	std::sort(sorted.begin(), sorted.end());
	min_span = static_cast<unsigned int>(sorted[1]) - static_cast<unsigned int>(sorted[0]);
	for (it = sorted.begin() + 2; it != sorted.end(); it++)
	{
		if (min_span == 0)
			return (0);
		prev = *(it - 1);
		curr = *it;
		span = static_cast<unsigned int>(curr) - static_cast<unsigned int>(prev);
		if (span < min_span)
			min_span = span;
	}
	return (min_span);
}
