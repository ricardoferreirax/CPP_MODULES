/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:20:57 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/28 20:54:57 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/Span.hpp"
#include <exception>
#include <iostream>
#include <climits>

int	main(void)
{
	try
	{
		Span sp(5);
		sp.addNumber(6);
		sp.addNumber(3);
		sp.addNumber(17);
		sp.addNumber(9);
		sp.addNumber(11);
		std::cout << "nbrs: ";
		sp.printNumbers();
		std::cout << "longest span: " << sp.longestSpan() << std::endl;
		sp.addNumber(40);
	}
	catch (const std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
	std::cout << std::endl;
	try
	{
		Span sp(3);
		sp.addNumber(6);
		sp.addNumber(6);
		sp.addNumber(6);
		std::cout << "nbrs: ";
		sp.printNumbers();
		std::cout << "longest span: " << sp.longestSpan() << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl << std::endl;
	}
	try
	{
		std::cout << std::endl;
		Span sp(2);
		sp.addNumber(INT_MIN);
		sp.addNumber(INT_MAX);
		std::cout << "nbrs: ";
		sp.printNumbers();
		std::cout << "longest span: " << sp.longestSpan() << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
	return (0);
}
