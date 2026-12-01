/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:50:56 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/12/01 16:53:37 by rmedeiro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <exception>
# include <iostream>
# include <map>
# include <string>

class BitcoinExchange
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
	
		class EmptyDbException : public std::exception
		{
			public:
				const char *what() const throw();
		};

		std::string removeSpaces(const std::string &str);
		void   printDb();
		int	   stringToInt(const std::string &str);
		bool   isLeapYear(int year);
		bool   checkDate(const std::string &date);
		double stringToDouble(const std::string &str);
		void   importDb(const std::string &filename);
		void   processExchangeFile(const std::string &filename);
};

#endif
