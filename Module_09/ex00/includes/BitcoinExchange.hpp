/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmedeiro <rmedeiro@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:50:56 by rmedeiro          #+#    #+#             */
/*   Updated: 2026/11/30 22:12:57 by rmedeiro         ###   ########.fr       */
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

		double stringToDouble(const std::string &str);
		void   loadDb(const std::string &filename);
		void   printDb();
		void   processInputFile(const std::string &filename);
};

#endif
