#include "PmergeMe.hpp"

#include <vector>
#include <cmath>
#include <iostream>
#include <stdexcept>

#define DEBUG 1

//

ivan::mysorts::mysorts() {}

ivan::mysorts::mysorts(const mysorts& other)
{
    (void)other;
}

ivan::mysorts& ivan::mysorts::operator=(const mysorts& other)
{
    if (this != &other) {
    }
    return *this;
}

ivan::mysorts::~mysorts() {}

void ivan::mysorts::mergesort(std::vector<int>& arr, int a, int b)
{

    if (arr.empty())
        return ;

    if (a >= b)
        return ;

    // 7, 5, 3, 8, 10
    // 0  1  2  3  4

    // 0 1 2
    // 3 4
    int mid = a + (b - a) / 2;

   // std::cout << mid << std::endl;
    // 0 1 2
    mergesort(arr, a, mid);         // Left Half

    // 3 4
    mergesort(arr, mid + 1, b);     // Right Half

    if (DEBUG)
    {
        std::cout << "Mid point (index) is: " << mid << std::endl;
        std::cout << "Left Array has " << (mid - a + 1) << " elements " << std::endl;
        print(arr, a, mid - a + 1);
        std::cout << "Right Array has " << (b - mid) << " elemnts " << std::endl;
        print(arr, mid + 1, b - mid);
    }

}

void ivan::mysorts::print(std::vector<int>& arr, int start, int size)
{
    try
    {
        for (int i = 0; i < size; i++ )
        {
            std::cout << arr.at(start + i) << " ";
        }
        std::cout << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }
}
