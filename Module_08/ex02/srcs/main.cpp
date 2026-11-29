/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:02:23 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/29 13:06:46 by rmedeiro         ###   ########.fr       */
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
	return (0);
}
