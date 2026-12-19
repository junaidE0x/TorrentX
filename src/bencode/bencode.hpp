#pragma once
#include <string>
#include <variant>
#include <cstdint>
#include <cstddef>
#include <vector>
#include <map>
#include <string_view>
#include <stdexcept>

struct bencodeItem;

using bencodeList = std::vector<bencodeItem>;
using bencodeDict = std::map<std::string, bencodeItem>;

struct bencodeItem{
    std::variant<
        std::string,
        std::int64_t,
        bencodeList,
        bencodeDict
    > value;
};

struct bencodeParser{
    std::string_view input;
    std::size_t pos = 0;

    char peek() const;
    char consume(); 
    void expect(char expected);
    std::string parseString();
};

std::string encode(const bencodeItem& items);

bencodeItem decode(std::string_view input);