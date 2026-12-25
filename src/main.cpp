#include <iostream>
#include "bencode/bencode.hpp"

int main() {
    std::string input = "ll5:hello";

    try {
        bencodeItem result = decode(input);

        std::cout << "Decoding successful!\n";

        if (std::holds_alternative<std::string>(result.value)) {
            std::cout << "Decoded string: "
                      << std::get<std::string>(result.value)
                      << '\n';
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Decoding failed: " << e.what() << '\n';
    }

    return 0;
}