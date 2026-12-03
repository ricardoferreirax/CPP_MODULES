/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:53:19 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/03 18:29:14 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/BitcoinExchange.hpp"
#include <fstream>
#include <limits>

BitcoinExchange::BitcoinExchange()
{
	// std::cout << "Default constructor called" << std::endl;
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
	// std::cout << "Copy constructor called" << std::endl;
	this->_db = other._db;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	// std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		this->_db = other._db;
	return (*this);
}

BitcoinExchange::~BitcoinExchange()
{
	// std::cout << "Destructor called" << std::endl;
}

const char *BitcoinExchange::CouldNotOpenFileException::what() const throw()
{
	return ("could not open file.");
}

const char *BitcoinExchange::InvalidInputException::what() const throw()
{
	return ("invalid exchange input format.");
}

const char *BitcoinExchange::InvalidDbException::what() const throw()
{
	return ("invalid database format.");
}

const char *BitcoinExchange::EmptyDbException::what() const throw()
{
	return ("empty database.");
}

const char *BitcoinExchange::InvalidValueException::what() const throw()
{
	return ("invalid value.");
}

const char *BitcoinExchange::NegativeValueException::what() const throw()
{
	return ("not a positive number.");
}

const char *BitcoinExchange::ValueTooLargeException::what() const throw()
{
	return ("too large a number.");
}

const char *BitcoinExchange::ExchangeRateNotFoundException::what() const throw()
{
	return ("no exchange rate available for this date.");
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
	size_t start;
	size_t end;
	size_t len;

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

int BitcoinExchange::convertToInt(const std::string &str)
{
	size_t i;
	int    res;
	int    digit;

	i = 0;
	res = 0;
	while (i < str.size() && str[i] >= '0' && str[i] <= '9')
	{
		digit = str[i] - '0';
		if (res > (std::numeric_limits<int>::max() - digit) / 10)
			throw ValueTooLargeException();
		res = res * 10 + digit;
		i++;
	}
	return (res);
}

double BitcoinExchange::convertToDouble(const std::string &str)
{
	size_t i;
	double res;
	double factor;
	int    sign;

	i = 0;
	res = 0;
	factor = 0.1;
	sign = 1;
	if (str.empty())
		throw InvalidValueException();
	if (str[i] == '-')
		sign = -1;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (i == str.size() || str.substr(i) == ".") // has only sign or only dot
		throw InvalidValueException();
	while (i < str.size() && str[i] >= '0' && str[i] <= '9') // int part
	{
		if (res >= std::numeric_limits<double>::max() / 10)
			throw ValueTooLargeException();
		res = res * 10 + (str[i] - '0');
		i++;
	}
	if (i < str.size() && str[i] == '.') // fract part 
	{
		i++;
		while (i < str.size() && str[i] >= '0' && str[i] <= '9')
		{
			res += (str[i] - '0') * factor;
			factor /= 10;
			i++;
		}
	}
	if (i != str.size())
		throw InvalidValueException();
	if (res == 0)
    	return (0.0);
	return (res * sign);
}

bool BitcoinExchange::isLeapYear(int year)
{
	if (year % 400 == 0) // divisible by 400 are always leap years
		return (true);
	if (year % 100 == 0)
		return (false);
	if (year % 4 == 0) // divisible by 4 are leap years, except divisible by 100
		return (true);
	return (false);
}

bool BitcoinExchange::checkValue(double value)
{
	if (value >= 0 && value <= 1000)
		return (true);
	return (false);
}

bool BitcoinExchange::checkDate(const std::string &date)
{
	int year;
	int month;
	int day;
	int maxDays;

	if (date.size() != 10 || date[4] != '-' || date[7] != '-') // check format YYYY-MM-DD
		return (false);
	for (size_t i = 0; i < date.size(); i++)
	{
		if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9'))
			return (false);
	}
	year = this->convertToInt(date.substr(0, 4));
	month = this->convertToInt(date.substr(5, 2));
	day = this->convertToInt(date.substr(8, 2));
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

// if exact date is not found->returns rate of the closest previous date
double BitcoinExchange::getExchangeData(const std::string &date)
{
	std::map<std::string, double>::iterator it;
	
	if (this->_db.empty())
		throw EmptyDbException();
	it = this->_db.upper_bound(date);
	if (it == this->_db.begin())
		throw ExchangeRateNotFoundException();
	--it;
	return (it->second);
}

// loads exchange data from file into map
void BitcoinExchange::loadExchangeData(const std::string &filename)
{
	std::ifstream file;
	std::string   line;
	std::string   date;
	double		  price;
	size_t		  pos;

	file.open(filename.c_str());
	if (!file.is_open())
		throw CouldNotOpenFileException();
	if (!std::getline(file, line))
		throw EmptyDbException();
	if (line != "date,exchange_rate")
		throw InvalidDbException();
	this->_db.clear(); // clear previous exchange data
	while (std::getline(file, line))
	{
		pos = line.find(',');
		if (pos == std::string::npos)
			throw InvalidDbException();
		date = line.substr(0, pos);
		if (!this->checkDate(date))
			throw InvalidDbException();
		price = this->convertToDouble(line.substr(pos + 1));
		if (!(price >= 0 && price <= std::numeric_limits<double>::max()))
			throw InvalidDbException();
		this->_db[date] = price;
	}
	if (file.bad())
		throw InvalidDbException();
	file.close();
	if (this->_db.empty())
		throw EmptyDbException();
}

// processes exchange file line by line
void BitcoinExchange::processExchangeFile(const std::string &filename)
{
	std::ifstream file;
	std::string   line;
	std::string   date;
	std::string   value;
	size_t 		  pos;
	double 		  amount;
	double 		  price;
	double 		  res;

	file.open(filename.c_str());
	if (!file.is_open())
		throw CouldNotOpenFileException();
	if (!std::getline(file, line) || this->removeSpaces(line) != "date | value")
		throw InvalidInputException();
	while (std::getline(file, line))
	{
		pos = line.find('|');
		if (pos == std::string::npos)
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue ;
		}
		date = this->removeSpaces(line.substr(0, pos));
		value = this->removeSpaces(line.substr(pos + 1));
		if (!this->checkDate(date) || value.empty())
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue ;
		}
		try
		{
			amount = this->convertToDouble(value);
			if (!this->checkValue(amount))
			{
				if (amount < 0)
					throw NegativeValueException();
				if (amount > 1000)
					throw ValueTooLargeException();
				throw InvalidValueException();
			}
			price = this->getExchangeData(date);
			if (amount > 1 && price > std::numeric_limits<double>::max() / amount)
				throw ValueTooLargeException();
			res = amount * price;
			std::cout << date << " => " << amount << " = " << res << std::endl;
		}
		catch (const std::exception &e)
		{
			std::cerr << "Error: " << e.what() << std::endl;
		}
	}
	if (file.bad())
		throw InvalidInputException();
	file.close();
}
