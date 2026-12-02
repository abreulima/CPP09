#ifndef RLN_HPP
#define RLN_HPP

#include <string>
#include <stack>

class RPN
{
private:
    static char operators[4];
    static char numbers[10];
public:
    static float evaluate(const std::string& expression);
};

#endif
