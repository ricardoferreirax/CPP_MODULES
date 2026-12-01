/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:07:11 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/01 21:51:43 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/RPN.hpp"

int	main(int ac, char **av)
{
	RPN	rpn;
	std::cout << std::endl;
	
	if (ac != 2)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	try
	{
		rpn.processExpression(av[1]);
		std::cout << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return (1);
	}
	return (0);
}

// int	main(int ac, char **av)
// {
// 	try
// 	{
// 		RPN rpn;
// 		int nbr;
// 		std::cout << std::endl;
// 		std::cout << "empty stack: " << std::endl;
// 		rpn.printStack();
// 		rpn.pushNumber(3);
// 		rpn.pushNumber(5);
// 		rpn.pushNumber(7);
// 		std::cout << std::endl;
// 		rpn.printStack();
// 		nbr = rpn.popNumber();
// 		std::cout << "removed: " << nbr << std::endl;
// 		rpn.printStack();
// 		std::cout << std::endl;
// 		RPN empty;
// 		std::cout << std::endl;
// 		empty.popNumber();
// 	}
// 	catch (const std::exception &e)
// 	{
// 		std::cerr << "Error: " << e.what() << std::endl;
// 		return (1);
// 	}
// 	return (0);
// }
