#include "bencode.hpp"
#include <iostream>
#include <string>
#include <variant>
#include <cstdint>
#include <type_traits>

std::string encode(const bencodeItem& items){

    return std::visit ([](const auto& value) -> std::string {
        
        using T = std::decay_t<decltype(value)>;

        if constexpr(std::is_same_v<T, std::string>) {
            return std::to_string(value.size()) + ":" + value;
        }

        else if constexpr(std::is_same_v<T, int64_t>) {
            return "i" + std::to_string(value) + "e";
        }

        else if constexpr(std::is_same_v<T, bencodeList>) {
            std::string res = "l";

            for (const auto& s : value) {
                res += encode(s);
            }

            res += "e";
            return res;
        }

        else if constexpr(std::is_same_v<T, bencodeDict>){
            std::string res = "d";

            for(const auto& [key, val] : value){
                res += std::to_string(key.size()) +":" + key;
                res += encode(val);
            }

            res += "e";
            return res;
        }
    }, items.value);
}
