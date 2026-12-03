#include "PmergeMe.hpp"

#include <vector>
#include <cmath>
#include <iostream>

void mysorts::mergesort(std::vector<int>& arr, int a, int b)
{
    int low = std::floor(arr.size() / 2.0); // 0 to 2 -> 3 elements
    int high = std::ceil(arr.size() / 2.0); // 3 to 4 -> 2 elements


    if (low == high)
        return ;

    // array low 0, high, 2
    // array low 3, high  4
    std::cout << "LOW: " << low << " HIGH " << high << std::endl;

    mergesort(arr, 0, low);
    mergesort(arr, high, arr.size() - 1);



}
