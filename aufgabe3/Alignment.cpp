#include "Alignment.hpp"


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

    unsigned h_size = seq_h_.size() + 1;
    unsigned v_size = seq_v_.size() + 1;
    matrix_.resize(v_size * h_size);
    traceback_.resize(v_size * h_size);


    /// Initialiasierung
    matrix_[0] = 0;
    traceback_[0] = Traceback::NONE;

    for (int i = 1; i < h_size; ++i) {
        matrix_[i] = i * gap;
        traceback_[i] = Traceback::HORIZONTAL;
    }

    for (int i = 1; i < matrix_.size(); ++i) {
        matrix_[h_size * i] = i * gap;
        traceback_[i] = Traceback::VERTICAL;
    }
    //matrix_[x * h_size + y]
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
                traceback_[x * h_size + y] = Traceback::HORIZONTAL;
            } else {
                matrix_[x * h_size + y] = matrix_[x * h_size + (y - 1)] + gap;
                traceback_[x * h_size + y] = Traceback::VERTICAL;
            }


        }
    }
    //print_vec(matrix_);
    //std::cout << matrix_.size() << std::endl;

}

/// Return the score of the alignment;
/// Throws an exception if compute(...) was not called first
int Alignment::score() const {

    if (matrix_.empty()) {
        throw std::invalid_argument("compute was not called first");
    }
    //std::cout << matrix_[matrix_.size() - 1] << std::endl;
    return matrix_[matrix_.size() - 1];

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

    a1.clear();
    a2.clear();
    gaps.clear();

    std::pair<unsigned, unsigned> tuple = {seq_v_.size(), seq_h_.size()};

    while (tuple.first != 0 && tuple.second != 0) {
        if (traceback_[tuple.first * tuple.second - 1] == Traceback::DIAGONAL) {
            a1 += seq_v_[tuple.first - 1];
            a2 += seq_h_[tuple.second - 1];
            if (seq_v_[tuple.first - 1] == seq_h_[tuple.second - 1]) {
                gaps += '|';
            } else {
                gaps += ' ';
            }
            --tuple.first;
            --tuple.second;
        } else if (traceback_[tuple.first * tuple.second - 1] == Traceback::HORIZONTAL) {
            a1 += seq_h_[tuple.second - 1];
            a2 += "-";
            gaps += " ";
            --tuple.first;
        } else if (traceback_[tuple.first * tuple.second - 1] == Traceback::VERTICAL) {
            a1 += "-";
            a2 += seq_v_[tuple.first - 1];
            gaps += " ";
            --tuple.second;
        }
    }
    std::reverse(a1.begin(), a1.end());
    std::reverse(a2.begin(), a2.end());
    std::reverse(gaps.begin(), gaps.end());

    //std::cout << a1 << std::endl;
    //std::cout << gaps << std::endl;
    //std::cout << a2 << std::endl;



}
/*
int main() {
    //Alignment a("AACT", "AACTG");
    Alignment a("AATCG", "AACG");
    a.compute(3, -4, -6);
    a.score();
    std::string a1, a2, gaps;
    a.getAlignment(a1, gaps, a2);


}
*/