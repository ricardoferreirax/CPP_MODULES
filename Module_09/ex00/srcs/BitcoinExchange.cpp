/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:53:19 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/01 17:29:39 by rmedeiro         ###   ########.fr       */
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

std::string BitcoinExchange::removeSpaces(const std::string &str)
{
	size_t	start;
	size_t	end;
	size_t	len;

	if (str.empty())
		return ("");
	start = 0;
	end = str.size() - 1;
	while (start < str.size() && (str[start] == ' ' || str[start] == '\t'))
		start++;
	if (start == str.size())
		return ("");
	while (end > start && (str[end] == ' ' || str[end] == '\t'))
		end--;
	len = end - start + 1;
	return (str.substr(start, len));
}

int BitcoinExchange::stringToInt(const std::string &str)
{
	size_t i;
	int    res;

	i = 0;
	res = 0;
	while (i < str.size())
	{
		res = res * 10 + (str[i] - '0');
		i++;
	}
	return (res);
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

bool BitcoinExchange::isLeapYear(int year)
{
	if (year % 400 == 0)
		return (true);
	if (year % 100 == 0)
		return (false);
	if (year % 4 == 0)
		return (true);
	return (false);
}

bool BitcoinExchange::checkDate(const std::string &date)
{
	int year;
	int month;
	int day;
	int maxDays;

	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return (false);
	for (size_t i = 0; i < date.size(); i++)
	{
		if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9'))
			return (false);
	}
	year = this->stringToInt(date.substr(0, 4));
	month = this->stringToInt(date.substr(5, 2));
	day = this->stringToInt(date.substr(8, 2));
	if (year < 1 || month < 1 || month > 12 || day < 1)
		return (false);
	maxDays = 31;
	if (month == 4 || month == 6 || month == 9 || month == 11)
		maxDays = 30;
	else if (month == 2)
		maxDays = 28 + this->isLeapYear(year);
	if (day > maxDays)
		return (false);
	return (true);
}

void BitcoinExchange::importDb(const std::string &filename)
{
	std::ifstream file;
	std::string   line;
	std::string   date;
	double	      price;
	size_t	      pos;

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

void BitcoinExchange::processExchangeFile(const std::string &filename)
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
		date = this->removeSpaces(date);
		value = this->removeSpaces(value);
		if (!this->checkDate(date) || value.empty())
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue ;
		}
		std::cout << "Date: " << date << " | Value: " << value << std::endl;
	}
	file.close();
}
