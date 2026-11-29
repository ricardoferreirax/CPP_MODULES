/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MutantStack.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 12:56:33 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/29 13:01:49 by rmedeiro         ###   ########.fr       */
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
		~MutantStack()
		{
			std::cout << "Destructor called" << std::endl;
		}
};

#endif
