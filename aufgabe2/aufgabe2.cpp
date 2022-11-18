
#include "aufgabe2.hpp"
#include <cmath>
#include <vector>
#include <algorithm>

struct help {
    unsigned index;
    char letter1;
    char letter2;
    unsigned laenge;
};

// function for sort
constexpr bool help_for_sort(const help a, const help b) {
    if (a.letter1 < b.letter1) {
        return true;
    } else if (a.letter1 == b.letter1 && a.letter2 < b.letter2) {
        return true;
    } else if (a.letter1 == b.letter1 && a.letter2 == b.letter2 && a.laenge < b.laenge) {
        return true;
    } else {
        return false;
    }
}

std::string create_suftab(const std::vector<uint32_t> &sa, const std::string &text,
                          const std::string &query, const unsigned sa_index, const int start = 0) {
    std::string zwsp;
    const unsigned len = std::min(query.size(), text.size() - sa[sa_index]);
    for (unsigned i = start; i < len; i++) {
        zwsp += text[sa[sa_index] + i];
    }
    return zwsp;
}

int anzahl(const std::vector<uint32_t> &sa, const std::string &text,
           const std::string &query, const unsigned sa_index) {
    int output = 0;
    std::string zwsp = create_suftab(sa, text, query, sa_index);
    const unsigned len = std::min(query.size(), text.size() - sa[sa_index]);
    for (unsigned i = 0; i < len; i++) {
        if (zwsp[i] != query[i]) {
            break;
        }
        output++;
    }
    return output;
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
    // defining a vector with the size of the text
    std::vector<help> a(text.size());

    const unsigned len = text.size();
    //
    for (unsigned i = 0; i < len; i++) {
        a[i] = {i, text[i], text[i + 1], len - i};

    }
    a[len - 1].letter2 = ' ';
    // sorting array by first two letters of each suftab
    std::sort(a.begin(), a.end(), help_for_sort);
    //go through each suftab until suftab i and suftab i+1 no longer have the same letters and can be clearly assigned.

    for (unsigned int i = 0; i < len - 1; i++) {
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
            std::sort(a.begin() + i, a.begin() + i + 3, help_for_sort);
            j++;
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
    std::string::size_type found = text.find(query);
    // return empty hits if query not found in text
    if (found == std::string::npos) {
        return;
    }

    if (text == query) {

        hits.push_back(0);

        return;
    }
    // return empty hits if query is empty or text
    if (text.empty() || query.empty()) {
        return;
    }

    //const int query_size = query.size();
    //const int text_size = text.size() - 1;
    double lp;
    double rp;
    ///Lp-Suche:
    if (query <= create_suftab(sa, text, query, 0)) {
        lp = 0.0;
    } else if (query > create_suftab(sa, text, query, sa.size() - 1)) {
        return;
    } else {
        double L = 0.0;
        double R = sa.size() - 1.0;
        double M;
        while (R - L > 1) {
            M = ceil((L + R) / 2.0);
            // gives the number of letter occurences between query and sa at index L
            int l = anzahl(sa, text, query, L);
            // gives the number of letter occurences between query and sa at index R
            int r = anzahl(sa, text, query, R);
            int mlr = std::min(l, r); // build mlr
            // build suftab until the mininum of the (query size, difference of the text size and sa index)
            std::string temp = create_suftab(sa, text, query, M, mlr);
            unsigned min_len = std::min(query.size(), temp.size());
            bool a = false;
            // perform the step
            for (unsigned i = 0; i < min_len; i++) {
                if (query[mlr + i] == temp[i]) {
                    a = true; // for the case if all letters of query are the same as those of temp in each iteration
                    continue;
                } else if (query[mlr + i] < temp[i]) {
                    a = false;
                    R = M;
                    break;
                } else {
                    a = false;
                    L = M;
                    break;
                }
            }
            // here we chekc the case the letters of query and temp are the same
            // so we check the size of query and text
            if (a) {
                size_t temp_len = text.size() - sa[(int) (M)];
                // if the size of temp is longer then we set R to M
                if (query.size() <= temp_len)
                    //if (query.size() <= temp.size()+mlr)
                {
                    R = M;
                } else {
                    L = M;
                }
            }
        }
        lp = R;
    }
    /// Rp-Suche:
    if (query >= create_suftab(sa, text, query, (sa.size() - 1))) {
        rp = sa.size() - 1.0;
    } else if (query < create_suftab(sa, text, query, 0)) {
        rp = 0;
    } else {
        double L = 0.0;
        double R = sa.size() - 1.0;
        double M;
        while (R - L > 1) {
            M = ceil((L + R) / 2.0);
            // gives the number of letter occurences between query and sa at index L
            int l = anzahl(sa, text, query, L);
            // gives the number of letter occurences between query and sa at index R
            int r = anzahl(sa, text, query, R);
            int mlr = std::min(l, r); // build mlr
            // build suftab until the mininum of the (query size, difference of the text size and sa index)
            std::string temp = create_suftab(sa, text, query, M, mlr);
            unsigned min_len = std::min(query.size(), temp.size());
            float zwsp = L;
            // perform the step
            for (unsigned i = 0; i < min_len; i++) {
                if (query[mlr + i] == temp[i]) {
                    L = M;
                    continue;
                } else if (query[mlr + i] > temp[i]) {
                    L = M;
                    break;
                } else {
                    R = M;
                    L = zwsp;
                    break;
                }
            }
        }
        rp = L;
    }

    const int len2 = rp - lp + 1;
    for (int i = 0; i < len2; ++i) {
        hits.push_back(sa[lp + i]);
    }

    // sorting the hits
    std::sort(hits.begin(), hits.end());
}
