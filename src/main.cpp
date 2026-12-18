#include "bencode/bencode.cpp"
#include <iostream>

int main() {

    bencodeItem data{
        bencodeDict{
            {std::string("name"), bencodeItem{std::string("TorrentX")}},
            {std::string("version"), bencodeItem{int64_t(1)}},
            {std::string("info"), bencodeItem{bencodeDict{
                {std::string("length"), bencodeItem{int64_t(1024)}},
                {std::string("piece-length"), bencodeItem{int64_t(256)}}
            }}}
        }
    };
    
    std::cout << encode(data) << '\n';

    return 0;
}