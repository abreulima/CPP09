/*
 * Container used -> stack
 * References
 * [https://www.youtube.com/watch?v=7ha78yWRDlE] Reverse Polish Notation and The Stack - Computerphile
 * */

#include "RPN.hpp"

#include <string>
#include <exception>
#include <iostream>
#include <iomanip>

int main(int argc, char *argv[])
{

    if (argc != 2)
    {
        std::cerr << "Invalid numbers of parameters.\nUsage:\n./RPN \"2 2 2 5 5 + * * +\"" << std::endl;
        return 1;
    }

    try
    {

        // float result = RPN::evaluate("3 5 5 + *");                   // (5 + 5) * 3 = 30
        // float result = RPN::evaluate("8 9 * 9 - 9 - 9 - 4 - 1 +");   // 42
        // float result = RPN::evaluate("7 7 * 7 -");                   // 42
        // float result = RPN::evaluate("1 2 + 3 4 + 5 6 + * *");       // 231
        // float result = RPN::evaluate("7 7 * 7");                     // Error
        // float result = RPN::evaluate("7 4 0 / *");                   // Error
        // float result = RPN::evaluate("(1 + 1)");                     // Error
        // float result = RPN::evaluate("");                            // Error
        // float result = RPN::evaluate("10 3 /");                      // Error

        float result = RPN::evaluate(std::string(argv[1]));
        std::cout << std::fixed << std::setprecision(2) << result << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
