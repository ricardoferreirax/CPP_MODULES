/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:09:35 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/02 00:14:39 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/RPN.hpp"

RPN::RPN()
{
	// std::cout << "Default constructor called" << std::endl;
}

RPN::RPN(const RPN &other)
{
	// std::cout << "Copy constructor called" << std::endl;
	this->_stack = other._stack;
}

RPN &RPN::operator=(const RPN &other)
{
	// std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		this->_stack = other._stack;
	return (*this);
}

RPN::~RPN()
{
	// std::cout << "Destructor called" << std::endl;
}

const char *RPN::InvalidTokenException::what() const throw()
{
	return ("Invalid token.");
}

const char *RPN::InvalidNumberException::what() const throw()
{
	return ("Input numbers must be less than 10.");
}

const char *RPN::InvalidExpressionException::what() const throw()
{
	return ("Invalid expression.");
}

const char *RPN::NeedMoreOperandsException::what() const throw()
{
	return ("Need more operands.");
}

const char *RPN::ZeroDivisionException::what() const throw()
{
	return ("Division by zero.");
}

const char *RPN::OverflowException::what() const throw()
{
	return ("Integer overflow.");
}

bool RPN::isSpace(char c)
{
	return (c == ' ' || c == '\t');
}

bool RPN::checkNumber(const std::string &token)
{
	size_t i;

	if (token.empty())
		return (false);
	i = 0;
	while (i < token.size())
	{
		if (token[i] < '0' || token[i] > '9')
			return (false);
		i++;
	}
	return (true);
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
	size_t i;
	int nbr;

	if (!this->checkNumber(token))
		throw InvalidTokenException();
	i = 0;
	while (i < token.size() && token[i] == '0')
		i++;
	if (i == token.size())
		return (0);
	if (token.size() - i > 1)
		throw InvalidNumberException();
	nbr = token[i] - '0';
	return (nbr);
}

void RPN::clearStack()
{
	while (!this->_stack.empty())
		this->_stack.pop();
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

void RPN::validateExpression(const std::string &expr)
{
	std::string token;
	size_t		i;
	size_t		count;

	i = 0;
	count = 0;
	while (i < expr.size())
	{
		token.clear();
		while (i < expr.size() && this->isSpace(expr[i]))
			i++;
		while (i < expr.size() && !this->isSpace(expr[i]))
		{
			token += expr[i];
			i++;
		}
		if (token.empty())
			continue ;
		if (this->checkNumber(token))
		{
			this->convertToInt(token);
			count++;
		}
		else if (this->checkOperator(token))
		{
			if (count < 2)
				throw NeedMoreOperandsException();
			count--;
		}
		else
			throw InvalidTokenException();
	}
	if (count != 1)
		throw InvalidExpressionException();
}

int RPN::doOperation(int left, int right, char op)
{
	long res;

	switch (op)
	{
		case '+':
			res = static_cast<long>(left) + right;
			break ;
		case '-':
			res = static_cast<long>(left) - right;
			break ;
		case '*':
			res = static_cast<long>(left) * right;
			break ;
		case '/':
			if (right == 0)
				throw ZeroDivisionException();
			res = static_cast<long>(left) / right;
			break ;
		default:
			throw InvalidTokenException();
	}
	if (res > std::numeric_limits<int>::max() || res < std::numeric_limits<int>::min())
		throw OverflowException();
	return (static_cast<int>(res));
}

void RPN::processOperator(char op)
{
	int left;
	int right;
	int res;

	if (this->_stack.size() < 2)
		throw NeedMoreOperandsException();
	right = this->_stack.top();
	this->_stack.pop();
	left = this->_stack.top();
	this->_stack.pop();
	res = this->doOperation(left, right, op);
	this->_stack.push(res);
}

int RPN::processExpression(const std::string &expr)
{
	std::string token;
	size_t 		i;
	int 		nbr;
	int 		res;

	this->clearStack();
	this->validateExpression(expr);
	i = 0;
	while (i < expr.size())
	{
		token.clear();
		while (i < expr.size() && this->isSpace(expr[i]))
			i++;
		while (i < expr.size() && !this->isSpace(expr[i]))
		{
			token += expr[i];
			i++;
		}
		if (token.empty())
			continue ;
		if (this->checkNumber(token))
		{
			nbr = this->convertToInt(token);
			this->_stack.push(nbr);
		}
		else
			this->processOperator(token[0]);
	}
	res = this->_stack.top();
	this->_stack.pop();
	return (res);
}
