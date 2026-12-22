#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>



namespace ivan
{
    class mysorts
    {
    public:
        mysorts(const mysorts& other);
        mysorts& operator=(const mysorts& other);
        ~mysorts();
        mysorts();
        void mergesort(std::vector<int>& arr, int a, int b);
    private:
        void print(std::vector<int>& arr, int start, int size);
    };
}

#endif
