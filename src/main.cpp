#include "bencode/bencode.cpp"
#include <iostream>

int main() {

   bencodeParser parser{"5:hello"};

parser.expect('x');
    return 0;
}