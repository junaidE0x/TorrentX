#pragma once
#include <string>
#include <variant>
#include <cstdint>
#include <vector>
#include <map>
#include <string_view>
#include <optional>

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

    bool operator==(const bencodeItem&) const = default;
};

struct bencodeParser{
    std::string_view input;
    std::size_t pos = 0;
    std::size_t depth = 0;
    static constexpr std::size_t MAX_DEPTH = 100;
    static constexpr std::size_t MAX_INPUT_SIZE = 10 * 1024 * 1024;
    std::optional<std::string_view> infoBytes;

    bencodeItem parseItem();
    char peek() const;
    char consume(); 
    void expect(char expected);
    std::string parseString();
    std::int64_t parseInteger();
    bencodeList parseList();
    bencodeDict parseDictionary();
};

struct decodedTorrentData{
    bencodeItem root;
    std::string infoBytes;
};

std::string encode(const bencodeItem& items);

bencodeItem decode(std::string_view input);

decodedTorrentData decodeTorrent(std::string_view input);