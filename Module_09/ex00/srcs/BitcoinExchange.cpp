/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:53:19 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/30 21:14:01 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/BitcoinExchange.hpp"
#include <fstream>
#include <stdexcept>

BitcoinExchange::BitcoinExchange()
{
	std::cout << "Default constructor called" << std::endl;
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
	std::cout << "Copy constructor called" << std::endl;
	this->_db = other._db;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		this->_db = other._db;
	return (*this);
}

BitcoinExchange::~BitcoinExchange()
{
	std::cout << "Destructor called" << std::endl;
}

void BitcoinExchange::loadDb(const std::string &filename)
{
	std::ifstream file;
	std::string line;

	file.open(filename.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");
	std::cout << "Db opened without problem" << std::endl;
	std::getline(file, line); // skip header line
	while (std::getline(file, line))
    {
        std::cout << line << std::endl;
    }
	file.close();
}
