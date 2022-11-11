#include "aufgabe2.h"
#include <cmath>
#include <vector>
#include <algorithm>
#include <iostream>

struct help {
    unsigned index;
    char letter1;
    char letter2;
    unsigned laenge;
};

// function for sort
constexpr bool help_for_sort(const help a, const help b) {
    //return a.letter1 == b.letter1 ? (a.letter2 == b.letter2 ? (a.laenge < b.laenge ? 1: 0) : (a.letter2 < b.letter2 ? 1: 0)) : (a.letter1 < b.letter1 ? 1: 0);

    if (a.letter1 < b.letter1) {
        return true;
    } else if (a.letter1 == b.letter1 && a.letter2 < b.letter2) {
        return true;
    } else if (a.letter1 == b.letter1 && a.letter2 == b.letter2 && a.laenge < b.laenge) {
        return true;
    }
    return false;

}


/// Build suffix array from text.
/// Input: the text (might be empty)
/// Output: a suffix array (sorted). The variable 'sa' is cleared before it's filled and returned.
void construct(std::vector<uint32_t> &sa, const std::string &text) {
    // clearing the sa input
    sa.clear();
    if (text.empty()) {
        return;
    }

    const unsigned len = text.size();

    // defining a vector with the size of the text
    std::vector<help> a(text.size());
    help b{};


    for (int i = 0; i < len - 1; ++i) {
        b.index = i;
        b.letter1 = text[i];
        b.letter2 = text[i + 1];

        b.laenge = len - i;
        a[i] = b;
    }
    b.index = len - 1;
    b.letter1 = text[len - 1];
    b.letter2 = ' ';
    b.laenge = 1;
    a[len - 1] = b;
    // sorting array by first two letters of each suftab
    std::sort(a.begin(), a.end(), help_for_sort);

    //go through each suftab until suftab i and suftab i+1 no longer have the same letters and can be clearly assigned.
    for (int i = 0; i < len - 1; ++i) {

        char zwischenspeicher1 = a[i + 1].letter1;
        char zwischenspeicher2 = a[i + 1].letter2;
        char zwischenspeicher3 = a[i].letter1;
        char zwischenspeicher4 = a[i].letter2;
        int j = 1;
        while (a[i].letter1 == a[i + 1].letter1 && a[i].letter2 == a[i + 1].letter2) {

            if (1 < a[i].laenge - j) {
                a[i].letter1 = text[a[i].index + j];
                a[i].letter2 = text[a[i].index + j + 1];

                a[i + 1].letter1 = text[a[i + 1].index + j];
                if (1 < a[i + 1].laenge - j) {

                    a[i + 1].letter2 = text[a[i + 1].index + j + 1];

                } else {

                    a[i + 1].letter2 = 0;
                }
            } else {
                a[i].letter2 = 0;
            }

            ++j;
            std::sort(a.begin() + i, a.begin() + i + 2, help_for_sort);
        }

        a[i + 1].letter1 = zwischenspeicher1;
        a[i + 1].letter2 = zwischenspeicher2;
        a[i].letter1 = zwischenspeicher3;
        a[i].letter2 = zwischenspeicher4;
    }
    // push the suftab-indexies to sa
    for (const auto &i: a) {
        sa.push_back(i.index);

    }
}

/// Search a string in a text via suffix array, which was constructed before using 'construct()'. If the query is empty, return empty hits.
/// Input: search for a 'query' string in a suffix array 'sa' build from 'text'.
/// Output: Results are returned in 'hits' (sorted ascending by position in text!). The variable is cleared before its filled and returned.
void find(const std::string &query, const std::vector<uint32_t> &sa,
          const std::string &text, std::vector<uint32_t> &hits) {

    hits.clear();
}


int main()
{
    std::vector<uint32_t> sa;
    std::string text = "banana";
    construct(sa, text);

    for(const auto & i: sa)
    {
        std::cout << i << " ";
    }

}