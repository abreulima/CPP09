#include "RPN.hpp"

#include <bits/stdc++.h>
#include <stdexcept>

RPN::RPN()
{
}

RPN::RPN(const RPN& other)
{
    (void)other;
}

RPN& RPN::operator=(const RPN& other)
{
    (void)other;
    return *this;
}

RPN::~RPN()
{
}

float RPN::evaluate(const std::string& expression)
{
    std::stack<float> elements;

    for (std::size_t i = 0; i < expression.size(); ++i)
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
