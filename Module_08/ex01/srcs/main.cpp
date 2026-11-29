/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:20:57 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/29 12:52:02 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/Span.hpp"
#include <climits>
#include <ctime>
#include <exception>
#include <list>

int	main(void)
{
	// std::srand(std::time(NULL));
	try
	{
		Span sp(5);
		
		sp.addNumber(6);
		sp.addNumber(3);
		sp.addNumber(17);
		sp.addNumber(9);
		sp.addNumber(11);
		// std::cout << "nbrs: ";
		// sp.printNumbers();
		std::cout << "shortest span: " << sp.shortestSpan() << std::endl;
		std::cout << "longest span: " << sp.longestSpan() << std::endl;
		// sp.addNumber(40);
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	std::cout << std::endl;
	// try
	// {
	// 	Span sp(10000);
	// 	std::vector<int> nbrs;
		
	// 	for (int i = 0; i < 10000; i++)
	// 		nbrs.push_back(rand() % 10000);
	// 	sp.addNumbers(nbrs.begin(), nbrs.end());
	// 	// std::cout << "nbrs: ";
	// 	// sp.printNumbers();
	// 	std::cout << "shortest span: " << sp.shortestSpan() << std::endl;
	// 	std::cout << "longest span: " << sp.longestSpan() << std::endl;
	// }
	// catch (const std::exception &e)
	// {
	// 	std::cout << e.what() << std::endl;
	// }
	// std::cout << std::endl;
	// try
	// {
	// 	Span original(5);
		
	// 	original.addNumber(10);
	// 	original.addNumber(20);
	// 	Span copy(original);
	// 	copy.addNumber(30);
	// 	std::cout << "original: ";
	// 	original.printNumbers();
	// 	std::cout << "copy: ";
	// 	copy.printNumbers();
	// }
	// catch (const std::exception &e)
	// {
	// 	std::cout << e.what() << std::endl;
	// }
	// std::cout << std::endl;
	// try
	// {
	// 	Span sp(5);
	// 	std::list<int> nbrs;
		
	// 	nbrs.push_back(6);
	// 	nbrs.push_back(3);
	// 	nbrs.push_back(17);
	// 	nbrs.push_back(9);
	// 	nbrs.push_back(11);
	// 	sp.addNumbers(nbrs.begin(), nbrs.end());
	// 	std::cout << "nbrs: ";
	// 	sp.printNumbers();
	// 	std::cout << "shortest span: " << sp.shortestSpan() << std::endl;
	// 	std::cout << "longest span: " << sp.longestSpan() << std::endl;
	// }
	// catch (const std::exception &e)
	// {
	// 	std::cout << "Error: " << e.what() << std::endl;
	// }
	return (0);
}
