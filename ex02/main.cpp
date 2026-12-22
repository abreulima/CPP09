#include "PmergeMe.hpp"

#include <cmath>
#include <iostream>
#include <sstream>
#include <vector>
#include <list>


int main(int argc, char *argv[])
{

    if (argc < 2)
    {
        std::cerr << "Usage: .\\PmergeMe 1 3 45 ";
        return 1;
    }

    // std::vector<int> vec = {7, 5, 3, 8, 10};
    //  int arr[] = {7, 5, 3, 8, 10};
    std::vector<unsigned int> vec;
    std::deque<unsigned int> deq;

    for (int i = 1; i < argc; i++)
    {

    /*
        It only works with C++11
    int pos;
    int value = std::stoi(argv[i], &);

    if (pos != std::string(argv[i]).length())
    {
        throw std::invalid_argument("Element must be an integer.")
    }
        */

    std::stringstream ss(argv[i]);
    unsigned int value;
    char leftover;

    // Chechk if it can't stream to an interger, or if it can string to a char
    if (!(ss >> value) || (ss >> leftover) || (value == 0) ||
        (argv[i][0] == '-'))
    {
        std::cerr << "Invalid element." << std::endl;
        return 1;
    }

        vec.push_back(value);
        deq.push_back(value);
    }

    ivan::mysorts mySorts;

    // With vector!
    std::cout << "--- Vector --- " << std::endl;
    std::cout << "Before: ";
    mySorts.print(vec);
    std::cout << std::endl;

    mySorts.mergesort(vec, 0, vec.size() - 1);

    std::cout << "After: ";
    mySorts.print(vec);
    std::cout << std::endl;

    // Space
    std::cout << std::endl;

    // With Deque
    std::cout << "--- Deque --- " << std::endl;
    std::cout << "Before: ";
    mySorts.print(deq);
    std::cout << std::endl;

    mySorts.mergesort(deq, 0, deq.size() - 1);

    std::cout << "After: ";
    mySorts.print(deq);
    std::cout << std::endl;

    return 0;
}
