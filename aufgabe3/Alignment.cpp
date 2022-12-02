#include "Alignment.hpp"
#include <algorithm>
#include <stdexcept>


/// Constructor with two sequences
/// Makes an internal copy of the sequences.
Alignment::Alignment(const std::string &seq_v, const std::string &seq_h) {
    seq_h_ = seq_h;
    seq_v_ = seq_v;
    matrix_ = {};
    traceback_ = {};

}

/// Compute the aligment (i.e. score and traceback)
/// given the three alignment parameters match, mismatch and gap.
/// If local_align == true, compute the local Smith-Waterman (SW) alignment (extra points), or throw
/// an exception if your implementation does not support SW.
void Alignment::compute(const int match, const int mismatch, const int gap, const bool local_align) {

    local_ = local_align;
    matrix_.clear();
    traceback_.clear();
    unsigned h_size = seq_h_.size() + 1;
    unsigned v_size = seq_v_.size() + 1;
    matrix_.resize(v_size * h_size);
    traceback_.resize(v_size * h_size);


    if (!local_align) {
        initializeNW(gap, v_size, h_size);
        recurrentNW(match, mismatch, gap, v_size, h_size);
    } else {
        initializeSW(gap, v_size, h_size);
        recurrentSW(match, mismatch, gap, v_size, h_size);
    }



    //print_vec(matrix_);
    //std::cout << matrix_.size() << std::endl;

}

/// Return the score of the alignment;
/// Throws an exception if compute(...) was not called first
int Alignment::getScore() const {

    if (matrix_.empty()) {
        throw std::invalid_argument("compute was not called first");
    }
    if(!local_)
    {
        //std::cout << matrix_[matrix_.size() - 1] << std::endl;
        return matrix_[matrix_.size() - 1];
    }
    else
    {
        //std::cout << matrix_[max_index_] << std::endl;
        return matrix_[max_index_];
    }


}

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
void Alignment::getAlignment(std::string &a1, std::string &gaps, std::string &a2) const {

    if (matrix_.empty()) {
        throw std::invalid_argument("compute(...) was not called first");
    }

    a1.clear();
    a2.clear();
    gaps.clear();

    if (!local_) {
        std::pair<unsigned, unsigned> tuple = {seq_v_.size() + 1, seq_h_.size() + 1};
        int x = 1;
        while (tuple.first != 0 && tuple.second - x + 1 != 0) {
            if (traceback_[tuple.first * tuple.second - x] == Traceback::DIAGONAL) {
                a2 += seq_h_[tuple.second - x - 1];
                a1 += seq_v_[tuple.first - 2];
                if (seq_v_[tuple.first - 2] == seq_h_[tuple.second - x - 1]) {
                    gaps += '|';
                } else {
                    gaps += ' ';
                }
                --tuple.first;
                ++x;
            } else if (traceback_[tuple.first * tuple.second - x] == Traceback::HORIZONTAL) {
                a2 += seq_h_[tuple.second - x - 1];
                a1 += "-";
                gaps += " ";
                ++x;
            } else if (traceback_[tuple.first * tuple.second - x] == Traceback::VERTICAL) {
                a2 += "-";
                a1 += seq_v_[tuple.first - 2];
                gaps += " ";
                --tuple.first;
            } else {
                break;
            }
        }
    } else {
        //std::pair<unsigned, unsigned> tuple = {seq_v_.size() + 1, seq_h_.size() + 1};
        std::pair<unsigned, unsigned> tuple = {sw_coordiantes_.first, sw_coordiantes_.second};
        unsigned max_index = max_index_;
        //int x = 1;
        //tuple.first != 0 && tuple.second - x + 1 != 0
        while (matrix_[max_index] != 0) {
            if (traceback_[max_index] == Traceback::DIAGONAL) {
                a2 += seq_h_[tuple.second];
                a1 += seq_v_[tuple.first];
                if (seq_v_[tuple.first] == seq_h_[tuple.second]) {
                    gaps += '|';
                } else {
                    gaps += ' ';
                }
                --tuple.first;
                --tuple.second;
                max_index -= (seq_h_.size() + 2);
            } else if (traceback_[max_index] == Traceback::HORIZONTAL) {
                a2 += seq_h_[tuple.second];
                a1 += "-";
                gaps += " ";
                --tuple.second;
                --max_index;
            } else if (traceback_[max_index] == Traceback::VERTICAL) {
                a2 += "-";
                a1 += seq_v_[tuple.first];
                gaps += " ";
                tuple.first -= 1;
                max_index -= (seq_h_.size() + 1);
            } else {
                break;
            }
        }
    }


    std::reverse(a1.begin(), a1.end());
    std::reverse(a2.begin(), a2.end());
    std::reverse(gaps.begin(), gaps.end());


    std::cout << a1 << std::endl;
    std::cout << gaps << std::endl;
    std::cout << a2 << std::endl;

}

