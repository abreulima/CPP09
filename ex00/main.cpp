#include <iostream>
#include "BitcoinExchange.hpp"

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cout << "Usage: file" << std::endl;
        return 1;
    }

    // It will skip wrong data in data.csv silently!
    // Only wrong data in "file" will be verified.
    BitcoinExchange btc(argv[1]);

    return 0;
}
