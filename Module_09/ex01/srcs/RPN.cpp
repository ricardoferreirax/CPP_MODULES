/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:09:35 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 20:55:02 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/RPN.hpp"

RPN::RPN()
{
}

RPN::RPN(const RPN &other)
{
	this->_stack = other._stack;
}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		this->_stack = other._stack;
	return (*this);
}

RPN::~RPN()
{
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
	size_t	i;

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
	char	op;

	if (token.size() != 1)
		return (false);
	op = token[0];
	return (op == '+' || op == '-' || op == '*' || op == '/');
}

int RPN::convertToInt(const std::string &token)
{
	size_t	i;

	i = 0;
	while (i < token.size() && token[i] == '0')
		i++;
	if (i == token.size())
		return (0);
	if (token.size() - i > 1)
		throw InvalidNumberException();
	return (token[i] - '0');
}

void RPN::clearStack()
{
	while (!this->_stack.empty())
		this->_stack.pop();
}

void RPN::printStack()
{
	std::stack<long, std::list<long> > tmp;
	
	tmp = this->_stack;
	std::cout << "Stack size: " << tmp.size() << std::endl;
	std::cout << "Stack (top -> bottom): ";
	while (!tmp.empty())
	{
		std::cout << tmp.top() << " ";
		tmp.pop();
	}
	std::cout << std::endl;
}

long RPN::doOperation(long left, long right, char op)
{
	long	max;
	long	min;

	max = std::numeric_limits<long>::max();
	min = std::numeric_limits<long>::min();
	switch (op)
	{
		case '+':
			if ((right > 0 && left > max - right) || (right < 0 && left < min
					- right))
				throw OverflowException();
			return (left + right);
		case '-':
			if ((right > 0 && left < min + right) || (right < 0 && left > max
					+ right))
				throw OverflowException();
			return (left - right);
		case '*':
			if (left > 0)
			{
				if ((right > 0 && left > max / right) || (right < 0 && right < min
						/ left))
					throw OverflowException();
			}
			else if (left < 0)
			{
				if ((right > 0 && left < min / right) || (right < 0 && left < max
						/ right))
					throw OverflowException();
			}
			return (left * right);
		case '/':
			if (right == 0)
				throw ZeroDivisionException();
			if (left == min && right == -1)
				throw OverflowException();
			return (left / right);
		default:
			throw InvalidTokenException();
	}
}

long RPN::processExpression(const std::string &expr)
{
	size_t	i;
	long	left;
	long	right;
	long	res;

	std::string token;
	this->clearStack();
	i = 0;
	while (i < expr.size())
	{
		token.clear();
		while (i < expr.size() && this->isSpace(expr[i]))
			i++;
		while (i < expr.size() && !this->isSpace(expr[i]))
			token += expr[i++];
		if (token.empty())
			continue ;
		if (this->checkNumber(token))
			this->_stack.push(this->convertToInt(token));
		else if (this->checkOperator(token))
		{
			if (this->_stack.size() < 2)
				throw NeedMoreOperandsException();
			right = this->_stack.top();
			this->_stack.pop();
			left = this->_stack.top();
			this->_stack.pop();
			this->_stack.push(this->doOperation(left, right, token[0]));
		}
		else
			throw InvalidTokenException();
	}
	if (this->_stack.size() != 1)
		throw InvalidExpressionException();
	res = this->_stack.top();
	this->_stack.pop();
	return (res);
}