void Alignment::initializeNW(const int gap, const unsigned v_size, const unsigned h_size) {
    matrix_[0] = 0;
    traceback_[0] = Traceback::NONE;

    for (int i = 1; i < h_size; ++i) {
        matrix_[i] = i * gap;
        traceback_[i] = Traceback::HORIZONTAL;
    }

    for (int i = 1; i < v_size; ++i) {
        matrix_[h_size * i] = i * gap;
        traceback_[h_size * i] = Traceback::VERTICAL;
    }
}

void Alignment::recurrentNW(const int match, const int mismatch, const int gap, const unsigned v_size,
                            const unsigned h_size) {

    int score;
    for (unsigned x = 1; x < v_size; ++x) {

        for (unsigned y = 1; y < h_size; ++y) {

            if (seq_v_[x - 1] == seq_h_[y - 1]) {
                score = match;
            } else {
                score = mismatch;
            }

            if (matrix_[(x - 1) * h_size + (y - 1)] + score >= matrix_[(x - 1) * h_size + y] + gap &&
                matrix_[(x - 1) * h_size + (y - 1)] + score >= matrix_[x * h_size + (y - 1)] + gap) {

                matrix_[x * h_size + y] = matrix_[(x - 1) * h_size + (y - 1)] + score;
                traceback_[x * h_size + y] = Traceback::DIAGONAL;

            } else if (matrix_[(x - 1) * h_size + y] + gap > matrix_[(x - 1) * h_size + (y - 1)] + score &&
                       matrix_[(x - 1) * h_size + y] + gap >= matrix_[x * h_size + (y - 1)] + gap) {

                matrix_[x * h_size + y] = matrix_[(x - 1) * h_size + y] + gap;
                traceback_[x * h_size + y] = Traceback::VERTICAL;
            } else {
                matrix_[x * h_size + y] = matrix_[x * h_size + (y - 1)] + gap;
                traceback_[x * h_size + y] = Traceback::HORIZONTAL;
            }


        }

    }
}

void Alignment::initializeSW(const int gap, const unsigned int v_size, const unsigned int h_size) {

    matrix_[0] = 0;
    traceback_[0] = Traceback::NONE;

    for (int i = 1; i < h_size; ++i) {
        matrix_[i] = 0;
        traceback_[i] = Traceback::NONE;
    }

    for (int i = 1; i < v_size; ++i) {
        matrix_[h_size * i] = 0;
        traceback_[h_size * i] = Traceback::NONE;
    }

}

void Alignment::recurrentSW(const int match, const int mismatch, const int gap, const unsigned int v_size,
                            const unsigned int h_size) {

    int score;
    for (unsigned x = 1; x < v_size; ++x) {

        for (unsigned y = 1; y < h_size; ++y) {

            if (seq_v_[x - 1] == seq_h_[y - 1]) {
                score = match;
            } else {
                score = mismatch;
            }

            if (matrix_[(x - 1) * h_size + (y - 1)] + score >= matrix_[(x - 1) * h_size + y] + gap &&
                matrix_[(x - 1) * h_size + (y - 1)] + score >= matrix_[x * h_size + (y - 1)] + gap &&
                matrix_[(x - 1) * h_size + (y - 1)] + score > 0) {

                matrix_[x * h_size + y] = matrix_[(x - 1) * h_size + (y - 1)] + score;
                traceback_[x * h_size + y] = Traceback::DIAGONAL;

            } else if (matrix_[(x - 1) * h_size + y] + gap > matrix_[(x - 1) * h_size + (y - 1)] + score &&
                       matrix_[(x - 1) * h_size + y] + gap >= matrix_[x * h_size + (y - 1)] + gap &&
                       matrix_[(x - 1) * h_size + y] + gap > 0) {

                matrix_[x * h_size + y] = matrix_[(x - 1) * h_size + y] + gap;
                traceback_[x * h_size + y] = Traceback::VERTICAL;

            } else if (matrix_[x * h_size + (y - 1)] + gap > matrix_[(x - 1) * h_size + (y - 1)] + score &&
                       matrix_[x * h_size + (y - 1)] + gap >= matrix_[(x - 1) * h_size + y] &&
                       matrix_[x * h_size + (y - 1)] + gap > 0) {

                matrix_[x * h_size + y] = matrix_[x * h_size + (y - 1)] + gap;
                traceback_[x * h_size + y] = Traceback::HORIZONTAL;
            } else {
                matrix_[x * h_size + y] = 0;
                traceback_[x * h_size + y] = Traceback::NONE;
            }

            if (matrix_[x * h_size + y] > matrix_[max_index_]) {
                max_index_ = x * h_size + y;
                sw_coordiantes_.first = x - 1;
                sw_coordiantes_.second = y - 1;
            }
        }
    }
}



/*
int main() {
    //Alignment a("AACT", "AACTG");
    Alignment a("XMERTX", "YMAERTY");
    a.compute(3, -4, -1, true);
    a.getScore();
    std::string a1, a2, gaps;
    a1 = "mert";
    a2 = "leonie";
    gaps = "sophie";
    a.getAlignment(a1, gaps, a2);
}
*/


/*
        MISSISS--IPPI
        ||||| |  ||||
        MISSI-SAHIPPI
        score:27
        */