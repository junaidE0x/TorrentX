#include "bencode.hpp"
#include <ctype.h>
#include <limits>
#include <stdexcept>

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
        if (length > (std::numeric_limits<std::size_t>::max() - digitVal) / 10)
            throw std::runtime_error("String length overflow");

        length = length * 10 + (digit - '0');
    }

    expect(':');

    if(length > input.size()-pos)
        throw std::runtime_error("Unexpected end of input");

    std::string result(input.substr(pos, length));
    pos += length;
    return result;
}

bencodeItem decode(std::string_view input) {
    bencodeParser parser{input};

    return bencodeItem{parser.parseString()};
}