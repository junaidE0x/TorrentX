#include "bencode/bencode.hpp"
#include <iostream>
#include <random>
#include <string>
#include <exception>

int main() {
    std::mt19937_64 rng(std::random_device{}());

    std::uniform_int_distribution<int> byteDist(0, 255);
    std::uniform_int_distribution<int> sizeDist(0, 1024);

    for(int iteration=0; iteration < 100000; iteration++){

        int size = sizeDist(rng);
        std::string input;

        for(int i=0; i < size; ++i){
            input.push_back(static_cast<char>(byteDist(rng)));
        }

        try {
            decode(input);
        }
        catch (const std::exception&) {
            // Invalid input is expected during fuzzing.
        }
    }

    std::cout << "Fuzzing completed.\n";
}