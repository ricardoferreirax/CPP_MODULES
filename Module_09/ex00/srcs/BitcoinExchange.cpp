/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:53:19 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/01 16:19:34 by rmedeiro         ###   ########.fr       */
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

const char *BitcoinExchange::CouldNotOpenFileException::what() const throw()
{
	return ("Could not open file.");
}

const char *BitcoinExchange::InvalidInputException::what() const throw()
{
	return ("Invalid input format.");
}

const char *BitcoinExchange::InvalidDbException::what() const throw()
{
	return ("Invalid database format.");
}

const char *BitcoinExchange::EmptyDbException::what() const throw()
{
	return ("Empty database.");
}

void BitcoinExchange::printDb()
{
	std::map<std::string, double>::iterator it;
	std::cout << "Db size: " << this->_db.size() << std::endl;
	for (it = this->_db.begin(); it != this->_db.end(); ++it)
	{
		std::cout << it->first << " => " << it->second << std::endl;
	}
}

double BitcoinExchange::stringToDouble(const std::string &str)
{
	size_t	i;
	double	value;
	double	divisor;

	i = 0;
	value = 0;
	divisor = 10;
	if (str.empty())
		throw InvalidDbException();
	while (i < str.size() && str[i] >= '0' && str[i] <= '9')
	{
		value = value * 10 + (str[i] - '0');
		i++;
	}
	if (i < str.size() && str[i] == '.')
	{
		i++;
		while (i < str.size() && str[i] >= '0' && str[i] <= '9')
		{
			value += (str[i] - '0') / divisor;
			divisor *= 10;
			i++;
		}
	}
	if (i != str.size() || str == ".")
		throw InvalidDbException();
	return (value);
}

void BitcoinExchange::loadDb(const std::string &filename)
{
	double	price;
	size_t	pos;

	std::ifstream file;
	std::string line;
	std::string date;
	file.open(filename.c_str());
	if (!file.is_open())
		throw CouldNotOpenFileException();
	std::getline(file, line);
	if (line.empty())
		throw InvalidDbException();
	while (std::getline(file, line))
	{
		pos = line.find(',');
		if (pos == std::string::npos)
			throw InvalidDbException();
		date = line.substr(0, pos);
		price = this->stringToDouble(line.substr(pos + 1));
		this->_db[date] = price;
	}
	file.close();
	if (this->_db.empty())
		throw EmptyDbException();
}

void BitcoinExchange::processInputFile(const std::string &filename)
{
	std::ifstream file;
	std::string   line;
	std::string   date;
	std::string   value;
	size_t 		  pos;

	file.open(filename.c_str());
	if (!file.is_open())
		throw CouldNotOpenFileException();
	if (!std::getline(file, line))
		throw InvalidInputException();
	if (line != "date | value")
		throw InvalidInputException();
	while (std::getline(file, line))
	{
		pos = line.find('|');
		if (pos == std::string::npos)
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue ;
		}
		date = line.substr(0, pos);
		value = line.substr(pos + 1);
		std::cout << "Date: [" << date << "]" << " | Value: [" << value << "]" << std::endl;
	}
	file.close();
}
