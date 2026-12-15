#ifndef BITCOIN_EXCHANGE_HPP
#define BITCOIN_EXCHANGE_HPP

#include <string>
#include <map>

struct DataPoint
{
    std::string date;
    float value;
};

class BitcoinExchange
{
    public:
        BitcoinExchange();
        BitcoinExchange(std::string input);
        BitcoinExchange(const BitcoinExchange& other);
        BitcoinExchange& operator=(const BitcoinExchange& other);
        ~BitcoinExchange();

    private:
        void mapRates(const std::string& filename);
        void calculateRates(const std::string& filename);

        bool isValidDate(const std::string& date);
        bool isValidValue(const std::string& value);
        bool isValidLine(const std::string& line);
        DataPoint getDataPoint(std::string value);

        float getNumberFromString(std::string value);

        float getRateFromDate(std::string date);
        float multiplyValue(float price, float amount);


        std::map<std::string, float> exchangeRates;

};

#endif
