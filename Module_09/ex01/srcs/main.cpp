/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:07:11 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/01 21:40:51 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/RPN.hpp"

int	main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	try
	{
		RPN rpn;

		rpn.processExpression(av[1]);
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return (1);
	}
	// try
	// {
	// 	RPN rpn;
	// 	int nbr;
		
	// 	std::cout << std::endl;
	// 	std::cout << "empty stack: " << std::endl;
	// 	rpn.printStack();
	// 	rpn.pushNumber(3);
	// 	rpn.pushNumber(5);
	// 	rpn.pushNumber(7);
	// 	std::cout << std::endl;
	// 	rpn.printStack();
	// 	nbr = rpn.popNumber();
	// 	std::cout << "removed: " << nbr << std::endl;
	// 	rpn.printStack();
	// 	std::cout << std::endl;
		
	// 	RPN empty;
	// 	std::cout << std::endl;
	// 	empty.popNumber();
	// }
	// catch (const std::exception &e)
	// {
	// 	std::cerr << "Error: " << e.what() << std::endl;
	// 	return (1);
	// }
	return (0);
}
