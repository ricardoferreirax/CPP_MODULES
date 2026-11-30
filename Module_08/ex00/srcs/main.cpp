/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:15:15 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/30 13:50:30 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/easyfind.hpp"
#include <list>
#include <vector>
#include <iostream>

// goal of this exercise is to learn how to use STL (Standard Template Library) containers, 
// iterators and  algorithms with function templates. STL provides generic data structures 
// and algorithms that allow us to store, access, manipulate and process data w/out having 
// to implement these structures and operations from beginning.
// easyfind function searches for first occurrence of an int in a container using std::find.
// if value is found ->it returns an iterator pointing to that element, otherwise ->it throws an exception.
// the function works with different STL containers, such as vectors, lists and deques, 
// w/out having separate implementation for each.

int	main(void)
{
	std::vector<int> 		   nbrs;
	std::vector<int>::iterator it;
	std::list<int> 			   lst;
	std::list<int>::iterator   lst_it;
	
	nbrs.push_back(10);
	nbrs.push_back(20);
	nbrs.push_back(30);
	nbrs.push_back(20);
	std::cout << "vector: ";
	for (it = nbrs.begin(); it != nbrs.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;
	std::cout << "vector size: " << nbrs.size() << std::endl << std::endl;
	lst.push_back(15);
	lst.push_back(25);
	lst.push_back(35);
	lst.push_back(15);
	std::cout << "list: ";
	for (lst_it = lst.begin(); lst_it != lst.end(); lst_it++)
		std::cout << *lst_it << " ";
	std::cout << std::endl;
	std::cout << "list size: " << lst.size() << std::endl << std::endl;
	try
	{
		it = easyfind(nbrs, 20); // returns iterator pointing to that element
		std::cout << "found " << *it << " in vector at index " << (it - nbrs.begin()) << std::endl;
		lst_it = easyfind(lst, 15);
		std::cout << "found " << *lst_it << " in list " << std::endl;
		lst_it = easyfind(lst, 45);
		std::cout << "found " << *lst_it << " in list " << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
		std::cout << std::endl;
	}
	try
	{
		lst_it = easyfind(lst, 35);
		std::cout << "found " << *lst_it << " in list " << std::endl;
		it = easyfind(nbrs, 100);
		std::cout << "found " << *it << " in vector " << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
		std::cout << std::endl;
	}
	std::vector<int> empty_vector;
	
	std::cout << "empty vector size: " << empty_vector.size() << std::endl;
	try
	{
		it = easyfind(empty_vector, 10);
		std::cout << "found " << *it << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	return (0);
}


// container is an object that stores and manages a collection of elements ->can be ints, chars, strings...
// different containers organize their elements in different ways and provide different methods to access, insert and rmv them.
// in this exercise, containers are used to store ints in which we want to search for a specific value.

// an iterator is an object that represents a position within a container and allows us to access and traverse its
// elements w/out knowing how container organizes its data internally.
// iterators behave similarly to pointers, but arent necessarily pointers ->they can be dereferenced (*it) to 
// access current element and incremented (++it) to move to next element.
// begin() returns an iterator to first element  | end() returns an iterator to position past last element.
// in this exercise, iterators are used to define the search range, traverse container and identify position of matching element.

// an algorithm is a sequence of instructions designed to perform a specific operation, such as searching, sorting or counting elements.
// STL algorithms operate on ranges of elements defined by iterators ->this allows same algorithm to work with different containers.
// in this exercise, easyfind() searches for first occurrence of an int in a container using std::find within range [begin(), end()[.
// it returns an iterator pointing to matching element or throw and exception if not found.

// function templates allow us to write a generic function that works with different data types w/out duplicating implementation.
// T represents container type and is deduced at compile time.
// in this exercise, template param T represents container type ->this allows easyfind() to work with vectors, lists and deques,
// using same implementation for all compatible containers.

// containers store and organize elements. | iterators provide access to those elements and define a range | algorithms process elements within that range.
// templates allow these operations to work with different container types.

// T &container -> passes container by reference, avoiding a copy of entire container and allowing access to original elements.
// int value -> represents int to search for and is passed by value.

// typename T::iterator -> represents iterator type of container T.
// function returns an iterator instead of value itself ->allowing access to element and its position within container.

// vector is a dynamic array that stores elements in contiguous memory, meaning that elements are stored in consecutive memory addresses.
// a vector can grow or shrink dynamically during program execution ->it manages its memory allocation.
// push_back() inserts an element at the end of vector.

// list is a double linked list composed of individual nodes ->each node stores an element and links to previous and next nodes,
// list elements are not necessarily stored in contiguous memory, since nodes can be allocated independently.
// lists do not support direct access by index ->accessing a specific element requires traversing list.
// push_back() inserts an element at end of list.

// deque (double-ended queue) is a dynamic sequence container that stores elements in multiple blocks of memory.
// its elements are not guaranteed to be contiguous.
// like a vector ->it supports direct access by index.
// like a list->it supports efficient insertion and removal at both ends.
// push_back() inserts an element at the end of the deque.
// pop_back() removes last element | pop_front() removes first element.

// an empty container has size() == 0 and begin() == end().
// std::find performs no element comparisons when range is empty ->it immediately returns end(), causing easyfind to throw an exception.
