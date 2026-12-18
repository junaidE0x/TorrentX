#include <iostream>
#include <string>
#include <list>

std::string String(const std::string& str) {
    size_t count = str.length();
    return std::to_string(count) + ":" + str;
}

std::string Integer(int num) {
    return "i" + std::to_string(num) + "e";
}

std::string List(const std::list<std::string>& str_list) {
    std::string res = "l";

    for (const auto& s : str_list) {
        res += String(s);
    }

    res += "e";
    return res;
}

int main() {

    std::string str = "torrent";
    std::cout << String(str) << '\n';

    int num = 42;
    std::cout << Integer(num) << '\n';

    std::list<std::string> myList = {
        "hello", 
        {"world", "torrent"}, 
        "example"
    };

    std::cout << List(myList) << '\n';

    return 0;
}