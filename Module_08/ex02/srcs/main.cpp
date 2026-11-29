/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:02:23 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/29 18:51:34 by rmedeiro         ###   ########.fr       */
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

	std::list<int> lst;
	lst.push_back(5);
	lst.push_back(17);
	std::cout << "list: ";
	for (std::list<int>::iterator it = lst.begin(); it != lst.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;
	std::cout << "top: " << lst.back() << std::endl;
	lst.pop_back();
	std::cout << "list: ";
	for (std::list<int>::iterator it = lst.begin(); it != lst.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;
	std::cout << "size: " << lst.size() << std::endl;
	lst.push_back(3);
	lst.push_back(5);
	lst.push_back(737);
	lst.push_back(0);
	std::cout << "list: ";
	for (std::list<int>::iterator it = lst.begin(); it != lst.end(); it++)
		std::cout << *it << " ";
	std::cout << std::endl;
	std::list<int>::iterator list_it = lst.begin();
	std::list<int>::iterator list_ite = lst.end();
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
	
	MutantStack<int> dstack;
	dstack.push(10);
	dstack.push(20);
	dstack.push(30);
	dstack.push(40);
	std::cout << "dstack: ";
	dstack.printNumbers();
	std::cout << "size: " << dstack.size() << std::endl;
	std::cout << "top: " << dstack.top() << std::endl;
	std::cout << std::endl;
	
	return (0);
}
