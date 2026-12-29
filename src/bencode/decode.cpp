#include "bencode.hpp"
#include <cctype>
#include <limits>
#include <stdexcept>

class DepthGuard {
private:
    std::size_t& depth;

public:
    explicit DepthGuard(std::size_t& d) : depth(d) {
        ++depth;
    }

    ~DepthGuard() {
        --depth;
    }

    DepthGuard(DepthGuard&&) = delete;
    DepthGuard& operator=(DepthGuard&&) = delete;
};

char bencodeParser::peek() const{
    if (pos >= input.size()){
        throw std::runtime_error("Unexpected end of input");
    }

    return input[pos];
}

char bencodeParser::consume(){
    if (pos >= input.size()){
        throw std::runtime_error("Unexpected end of input");
    }
    char c = input[pos];
    pos++;
    return c;
}

void bencodeParser::expect(char expected){
    if(peek() != expected){
        throw std::runtime_error("Unexpected character");
    }

    consume();
}

std::string bencodeParser::parseString(){
    std::size_t length = 0;

    if (peek() == '0') {
        consume();

        if (peek() != ':')
            throw std::runtime_error("Leading zero in string length");

        expect(':');
        return "";
    }

    while(std::isdigit(static_cast<unsigned char>(peek()))){
        char digit = consume();

        std::size_t digitVal = digit - '0';

        if(length > (std::numeric_limits<std::size_t>::max() - digitVal) / 10)
            throw std::runtime_error("String length overflow");

        length = length * 10 + digitVal;
    }

    expect(':');

    if(length > input.size()-pos)
        throw std::runtime_error("Unexpected end of input");

    std::string result(input.substr(pos, length));
    pos += length;
    return result;
}

std::int64_t bencodeParser::parseInteger(){
    expect('i');

    bool negative = false;
    std::uint64_t val = 0;

    if(peek() == '+')
        throw std::runtime_error("Positive sign invalid for integers");

    if(peek() == '-'){
        negative = true;
        consume();
    }

    std::uint64_t limit = negative
    ? static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) + 1
    : static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());

    if(peek() == '0'){
        consume();

        if(peek() != 'e')
            throw std::runtime_error("Invalid integer: leading zeros are not allowed");
        if(negative)
            throw std::runtime_error("Negative zero is invalid");

        expect('e');
        return 0;
    }

    if (!std::isdigit(static_cast<unsigned char>(peek())))
        throw std::runtime_error("Expected integer digit");

    while(std::isdigit(static_cast<unsigned char>(peek()))){
        char digit = consume();

        std::uint64_t digitVal = digit - '0';

        if(val > (limit - digitVal) / 10)
            throw std::runtime_error("Integer overflow");

        val = val * 10 + digitVal;
    }

    expect('e');

    if(negative){
        if(val == limit)
            return std::numeric_limits<std::int64_t>::min();

        return -static_cast<std::int64_t>(val);
    }
    
    return static_cast<std::int64_t>(val);
}

bencodeList bencodeParser::parseList(){
    expect('l');

    bencodeList list;

    while(peek() != 'e'){
        bencodeItem item = parseItem();
        list.push_back(item);
    }

    expect('e');
    return list;
}

bencodeDict bencodeParser::parseDictionary(){
    expect('d');

    bencodeDict dict;
    std::string previousKey;
    bool hasPreviousKey = false;

    while(peek() != 'e'){
        std::string key = parseString();

        bool isInfo = (depth == 1 && key == "info");

        std::size_t infoStart = 0;

        if(isInfo){
            infoStart = pos;
        }

        bencodeItem value = parseItem();

        if(isInfo){
            std::size_t infoEnd = pos;

            if(!std::holds_alternative<bencodeDict>(value.value)){
                throw std::runtime_error("Info value must be a dictionary");
            }

            infoBytes = input.substr(infoStart, infoEnd - infoStart);
        }

        if(hasPreviousKey && previousKey >= key)
            throw std::runtime_error("Key must be in increasing bytewise lexicographical order");

        auto [it, inserted] = dict.try_emplace(key, value);
        if(!inserted)
            throw std::runtime_error("Duplicate key detected");

        previousKey = key;
        hasPreviousKey = true;
    }

    expect('e');
    return dict;
}

bencodeItem bencodeParser::parseItem(){
    char c = peek();

    if(std::isdigit(static_cast<unsigned char>(c))){
        return bencodeItem{parseString()};
    }

    if(c == 'i'){
        return bencodeItem{parseInteger()};    }
    
    if(c == 'l' || c == 'd'){
        if(depth >= MAX_DEPTH)
            throw std::runtime_error("Maximum nesting depth exceeded");

        DepthGuard guard(depth);

        if(c == 'l')
            return bencodeItem{parseList()};

        return bencodeItem{parseDictionary()};
    }

    throw std::runtime_error("Invalid bencode token");
}

bencodeItem decode(std::string_view input) {
    if (input.size() > bencodeParser::MAX_INPUT_SIZE) {
        throw std::runtime_error("Input exceeds maximum allowed size");
    }

    bencodeParser parser{input};

    bencodeItem result = parser.parseItem();

    if(parser.pos != input.size()){
        throw std::runtime_error("Trailing data after bencode value");
    }

    return result;
}

decodedTorrentData decodeTorrent(std::string_view input) {
    if (input.size() > bencodeParser::MAX_INPUT_SIZE) {
        throw std::runtime_error("Input exceeds maximum allowed size");
    }

    bencodeParser parser{input};

    bencodeItem result = parser.parseItem();

    if (parser.pos != input.size()) {
        throw std::runtime_error("Trailing data after bencode value");
    }

    if (!std::holds_alternative<bencodeDict>(result.value)) {
        throw std::runtime_error("Torrent root must be a dictionary");
    }

    if (!parser.infoBytes.has_value()) {
        throw std::runtime_error("Missing info dictionary");
    }

    return {
        std::move(result),
        std::string(*parser.infoBytes)
    };
}
