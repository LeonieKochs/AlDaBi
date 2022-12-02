#pragma once

#include <string>
#include <vector>
#include <iostream>

// additional includes can go here:
// ...


class Alignment {
public:
    // DO NOT CHANGE THE PUBLIC INTERFACE!

    /// This makes the default constructor private
    /// i.e. an object of the class can only be created with sequences (see below)
    Alignment() = delete;  // no NOT implement this function. Just leave it as is.

    /// Constructor with two sequences
    /// Makes an internal copy of the sequences.
    Alignment(const std::string &seq_v, const std::string &seq_h);

    /// Compute the aligment (i.e. score and traceback)
    /// given the three alignment parameters match, mismatch and gap.
    /// If local_align == true, compute the local Smith-Waterman (SW) alignment (extra points), or throw
    /// an exception if your implementation does not support SW.
    void compute(const int match, const int mismatch, const int gap, const bool local_align = false);

    /// Return the score of the alignment;
    /// Throws an exception if compute(...) was not called first
    int getScore() const;

    /// Output alignment into three strings.
    /// Gaps are denoted as '-' in sequences.
    /// The gap-string uses '|' (match) and ' ' (mismatch/gap).
    /// Note: all strings are equal in size
    /// e.g.
    /// a1:   "IMISSMISSIS-SIPPI-"
    /// gaps: " |   ||||||  |||| "
    /// a2:   "-M--YMISSISAHIPPIE"
    /// , where a1 corresponds to seq1, etc.
    /// Throws an exception if compute(...) was not called first
    void getAlignment(std::string &a1, std::string &gaps, std::string &a2) const;

private:
    // add your private functions and member variables here
    // ...

    void initializeNW(const int gap, const unsigned v_size, const unsigned h_size);

    void initializeSW(const int gap, const unsigned v_size, const unsigned h_size);

    void recurrentNW(const int match, const int mismatch, const int gap, const unsigned v_size, const unsigned h_size);

    void recurrentSW(const int match, const int mismatch, const int gap, const unsigned v_size, const unsigned h_size);

    void getAlignmentNW(std::string &a1, std::string &gaps, std::string &a2);

    void getAlignemtSW(std::string &a1, std::string &gaps, std::string &a2);

    enum class Traceback {
        DIAGONAL,
        HORIZONTAL,
        VERTICAL,
        NONE
    };

    std::string seq_h_;
    std::string seq_v_;
    std::vector<int> matrix_;
    std::vector<Traceback> traceback_;
    int max_index_ = 0;
    bool local_;
    std::pair<unsigned, unsigned> sw_coordiantes_;

    void print_vec(std::vector<int> vec) {
        for (auto c: vec) {
            std::cout << c << " ";
        }
        std::cout << std::endl;
    }

};