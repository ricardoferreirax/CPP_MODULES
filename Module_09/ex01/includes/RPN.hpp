/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:08:03 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 20:55:30 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

#include <exception>
#include <iostream>
#include <limits>
#include <list>
#include <stack>
#include <string>

class RPN
{
	private:
		std::stack<long, std::list<long> > _stack;
	
		bool 	isSpace(char c);
		bool 	checkNumber(const std::string &token);
		bool 	checkOperator(const std::string &token);
		int 	convertToInt(const std::string &token);
		long 	doOperation(long left, long right, char op);
		void 	clearStack();

	public:
		RPN();
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN();

		long 	processExpression(const std::string &expr);
		void 	printStack();

		class InvalidTokenException : public std::exception
		{
			public:
				const char *what() const throw();
		};
		class InvalidNumberException : public std::exception
		{
			public:
				const char *what() const throw();
		};
		class InvalidExpressionException : public std::exception
		{
			public:
				const char *what() const throw();
		};
		class NeedMoreOperandsException : public std::exception
		{
			public:
				const char *what() const throw();
		};
		class ZeroDivisionException : public std::exception
		{
			public:
				const char *what() const throw();
		};
	
		class OverflowException : public std::exception
		{
			public:
			const char *what() const throw();
		};
};

#endif
