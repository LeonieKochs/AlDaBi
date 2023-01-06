#include "QGramIndex.hpp"
#include "a5_util.hpp"
#include <stdexcept>
#include <iostream>

/**
     @brief Constructor: build up a q-gram index from @p text.

     Internally, @p text is stored as const reference (const std::string& ),
     i.e. make sure the text does not go out of scope as long as the class object is used.

     The index is build immediately.

     @param text The sequence (genome, ...) to be indexed
     @param q Length of q-gram (from 1 to 13).
     @throws std::invalid_argument("Invalid q!") unless: 1 <= q <= 13
    */
QGramIndex::QGramIndex(const std::string &text, const uint8_t q) :
        text_(text),
        q_(q) {

    if (q < 1 or q > 13) {
        throw std::invalid_argument("Invalid q!");
    }

    dir.resize(pow_(4, q));
    suftab_.resize(text.size() - q + 1);
    //std::vector<uint32_t> dir(pow_(4, q));

    //std::cout << suftab_.size() << std::endl;
    uint32_t x = hash(text.substr(0, q));
    ++dir[x];
    for (unsigned j = 0; j < (text.size() - q); ++j) {
        //std::cout << text.substr(j + 1, q) << " " << hashNext(x, text[j + q]) << std::endl;
        x = hashNext(x, text[j + q]);
        ++dir[x];
    }


    for (unsigned y = 1; y < dir.size(); ++y) {
        dir[y] += dir[y - 1];
    }

    //std::vector<uint32_t> suftab(text.size() - q + 1);

    uint32_t z = hash(text.substr(0, q));
    --dir[z];
    suftab_[dir[z]] = 0;
    for (unsigned j = 0; j < (text.size() - q); ++j) {
        z = hashNext(z, text[j + q]);

        --dir[z];
        suftab_[dir[z]] = j + 1;
        /*
        std::cout << "dir[z] = " << dir[z] << std::endl;
        for(auto c: suftab_)
        {
            std::cout << c << " ";
        }
        std::cout << std::endl;
        */
    }


    //std::cout << "du hast das komplett Ziel erreicht" << std::endl;

}

/**
  @brief Returns the text.

  @return the full text
*/
const std::string &QGramIndex::getText() const {
    return text_;
}

/**
  @brief Returns a vector of indices into text, where the q-gram with hash @p h occurs.

  The vector might be empty, if the q-gram does not exist, i.e. empty range within the suffix array.
  The hash value must be within [0...|SIGMA|^q), otherwise an exception is thrown.

  @note The indices are in reverse order of occurrence in the text, or might be even "unordered"
  when OpenMP multithreading is used.

  @param h Hash value of the q-gram
  @return Vector of hits (indices into text)
  @throws std::invalid_argument("Invalid hash!"); if h is outside of valid hash values
*/
std::vector<uint32_t> QGramIndex::getHits(const uint32_t h) const {

    if (h >= pow_(4, getQ())) {
        throw std::invalid_argument("Invalid hash!");
    }
    std::vector<uint32_t> hits;
    /*
    std::cout << "suftab = ";
    for(auto c:suftab_)
    {
        std::cout << c << " ";
    }
    std::cout << std::endl;
    std::cout << "dir = ";
    for(auto c:dir)
    {
        std::cout << c << " ";
    }
    std::cout << std::endl;
    */
    if (h == dir.size() - 1) {
        for (unsigned i = dir[h]; i < suftab_.size(); ++i) {
            hits.push_back(suftab_[dir[h] + i]);
        }
    } else {
        for (unsigned i = 0; i < (dir[h + 1] - dir[h]); ++i) {
            hits.push_back(suftab_[dir[h] + i]);
        }
    }

    return hits;

}


/**
  @brief Get the length of q-grams, i.e. 'q'.
*/
uint8_t QGramIndex::getQ() const {
    return q_;
}

/**
  @brief Compute a full hash for a given q-gram.

  Warning: use this function only when absolutely needed! Prefer hashNext() when possible!

  @param qgram A q-gram; must have size 'q'
  @return hash value of @p qgram
  @throws std::invalid_argument("Invalid q-gram. Wrong length!"); if qgram.size() != q

*/
uint32_t QGramIndex::hash(const std::string &qgram) const {


    if (qgram.size() != q_) {
        throw std::invalid_argument("Invalid q-gram. Wrong length!");
    }


    uint32_t hashValue = 0;
    for (const auto &c: qgram) {
        hashValue <<= 2;
        hashValue |= ordValue(c);
    }
    return hashValue;
}

/**
   @brief Returns the next rolling hash for given new character and previous hash (of previous q-gram).

   The first character going out-of-scope is removed internally by bitmasking (i.e. no need to specify it).

   @param prev_hash Previous hash value
   @param new_pos new character (last position of current q-gram)
   @return The updated hash value
*/
uint32_t QGramIndex::hashNext(const uint32_t prev_hash, const char new_pos) const {


    uint32_t hashValue = prev_hash * 4;
    unsigned mask = ~0 << 2 * getQ();

    hashValue &= ~mask;

    hashValue |= ordValue(new_pos);
    return hashValue;

}
/*
using namespace std;

int main() {
    std::string s = "ACCGTCGTC";

    QGramIndex qgi2(s, 2);

    std::vector<uint32_t> a = qgi2.getHits(6);
    std::cout << a.size() << std::endl;
    for(auto c: a)
    {
        cout << c << " ";
    }
    cout << endl;

}
*/