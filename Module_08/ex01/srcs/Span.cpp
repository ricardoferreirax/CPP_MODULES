/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:20:20 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/28 20:36:39 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/Span.hpp"
#include <iostream>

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
		this->_n = other._n;
		this->_nbrs = other._nbrs;
	}
	return (*this);
}

Span::~Span()
{
	std::cout << "Destructor called" << std::endl;
}

void Span::addNumber(int nbr)
{
	if (this->_nbrs.size() >= this->_n)
		throw std::runtime_error("cannot add more numbers");
	this->_nbrs.push_back(nbr);
}

void Span::printNumbers()
{
	std::vector<int>::iterator it;
	for (it = this->_nbrs.begin(); it != this->_nbrs.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;
}

unsigned int Span::longestSpan()
{
	std::vector<int>::iterator min_it;
	std::vector<int>::iterator max_it;
	int min_nbr;
	int max_nbr;
	unsigned int span;

	if (this->_nbrs.size() < 2)
		throw std::runtime_error("not enough numbers");
	min_it = std::min_element(this->_nbrs.begin(), this->_nbrs.end());
	max_it = std::max_element(this->_nbrs.begin(), this->_nbrs.end());
	min_nbr = *min_it;
	max_nbr = *max_it;
	span = static_cast<unsigned int>(max_nbr) - static_cast<unsigned int>(min_nbr);
	return (span);
}
