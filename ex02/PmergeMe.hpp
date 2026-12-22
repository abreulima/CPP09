#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <deque>

#define DEBUG 0

namespace ivan
{
    class mysorts
    {
    public:
        mysorts(const mysorts& other);
        mysorts& operator=(const mysorts& other);
        ~mysorts();
        mysorts();
        void mergesort(std::vector<unsigned int>& arr, int a, int b);
        void mergesort(std::deque<unsigned int>& deq, int a, int b);

        template <typename T>
        void print(T& arr, int start, int size)
        {
            try
            {
                for (int i = 0; i < size; i++)
                    std::cout << arr.at(start + i) << " ";
            }
            catch (const std::exception& e)
            {
                std::cout << e.what() << std::endl;
            }
        }

        template <typename T>
        void print(T& arr)
        {
            for (size_t i = 0; i < arr.size(); i++)
                std::cout << arr[i] << " ";
        }

    };
}

#endif
