#include "bencode/bencode.hpp"
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::string mutate(const std::string& seed, std::mt19937_64& rng, std::uniform_int_distribution<int>& mutationDist, std::uniform_int_distribution<int>& byteDist){
    std::string mutated = seed;
    int mutationType = mutationDist(rng);

    if(!mutated.empty() && mutationType == 0){
        std::uniform_int_distribution<std::size_t> posDist(0, mutated.size() - 1);
        mutated[posDist(rng)] = static_cast<char>(byteDist(rng));
    }
    else if(mutationType == 1){
        std::uniform_int_distribution<std::size_t> posDist(0, mutated.size());
        mutated.insert(posDist(rng), 1, static_cast<char>(byteDist(rng)));
    }
    else if(!mutated.empty() && mutationType == 2){
        std::uniform_int_distribution<std::size_t> posDist(0, mutated.size() - 1);
        mutated.erase(posDist(rng), 1);
    }

    return mutated;
}

int main(){
    std::vector<std::string> seeds = {
        "5:hello",
        "i42e",
        "i-42e",
        "le",
        "l5:helloi42ee",
        "de",
        "d1:ai1ee",
        "d1:ai1e1:bi2ee",
        "llli42eeee"
    };

    std::mt19937_64 rng(std::random_device{}());

    std::uniform_int_distribution<int> mutationDist(0, 2);
    std::uniform_int_distribution<int> byteDist(0, 255);

    std::size_t accepted = 0;
    std::size_t rejected = 0;

    for(int i=0; i < 100000; ++i){
        std::uniform_int_distribution<std::size_t> seedDist(0, seeds.size() - 1);
        std::string seed = seeds[seedDist(rng)];
        std::string mutatedString = mutate(seed, rng, mutationDist, byteDist);

        try {
            decode(mutatedString);
            ++accepted;
        }
        catch (const std::exception&) {
            ++rejected;
        }
    }

    std::cout << "Fuzzing completed!\n";
    std::cout << "Accepted: " << accepted << '\n';
    std::cout << "Rejected: " << rejected << '\n';
}