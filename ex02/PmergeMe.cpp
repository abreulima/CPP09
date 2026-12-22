#include "PmergeMe.hpp"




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

void ivan::mysorts::mergesort(std::vector<unsigned int>& arr, int start, int end)
{

    if (arr.empty())
        return ;

    if (start >= end)
        return ;

    // 7, 5, 3, 8, 10
    // 0  1  2  3  4

    // 0 1 2
    // 3 4
    int mid = start + (end - start) / 2;

   // std::cout << mid << std::endl;
    // 0 1 2
    mergesort(arr, start, mid);         // Left Half

    // 3 4
    mergesort(arr, mid + 1, end);     // Right Half

    if (DEBUG)
    {
        std::cout << "Mid point (index) is: " << mid << std::endl;
        std::cout << "Left Array has " << (mid - start + 1) << " elements " << std::endl;
        print(arr, start, mid - start + 1);
        std::cout << "Right Array has " << (end - mid) << " elemnts " << std::endl;
        print(arr, mid + 1, end - mid);
    }

    // Merge
    // We need to create a temporary vector
    // Then we iterate over every element of the two halves
    // And compare each other, add the smallest to the temp. vector
    // and we push to the temp vectors, the elements that didn't an element
    // to be compare if
    // at the end we need to replace the elements in the original array with the sorted elements

    std::vector<unsigned int> temp;

    int first = start;
    int second = mid + 1;

    while (first <= mid && second <= end)
    {
        if (arr[first] <= arr[second])
        {
            temp.push_back(arr[first]);
            first++;
        }
        else
        {
            temp.push_back(arr[second]);
            second++;
        }
    }

    while (first <= mid)
    {
        temp.push_back(arr[first]);
        first++;
    }

    while (second <= end)
    {
        temp.push_back(arr[second]);
        second++;
    }

    for (size_t i = 0; i < temp.size(); i++)
    {
        arr[start + i] = temp[i];
    }

}


void ivan::mysorts::mergesort(std::deque<unsigned int>& deq, int start, int end)
{

    if (deq.empty())
        return ;

    if (start >= end)
        return ;

    int mid = start + (end - start) / 2;

    mergesort(deq, start, mid);     

    mergesort(deq, mid + 1, end);   

    if (DEBUG)
    {
        std::cout << "Mid point (index) is: " << mid << std::endl;
        std::cout << "Left Array has " << (mid - start + 1) << " elements " << std::endl;
        print(deq, start, mid - start + 1);
        std::cout << "Right Array has " << (end - mid) << " elemnts " << std::endl;
        print(deq, mid + 1, end - mid);
    }

    // Merge
    // We need to create a temporary vector
    // Then we iterate over every element of the two halves
    // And compare each other, add the smallest to the temp. vector
    // and we push to the temp vectors, the elements that didn't an element
    // to be compare if
    // at the end we need to replace the elements in the original array with the sorted elements

    std::deque<unsigned int> temp;

    int first = start;
    int second = mid + 1;

    while (first <= mid && second <= end)
    {
        if (deq[first] <= deq[second])
        {
            temp.push_back(deq[first]);
            first++;
        }
        else
        {
            temp.push_back(deq[second]);
            second++;
        }
    }

    while (first <= mid)
    {
        temp.push_back(deq[first]);
        first++;
    }

    while (second <= end)
    {
        temp.push_back(deq[second]);
        second++;
    }

    for (size_t i = 0; i < temp.size(); i++)
    {
        deq[start + i] = temp[i];
    }

}
