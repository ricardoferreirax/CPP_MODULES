/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:08:03 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/01 21:48:44 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <stack>
#include <string>
#include <exception>
#include <cstddef>

class	RPN
{
	private:
		std::stack<int> _stack;
		
		bool 		isSpace(char c);
		bool 		checkNumber(const std::string &token);
		bool 		checkOperator(const std::string &token);
		int 		convertToInt(const std::string &str);
		std::string extractToken(const std::string &expression, size_t &pos);

	public:
		RPN();
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN();

		class EmptyStackException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class InvalidTokenException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		void pushNumber(int nbr);
		int  popNumber();
		void printStack();
		void processExpression(const std::string &expression);
};

#endif
