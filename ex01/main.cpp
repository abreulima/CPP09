
/*
 * References
 * [https://www.youtube.com/watch?v=7ha78yWRDlE] Reverse Polish Notation and The Stack - Computerphile
 *
 * */


#include "RPN.hpp"

#include <string>
#include <exception>
#include <iostream>


int main(int argc, char *argv[])
{
    //const std::string operators =


    try
    {
        //float result = RPN::evaluate("3 5 5 + *"); // (5 + 5) * 3 = 30
        //float result = RPN::evaluate("8 9 * 9 - 9 - 9 - 4 - 1 +"); // 42
        //float result = RPN::evaluate("7 7 * 7 -"); // 42
        //float result = RPN::evaluate("7 7 * 7"); // Error
        //float result = RPN::evaluate("7 4 0 / *"); // Error
        //float result = RPN::evaluate("(1 + 1)"); // Error

        std::cout << result << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    return 0;
}
