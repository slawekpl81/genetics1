//
// Created by sj on 12/1/25.
//

#pragma once

#include <vector>
#include <random>


inline int random_int(const int min = 0, const int max = 10) {
    // Initialize a random number generator
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(min, max);

    // Generate random number in the range [min, max]
    const auto randomValue = distrib(gen);

    // cout << "Random number between " << min << " and "
    //         << max << " is " << randomValue << endl;

    return randomValue;
};
