#ifndef RLN_HPP
#define RLN_HPP

#include <string>

class RPN
{
private:
    RPN();
    RPN(const RPN& other);
    RPN& operator=(const RPN& other);
    ~RPN();

public:
    static float evaluate(const std::string& expression);
};

#endif
