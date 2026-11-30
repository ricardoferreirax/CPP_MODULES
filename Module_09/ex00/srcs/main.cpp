/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:54:03 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/30 20:58:46 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/BitcoinExchange.hpp"

int	main(void)
{
	std::map<std::string, double> db;
	std::map<std::string, double>::iterator it;
	
	db["2011-01-06"] = 0.32;
	db["2012-01-11"] = 7.1;
	db["2011-01-03"] = 0.3;
	db["2011-01-04"] = 0.3;
	std::cout << "Database size: " << db.size() << std::endl;
	for (it = db.begin(); it != db.end(); ++it)
	{
		std::cout << "  " << it->first << " => " << it->second << std::endl;
	}
	return (0);
}
