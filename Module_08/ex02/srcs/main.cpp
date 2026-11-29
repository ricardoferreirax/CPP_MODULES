/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:02:23 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/29 22:51:08 by rmedeiro         ###   ########.fr       */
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
