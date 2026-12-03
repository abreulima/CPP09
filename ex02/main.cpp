#include "PmergeMe.hpp"

#include <iostream>
#include <vector>
#include <cmath>
int main()
{

    std::vector<int> vec = {7, 5, 3, 8, 10};

    mysorts::mergesort(vec, 0, vec.size());

    return 0;
}
