/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:07:11 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 20:50:02 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/RPN.hpp"

/*
goal is to evaluate math expressions written in RPN, unlike normal notation,
std::stack was chosen because it follows LIFO principle making it suitable for
storing operands and retrieving them in correct order.
expression is processed from left to right: if token is a nbr, it is pushed onto
stack, if is an operator, two operands are popped from stack. the operation is
performed and its result is pushed back onto stack. at end stack must contain exactly
one element, representing final result.
*/

int	main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	try
	{
		RPN	rpn;
		
		std::cout << rpn.processExpression(av[1]) << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return (1);
	}
	return (0);
}
