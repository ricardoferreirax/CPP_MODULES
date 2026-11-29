/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MutantStack.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 12:56:33 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/29 18:34:57 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MUTANTSTACK_HPP
#define MUTANTSTACK_HPP

#include <deque>
#include <iostream>
#include <stack>

template <typename T, typename Container = std::deque<T> > 
class MutantStack : public std::stack<T, Container>
{
	public:
		MutantStack()
		{
			std::cout << "Default constructor called" << std::endl;
		}
		MutantStack(const MutantStack &other) : std::stack<T, Container>(other)
		{
			std::cout << "Copy constructor called" << std::endl;
		}
		MutantStack &operator=(const MutantStack &other)
		{
			std::cout << "Copy assignment operator called" << std::endl;
			if (this != &other)
				std::stack<T, Container>::operator=(other);
			return (*this);
		}
		~MutantStack()
		{
			std::cout << "Destructor called" << std::endl;
		}
		typedef typename Container::iterator iterator;
		iterator begin()
		{
			return (this->c.begin());
		}
		iterator end()
		{
			return (this->c.end());
		}
		void printNumbers()
		{
			for (iterator it = this->begin(); it != this->end(); it++)
				std::cout << *it << " ";
			std::cout << std::endl;
		}
};

#endif
