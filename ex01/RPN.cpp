#include "RPN.hpp"

#include <bits/stdc++.h>
#include <cstdlib>
#include <exception>
#include <stdexcept>

char RPN::operators[4] = {'+', '-', '/', '*'};
char RPN::numbers[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

float RPN::evaluate(const std::string& expression)
{

    float total = 0;
    std::stack<float> elements;

    for (int i = 0; i < expression.size(); ++i)
    {
        char el = expression[i];

        if (el == ' ')
            continue;
        else if (std::isdigit(static_cast<unsigned char>(el)))
            elements.push(el - '0');
        else if (el == '-' || el == '+' || el == '/' || el == '*')
        {
            if (elements.size() < 2)
                throw std::runtime_error("Error: unable to complete operation.");

            float b = elements.top();
            elements.pop();

            float a = elements.top();
            elements.pop();

            if (el == '-')
                elements.push(a - b);
            else if (el == '+')
                elements.push(a + b);
            else if (el == '*')
                elements.push(a * b);
            else if (el == '/')
            {
                if (b == 0)
                    throw std::runtime_error("Error: division by zero.");
                elements.push(a / b);
            }

        }
        else
        {
            throw std::runtime_error("Error: invalid element.");
        }
    }

    if (elements.size() != 1)
        throw std::runtime_error("Error: not all elements were processed.");

    return elements.top();
}
