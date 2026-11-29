/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:02:23 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/29 18:20:44 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/MutantStack.hpp"
#include <list>
#include <string>
#include <vector>

int	main(void)
{
	MutantStack<int> mstack;
	mstack.push(5);
	mstack.push(17);
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	// [...]
	mstack.push(0);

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

	MutantStack<int> original;
	original.push(10);
	original.push(20);
	original.push(30);
	MutantStack<int> copy(original);
	std::cout << "original size: " << original.size() << std::endl;
	std::cout << "copy size: " << copy.size() << std::endl;
	std::cout << "original top: " << original.top() << std::endl;
	std::cout << "copy top: " << copy.top() << std::endl;
	copy.push(40);
	std::cout << "original top: " << original.top() << std::endl;
	std::cout << "copy top: " << copy.top() << std::endl;
	std::cout << std::endl;

	MutantStack<int> dstack;
	MutantStack<int>::iterator dit;
	dstack.push(10);
	dstack.push(20);
	dstack.push(30);
	dstack.push(40);
	for (dit = dstack.begin(); dit != dstack.end(); dit++)
		std::cout << *dit << std::endl;
	std::cout << "size: " << dstack.size() << std::endl;
	std::cout << "top: " << dstack.top() << std::endl;
	std::cout << std::endl;

	MutantStack<int, std::list<int> > lstack;
	MutantStack<int, std::list<int> >::iterator lit;
	lstack.push(10);
	lstack.push(20);
	lstack.push(30);
	lstack.push(40);
	for (lit = lstack.begin(); lit != lstack.end(); lit++)
		std::cout << *lit << std::endl;
	std::cout << "size: " << lstack.size() << std::endl;
	std::cout << "top: " << lstack.top() << std::endl;
	std::cout << std::endl;
	return (0);
}
