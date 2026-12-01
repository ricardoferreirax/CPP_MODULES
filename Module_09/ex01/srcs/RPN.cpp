/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:09:35 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/01 21:47:34 by rmedeiro         ###   ########.fr       */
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

const char *RPN::EmptyStackException::what() const throw()
{
	return ("empty stack.");
}

const char *RPN::InvalidTokenException::what() const throw()
{
	return ("invalid token.");
}

bool RPN::isSpace(char c)
{
	return (c == ' ' || c == '\t');
}

bool RPN::checkNumber(const std::string &token)
{
	if (token.size() == 1 && token[0] >= '0' && token[0] <= '9')
		return (true);
	return (false);
}

bool RPN::checkOperator(const std::string &token)
{
	char op;

	if (token.size() != 1)
		return (false);
	op = token[0];
	if (op == '+' || op == '-' || op == '*' || op == '/')
		return (true);
	return (false);
}

int RPN::convertToInt(const std::string &token)
{
	int nbr;

	if (!this->checkNumber(token))
		throw InvalidTokenException();
	nbr = token[0] - '0';
	return (nbr);
}

void RPN::pushNumber(int nbr)
{
	this->_stack.push(nbr);
}

int RPN::popNumber()
{
	int	nbr;

	if (this->_stack.empty())
		throw EmptyStackException();
	nbr = this->_stack.top();
	this->_stack.pop();
	return (nbr);
}

void RPN::printStack()
{
	std::stack<int> tmp;

	tmp = this->_stack;
	std::cout << "stack size: " << tmp.size() << std::endl;
	std::cout << "stack (top -> bottom): ";
	while (!tmp.empty())
	{
		std::cout << tmp.top() << " ";
		tmp.pop();
	}
	std::cout << std::endl;
}

std::string RPN::extractToken(const std::string &expression, size_t &i)
{
	std::string token;
	
	while (i < expression.size() && this->isSpace(expression[i]))
		i++;
	while (i < expression.size() && !this->isSpace(expression[i]))
	{
		token += expression[i];
		i++;
	}
	return (token);
}

void RPN::processExpression(const std::string &expression)
{
	std::string token;
	size_t 		i;
	int 		nbr;

	i = 0;
	while (i < expression.size())
	{
		token = this->extractToken(expression, i);
		if (token.empty())
			continue ;
		if (this->checkNumber(token))
		{
			nbr = this->convertToInt(token);
			this->pushNumber(nbr);
		}
		else if (this->checkOperator(token))
			std::cout << "operator: " << token << std::endl;
		else
			throw InvalidTokenException();
	}
	this->printStack();
}
