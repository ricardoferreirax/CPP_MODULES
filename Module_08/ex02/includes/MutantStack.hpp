/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MutantStack.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 12:56:33 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/29 22:51:00 by rmedeiro         ###   ########.fr       */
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
		typedef typename Container::const_iterator const_iterator;
		const_iterator begin() const
		{
			return (this->c.begin());
		}
		const_iterator end() const
		{
			return (this->c.end());
		}
		typedef typename Container::reverse_iterator reverse_iterator;
		reverse_iterator rbegin()
		{
			return (this->c.rbegin());
		}
		reverse_iterator rend()
		{
			return (this->c.rend());
		}
		void printNumbers() const
		{
			for (const_iterator it = this->begin(); it != this->end(); it++)
				std::cout << *it << " ";
			std::cout << std::endl;
		}
};

#endif
