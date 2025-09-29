#include <iostream>

#include "static_hash.h"

int main() {
    std::vector<std::pair<std::string, std::string>> kvs = {
        {"Helo", "World"},
        {"Foo", "Bar"},
        {"Key", "Value"},
        {"Test", "123"},
        {"Alice", "Bob"},
    };

    StaticHash sh(kvs);

    for (const auto [k, v] : kvs) {
        auto g = sh.get(k);

        std::cout << k << " " << g << std::endl;

        assert(g == v);
    }


    std::cout << "Done!" << std::endl;
    return 0;
}
