
#include "QGramIndex.hpp"
#include <fstream>
#include <iostream>

int main(int argc, const char *argv[]) {
    if (argc != 3) {
        throw std::invalid_argument("three arguments needed");
    }

    std::string file_name = argv[1];
    std::string query = argv[2];
    std::ifstream file;
    file.open(file_name);
    std::string temp;
    std::string text;
    while (std::getline(file, temp)) {
        text += temp;
    }

    QGramIndex a(text, query.size());
    std::vector<uint32_t> hits = a.getHits(a.hash(query));

    std::cout << query << ": ";
    for (const unsigned int &hit: hits) {
        std::cout << hit << " ";
    }
    std::cout << std::endl;
}
