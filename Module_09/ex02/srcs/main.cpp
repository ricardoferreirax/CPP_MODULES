/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:53:13 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/02 02:58:58 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/PmergeMe.hpp"
#include <iostream>

int	main(int ac, char **av)
{
	PmergeMe	pmerge;
	int			i;

	if (ac < 2)
	{
		std::cerr << "Error: No numbers provided." << std::endl;
		return (1);
	}
	try
	{
		i = 1;
		while (i < ac)
		{
			pmerge.addNumber(av[i]);
			i++;
		}
		pmerge.print_nbrs(0);
		pmerge.ford_johnson_sort(1);
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return (1);
	}
	return (0);
}
