#include "aufgabe2.h"
#include <algorithm>
#include <iostream>


struct help2 {
    int letter1;
    int letter2;
    unsigned index;
};


bool help_sort(const help2 a, const help2 b) {
    if (a.letter1 < b.letter1) {
        return true;
    } else if (a.letter1 == b.letter1 && a.letter2 < b.letter2) {
        return true;
    }
    return false;

}


/// Build suffix array from text.
/// @param sa The text (might be empty)
/// @param text A suffix array (sorted). The variable 'sa' is cleared before it's filled and returned.
void construct(std::vector<uint32_t> &sa, const std::string &text) {
    sa.clear();
    if (text.empty()) {
        return;
    }
    const unsigned n = text.size();
    std::vector<int> rows(n);
    std::vector<std::vector<int>> positions(n, rows);
    for (unsigned i = 0; i < n; ++i) {
        positions[0][i] = int(text[i] - 'a');

    }
    uint32_t temp = 1;
    unsigned row = 1;
    for (unsigned k = 1; (temp >> 1) < n; ++k) {
        std::vector<help2> L(n);
        for (unsigned i = 0; i < n; ++i) {
            L[i].letter1 = positions[row - 1][i];
            L[i].letter2 = positions[row - 1][i + temp];
            L[i].index = i;
        }
        L[n - 1].letter2 = '$';

        sort(L.begin(), L.end(), help_sort);

        for (unsigned x = 0; x < n; ++x) {
            if (x > 0 && L[x].letter1 == L[x - 1].letter1 && L[x].letter2 == L[x - 1].letter2) {

                positions[row][L[x].index] = positions[row][L[x - 1].index];
            } else {
                positions[row][L[x].index] = x;
            }
        }
        temp <<= 1;
        ++row;
    }
    /*
    for (const auto &position: positions) {
        sa.push_back(position.index);
    }
    */

    for (const auto &c: sa) {
        std::cout << c << " ";
    }
    std::cout << std::endl;


}

/// Search a query string in a text via suffix array, which was constructed before using 'construct()'. If the query is empty, return empty hits.
/// @param query The pattern we look for
/// @param sa A suffix array previously build from 'text'
/// @param text The text that 'sa' is build from
/// @param[out] hits Indices of hits for 'query' in 'text' (sorted ascending by position in text!). The variable is cleared before its filled and returned
void
find(const std::string &query, const std::vector<uint32_t> &sa, const std::string &text, std::vector<uint32_t> &hits) {

}
/*
int main() {
    std::vector<uint32_t> sa;
    const std::string text = "banana";
    //const std::string text = "mississippi";
    construct(sa, text);
}
*/