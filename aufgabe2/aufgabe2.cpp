
#include "aufgabe2.hpp"
#include <cmath>
#include <vector>
#include <algorithm>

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
    sa.resize(text.size());
    for (uint32_t i = 0; i < text.size(); ++i) {
        sa[i] = i;
    }

    std::sort(sa.begin(), sa.end(), [&text](unsigned x, unsigned y) {
        while (x < text.size() || y < text.size()) {
            if (text[x] == text[y]) {
                if ((x + 1) == text.size()) {
                    return true;
                }
                if ((y + 1) == text.size()) {
                    return false;
                }
                ++x;
                ++y;
            } else {
                return (text[x] < text[y]);
            }
        }
        return true;
    });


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
