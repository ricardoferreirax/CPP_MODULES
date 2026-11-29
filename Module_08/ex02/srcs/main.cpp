/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:02:23 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/29 13:17:56 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/MutantStack.hpp"

int	main(void)
{
	MutantStack<int> mstack;
	
	std::cout << std::boolalpha;
	std::cout << "empty: " << mstack.empty() << std::endl;
	std::cout << "size before push: " << mstack.size() << std::endl;
	mstack.push(5);
	mstack.push(17);
	mstack.push(30);
	std::cout << "size after push: " << mstack.size() << std::endl;
	std::cout << "top: " << mstack.top() << std::endl;
	mstack.pop();
	std::cout << "size after pop: " << mstack.size() << std::endl;
	std::cout << "top: " << mstack.top() << std::endl;
	std::cout << "empty: " << mstack.empty() << std::endl;
	std::cout << std::endl;
	
	MutantStack<std::string> sstack;
	
	sstack.push("Hello");
	sstack.push("World");
	sstack.push("42 Lisboa");
	std::cout << "size after push: " << sstack.size() << std::endl;
	std::cout << "top: " << sstack.top() << std::endl;
	sstack.pop();
	std::cout << "size after pop: " << sstack.size() << std::endl;
	std::cout << "top: " << sstack.top() << std::endl;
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
	std::cout << "copy top: " << copy.top() << std::endl << std::endl;
	return (0);
}
