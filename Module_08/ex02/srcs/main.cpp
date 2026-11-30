/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:02:23 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/30 15:04:34 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/MutantStack.hpp"
#include <list>

int	main(void)
{
	MutantStack<int> mstack;
	
	mstack.push(5);
	mstack.push(17);
	std::cout << "mstack: ";
	mstack.printNumbers();
	std::cout << "top: " << mstack.top() << std::endl;
	mstack.pop();
	std::cout << "mstack: ";
	mstack.printNumbers();
	std::cout << "size: " << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	// [...]
	mstack.push(0);
	std::cout << "mstack: ";
	mstack.printNumbers();
	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);
	std::cout << std::endl;
	
	std::list<int> mlst;
	mlst.push_back(5);
	mlst.push_back(17);
	std::cout << "mlist: ";
	for (std::list<int>::iterator it = mlst.begin(); it != mlst.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;
	std::cout << "top: " << mlst.back() << std::endl;
	mlst.pop_back();
	std::cout << "mlist: ";
	for (std::list<int>::iterator it = mlst.begin(); it != mlst.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;
	std::cout << "size: " << mlst.size() << std::endl;
	mlst.push_back(3);
	mlst.push_back(5);
	mlst.push_back(737);
	mlst.push_back(0);
	std::cout << "mlist: ";
	for (std::list<int>::iterator it = mlst.begin(); it != mlst.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;
	std::list<int>::iterator list_it = mlst.begin();
	std::list<int>::iterator list_ite = mlst.end();
	++list_it;
	--list_it;
	while (list_it != list_ite)
	{
		std::cout << *list_it << std::endl;
		++list_it;
	}
	std::cout << std::endl;
	
	MutantStack<int> original;
	original.push(10);
	original.push(20);
	original.push(30);
	std::cout << "original: ";
	original.printNumbers();
	MutantStack<int> copy(original);
	std::cout << "copy: ";
	copy.printNumbers();
	std::cout << "original top: " << original.top() << std::endl;
	std::cout << "copy top: " << copy.top() << std::endl;
	copy.push(40);
	std::cout << "original top: " << original.top() << std::endl;
	std::cout << "copy top: " << copy.top() << std::endl;
	std::cout << std::endl;
	
	MutantStack<int> rstack;
	rstack.push(10);
	rstack.push(20);
	rstack.push(30);
	rstack.push(40);
	std::cout << "rstack: ";
	rstack.printNumbers();
	MutantStack<int>::reverse_iterator rit;
	std::cout << "reverse iterator: ";
	for (rit = rstack.rbegin(); rit != rstack.rend(); rit++)
		std::cout << *rit << " ";
	std::cout << std::endl << std::endl;
	return (0);
}


// purpose of MutantStack is to extend std::stack through inheritance, preserving all its 
// original member functions while adding iterator support to access and traverse the container.

// stack is a data structure that follows the Last In, First Out, meaning that last element inserted
// is the first element to be removed.
// elements are inserted and removed from same end of the stack, known as the top of stack.
//
// push() ->inserts an element at the top of stack.
// pop() ->removes element at the top of stack.
// top() ->returns a reference to the element at the top.
// size() ->returns the nbr of elements currently stored.
//
// std::stack doesnt provide begin(), end() or other iterator member functions.

// a container adapter is a class that uses an existing container internally and provides a 
// restricted interface to its elements.
// std::stack does not implement its own storage mechanism, instead, it stores its elements in an sequence container.
// default container of std::stack is std::deque ->other compatible containers, such as std::vector and std::list,
// can also be used.

// MutantStack publicly inherits from std::stack, allowing it to reuse all public member functions of base class.
// std::stack contains a protected member named c, which represents the container where elements are stored.
// since c is protected, derived classes can access it directly ->MutantStack uses this member to expose the container's
// iterators w/out implementing a new storage mechanism.

// class templates allow same class implementation to work with different data types and container types.
// T represents type of stored elements and Container represents type of container.
// if no container is specified, std::deque<T> is used by default.

// MutantStack provides three types of iterators:
// iterator -> allows traversal and modification of elements.
// const_iterator -> allows traversal but prevents element modification.
// reverse_iterator -> allows traversal in opposite direction.
//
// begin() ->returns an iterator to first element (bottom).
// end() ->returns an iterator past the last element.
// rbegin()-> returns a reverse iterator to last element (top).
// rend() ->returns the reverse iterator's exclusive end position.
