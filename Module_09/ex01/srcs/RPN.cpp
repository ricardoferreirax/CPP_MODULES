/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:09:35 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/01 19:09:47 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/RPN.hpp"

RPN::RPN()
{
	std::cout << "Default constructor called" << std::endl;
}

RPN::RPN(const RPN &other)
{
	std::cout << "Copy constructor called" << std::endl;
	this->_stack = other._stack;
}

RPN &RPN::operator=(const RPN &other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		this->_stack = other._stack;
	return (*this);
}

RPN::~RPN()
{
	std::cout << "Destructor called" << std::endl;
}
