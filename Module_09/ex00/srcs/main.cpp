/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:54:03 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 18:34:40 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/BitcoinExchange.hpp"

/* goal is to calculate value of bitcoin on a given date using a history exchange 
rate database. program loads database into a std::map, where each key represents 
a date and each value represents its exchange rate. it reads input file line 
by line, validates date and ensures that amount is between 0 and 1000.
to retrieve exchange rate, upper_bound() finds first date greater than requested 
date ->decrementing iterator we obtain exact date or closest previous date available 
in the database. final result is calculated by multiplying amount by corresponding 
exchange rate. */

int	main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cerr << "Error: could not open file." << std::endl;
		return (1);
	}
	try
	{
		BitcoinExchange btc;
		
		btc.loadExchangeData("data.csv");
		btc.processExchangeFile(av[1]);
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return (1);
	}
	return (0);
}
