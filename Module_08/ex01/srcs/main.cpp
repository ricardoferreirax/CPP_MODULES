/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:20:57 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/30 14:38:14 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/Span.hpp"
#include <climits>
#include <ctime>
#include <exception>
#include <list>

// goal of this exercise is to develop a class called Span that can store a maximum of 
// N ints and calculate the shortest and longest distances between any two stored nbrs.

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
	try
	{
		Span sp(10000);
		std::vector<int> nbrs;
		
		for (int i = 0; i < 10000; i++)
			nbrs.push_back(rand() % 10000);
		sp.addNumbers(nbrs.begin(), nbrs.end());
		// std::cout << "nbrs: ";
		// sp.printNumbers();
		std::cout << "shortest span: " << sp.shortestSpan() << std::endl;
		std::cout << "longest span: " << sp.longestSpan() << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	std::cout << std::endl;
	try
	{
		Span original(5);
		
		original.addNumber(10);
		original.addNumber(20);
		Span copy(original);
		copy.addNumber(30);
		std::cout << "original: ";
		original.printNumbers();
		std::cout << "copy: ";
		copy.printNumbers();
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	std::cout << std::endl;
	try
	{
		Span sp(5);
		std::list<int> nbrs;
		
		nbrs.push_back(6);
		nbrs.push_back(3);
		nbrs.push_back(17);
		nbrs.push_back(9);
		nbrs.push_back(11);
		sp.addNumbers(nbrs.begin(), nbrs.end());
		std::cout << "nbrs: ";
		sp.printNumbers();
		std::cout << "shortest span: " << sp.shortestSpan() << std::endl;
		std::cout << "longest span: " << sp.longestSpan() << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
	return (0);
}

// span represents the numerical distance between two values.
// distance between 3 and 17   -> 17 - 3 = 14.
// distance between -5 and 10  -> 10 - (-5) = 15.
// distance between 5 and 5    -> 5 - 5 = 0.

// longest span is the largest possible distance between any two nbrs stored in container.
// it can be calculated by finding the smallest and largest elements and subtracting minimum 
// value from the maximum value.
// longest span = maximum value - minimum value.

// shortest span is the smallest possible distance between any two nbrs stored in container.
// instead of comparing every possible pair of nbrs, elements are sorted in ascending order using std::sort.
// after sorting, only consecutive elements need to be compared.
// the smallest difference between consecutive elements represents the shortest span of entire container.
// if duplicate values exist->the shortest possible span is zero.

// Span class stores a maximum nbr of elements defined by N.
// vector itself can grow dynamically, but class prevents nbr of stored elements from exceeding N.
// addNumber() inserts a single int | addNumbers() inserts multiple ints using a range of iterators.
// an exception is thrown if an insertion would exceed the capacity.
// an exception is also thrown when calculating a span with fewer than two stored nbrs.
