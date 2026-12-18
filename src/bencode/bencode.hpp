#pragma once
#include <string>
#include <variant>
#include <cstdint>
#include <vector>
#include <map>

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

std::string encode(const bencodeItem& items);