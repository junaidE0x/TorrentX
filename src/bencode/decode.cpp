#include "bencode.hpp"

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
    
}