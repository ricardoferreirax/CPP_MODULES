/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:08:03 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/02 00:07:22 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <stack>
#include <string>
#include <exception>
#include <cstddef>
#include <limits>

class	RPN
{
	private:
		std::stack<int> _stack;
		
		bool 		isSpace(char c);
		bool 		checkNumber(const std::string &token);
		bool 		checkOperator(const std::string &token);
		int 		convertToInt(const std::string &str);
		void 		clearStack();
		void 		validateExpression(const std::string &expr);
		void 		processOperator(char op);
		int 		doOperation(int left, int right, char op);

	public:
		RPN();
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN();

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

		void printStack();
		int	 processExpression(const std::string &expr);
};

#endif
