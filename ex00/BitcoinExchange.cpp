#include "BitcoinExchange.hpp"

#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <iostream>
#include <map>
#include <sstream>
#include <cstdlib>
#include <algorithm>


BitcoinExchange::BitcoinExchange()
{
    try
    {
        mapRates("data.csv");
        calculateRates("input.txt");
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : exchangeRates(other.exchangeRates)
{

}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other)
{
    if (this != &other)
            exchangeRates = other.exchangeRates;

        return *this;
}

BitcoinExchange::~BitcoinExchange()
{
}

bool BitcoinExchange::isValidDate(const std::string& date)
{
    //2020-08-15,11774.38
    //12345678910
    if (date.size() != 10)
        return false;

    //2020-08-15
    //0123456789
    if (date[4] != '-' || date[7] != '-')
        return false;

    // check if the numbers are their expected position
    for (size_t i = 0; i < date.size(); i++)
    {
        // skip -
        if (i == 4 || i == 7)
            continue;

        if (!std::isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }

    // AAAA-MM-DD
    // 0123 56 89

    int year = std::atoi(date.substr(0, 4).c_str());
    int month = std::atoi(date.substr(5, 2).c_str());
    int day = std::atoi(date.substr(8, 2).c_str());

    if (month < 1 || month > 12)
        return false;

    if (day < 1 || day > 31)
        return false;

    // I don't when it will be used, but I hope at least before 9999
    if (year < 2009 || year > 9999)
        return false;

    // should I take care of leap years?
    // why not? typing is free

    // feb.
    if (month == 2)
    {
        bool isLeap = ((year % 400 == 0 ) || ( (year % 4 == 0 && year % 100 != 0)));

        if ((isLeap && day > 29))
            return false;

        if ((!isLeap && day > 28))
            return false;
    }

    // Months with only 30 days
    if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        if (day > 30)
            return false;
    }

    return true;
}

bool BitcoinExchange::isValidValue(const std::string &value)
{

    std::istringstream iss(value);
    float f;
    char leftover;

    if (!(iss >> f))
        return false;

    if (iss >> leftover)
        return false;

    return true;
}

bool BitcoinExchange::isValidLine(const std::string& line)
{
    // Find comma
    if (line.find(',') == std::string::npos)
        return false;

    // Split
    std::stringstream ss(line);
    std::string date;
    std::string value;

    std::getline(ss, date, ',');
    std::getline(ss, value, ',');

    return isValidDate(date) && isValidValue(value);
}


void BitcoinExchange::mapRates(const std::string& filename)
{

    std::ifstream stream(filename.c_str());

    if (!stream.is_open())
        throw std::runtime_error("Error: Failed to open " + filename + ".");

    std::string line;
    std::vector<std::string> lines;

    // Check first line
    if (std::getline(stream, line))
    {
        if (line != "date,exchange_rate")
            throw std::runtime_error("Error: Invalid format.");
    }
    else
    {
        throw std::runtime_error("Error: Empty file.");
    }

    std::map<std::string, float> rates;


    while (std::getline(stream, line))
    {

        if (isValidLine(line))
        {
            DataPoint dt = getDataPoint(line);
            exchangeRates.insert(std::make_pair(dt.date, dt.value));
        }
    }

}

float BitcoinExchange::getNumberFromString(std::string value)
{
    std::istringstream iss(value);
    float f;
    char leftover;

    if (!(iss >> f) || (iss >> leftover))
        throw std::runtime_error("Error: Invalid format.");

    return f;
}

DataPoint BitcoinExchange::getDataPoint(std::string line)
{
    // Split
    std::stringstream ss(line);
    std::string date;
    std::string value;

    std::getline(ss, date, ',');
    std::getline(ss, value, ',');

    DataPoint dt;
    dt.date = date;
    dt.value = static_cast<float>(std::atof(value.c_str()));

    return dt;
}

void BitcoinExchange::calculateRates(const std::string& filename)
{
    std::ifstream stream(filename.c_str());

    if (!stream.is_open())
        throw std::runtime_error("Error: Failed to open " + filename + ".");

    std::string line;
    std::vector<std::string> lines;

    // Check first line
    if (std::getline(stream, line))
    {
        if (line != "date | value")
            throw std::runtime_error("Error: Invalid format.");
    }
    else
    {
        throw std::runtime_error("Error: Empty file.");
    }

    while (std::getline(stream, line))
    {

        // Find |
        if (line.find('|') == std::string::npos)
        {
            std::cerr << "Error: Bad input " << line << "." << std::endl;
            continue ;
        }

        // Split by | and Remove Spaces
        line.erase(std::remove(line.begin(), line.end(), ' '), line.end());

        std::stringstream ss(line);
        std::string date;
        std::string value;

        std::getline(ss, date, '|');
        std::getline(ss, value, '|');

        if (!isValidDate(date))
        {
            std::cerr << "Error: Invalid date " << line << "."<< std::endl;
            continue ;
        }

        if (!isValidValue(value))
        {
            std::cerr << "Error: Numeric value not found." << std::endl;
            continue;
        }

        float bitcoinAmount = getNumberFromString(value);

        if (bitcoinAmount < 0)
        {
            std::cerr << "Error: Not a positive number." << std::endl;
            continue;
        }

        if (bitcoinAmount > 1000)
        {
            std::cerr << "Error: Number is too large." << std::endl;
            continue;
        }

        float rateAtDate = getRateFromDate(date);

        if (rateAtDate < 0)
        {
            std::cerr << "Error: no previous date." << std::endl;
            continue;
        }

        // FINALLY
        {
            std::cout << date
                << " => " << value << " = "
                << multiplyValue(rateAtDate, bitcoinAmount)
                << std::endl;
        }
    }

}

float BitcoinExchange::getRateFromDate(std::string date)
{
    std::map<std::string, float>::iterator it;

    it = exchangeRates.lower_bound(date);

    if (it == exchangeRates.begin() && it->first != date)
        return -1;

    if (it == exchangeRates.end() || it->first != date)
        --it;

    return it->second;
}

float BitcoinExchange::multiplyValue(float price, float amount)
{
    return price * amount;
}

BitcoinExchange::BitcoinExchange(std::string inputFile)
{

    (void)inputFile;
    try
    {
         mapRates("data.csv");
         calculateRates(inputFile);
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }

}
