#include "PmergeMe.hpp"

#include <iostream>
#include <vector>
#include <cmath>
int main()
{

    //std::vector<int> vec = {7, 5, 3, 8, 10};
    int arr[] = {7, 5, 3, 8, 10};
    std::vector<int> vec(arr, arr + sizeof(arr) / sizeof(arr[0]));

    ivan::mysorts mySorts;

    mySorts.mergesort(vec, 0, vec.size());

    return 0;
}
