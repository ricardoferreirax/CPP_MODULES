/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:50:56 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/01 18:31:00 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <exception>
#include <iostream>
#include <map>
#include <string>

class	BitcoinExchange
{
	private:
		std::map<std::string, double> _db;

	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange();

		class CouldNotOpenFileException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class InvalidInputException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class InvalidDbException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class InvalidValueException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class EmptyDbException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class NegativeValueException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class ValueTooLargeException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		class ExchangeRateNotFoundException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		std::string removeSpaces(const std::string &str);
		int	   		convertToInt(const std::string &str);
		double 		convertToDouble(const std::string &str);
		void   		printDb();
		bool   		isLeapYear(int year);
		bool 		checkValue(double value);
		bool   		checkDate(const std::string &date);
		double 		getExchangeRate(const std::string &date);
		void   		importDb(const std::string &filename);
		void   		processExchangeFile(const std::string &filename);
};

#endif
