/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MutantStack.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 12:56:33 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/29 13:17:39 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MUTANTSTACK_HPP
#define MUTANTSTACK_HPP

#include <iostream>
#include <stack>

template <typename T> 
class MutantStack : public std::stack<T>
{
	public:
		MutantStack()
		{
			std::cout << "Default constructor called" << std::endl;
		}
		MutantStack(const MutantStack &other) : std::stack<T>(other)
		{
			std::cout << "Copy constructor called" << std::endl;
		}
		MutantStack &operator=(const MutantStack &other)
		{
			std::cout << "Copy assignment operator called" << std::endl;
			if (this != &other)
				std::stack<T>::operator=(other);
			return (*this);
		}
		~MutantStack()
		{
			std::cout << "Destructor called" << std::endl;
		}
};

#endif
