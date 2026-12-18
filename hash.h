#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <string>
#include <cctype>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] {
        983132572, 1468777056, 552714139, 984953261, 261934300
    };

    MyStringHash(bool debug = true)
    {
        if (false == debug) {
            generateRValues();
        }
    }

    HASH_INDEX_T operator()(const std::string& k) const
    {
        unsigned long long w[5] = {0, 0, 0, 0, 0};

        int group = 4;
        int length = k.length();

        for (int end = length; end > 0; end -= 6) {
            int start = (end - 6 > 0) ? end - 6 : 0;

            unsigned long long value = 0;

            for (int i = start; i < end; i++) {
                value = value * 36 + letterDigitToNumber(k[i]);
            }

            w[group] = value;
            group--;
        }

        unsigned long long result = 0;

        for (int i = 0; i < 5; i++) {
            result += w[i] * rValues[i];
        }

        return result;
    }

    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        letter = std::tolower(static_cast<unsigned char>(letter));

        if (letter >= 'a' && letter <= 'z') {
            return letter - 'a';
        }

        if (letter >= '0' && letter <= '9') {
            return letter - '0' + 26;
        }

        return 0;
    }

    void generateRValues()
    {
        unsigned seed =
            std::chrono::system_clock::now().time_since_epoch().count();

        std::mt19937 generator(seed);

        for (int i{0}; i < 5; ++i) {
            rValues[i] = generator();
        }
    }
};

#endif