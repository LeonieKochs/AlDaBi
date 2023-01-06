#include "AlignmentChallenge.h"
#include <omp.h>


/// Constructor to define the scoring scheme
Alignment::Alignment(const int match, const int mismatch, const int gap) {
    match_ = match;
    mismatch_ = mismatch;
    gap_ = gap;
}

/// compute the global aligment of all vs. all sequences and return the sum of scores
int Alignment::compute(const std::vector<std::string> &seqs, const int threads) {
    return my_private_compute_(seqs, threads);
}

int Alignment::my_private_compute_(const std::vector<std::string> &seqs, const int threads) const {


    int getscore = 0;

#pragma omp parallel for num_threads(threads)
    for (unsigned i = 0; i < seqs.size(); ++i) {

        for (unsigned j = i + 1; j < seqs.size(); ++j) {

            const std::string &seq_h = seqs[i];
            const std::string &seq_v = seqs[j];
            const unsigned h_size = seq_h.size() + 1;
            const unsigned v_size = seq_v.size() + 1;
            std::vector<int> matrix_(h_size * v_size, 0);


            for (unsigned t = 1; t < h_size; ++t) {
                matrix_[t] = t * gap_;

            }

            for (unsigned z = 1; z < v_size; ++z) {
                matrix_[h_size * z] = z * gap_;

            }
            int score;
            for (unsigned x = 1; x < v_size; ++x) {
                for (unsigned y = 1; y < h_size; ++y) {

                    if (seq_v[x - 1] != seq_h[y - 1]) {
                        score = mismatch_;
                    } else {
                        score = match_;
                    }
                    matrix_[x * h_size + y] = std::max(matrix_[x * h_size + (y - 1)] + gap_,
                                                       std::max(matrix_[(x - 1) * h_size + y] + gap_,
                                                                matrix_[(x - 1) * h_size + (y - 1)] + score));
                }
            }
#pragma omp atomic
            getscore += matrix_[matrix_.size() - 1];

        }
    }

    return getscore;
}
