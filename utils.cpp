#include "utils.h"

#include <random>
#include <iostream>

namespace utils
{
    int randomRange(int minInclusive, int maxInclusive)
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());

        std::uniform_int_distribution<int> dist(minInclusive, maxInclusive);
        
        return dist(gen);
    }

    void clearConsole()
    {
        for(int i = 0; i < 30; i++)
            std::cout << "\n";
    }
}