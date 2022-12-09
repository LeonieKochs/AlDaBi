#include "AlignmentChallenge.h"
#include <omp.h>


/// Constructor to define the scoring scheme
Alignment::Alignment(const int match_, const int mismatch_, const int gap_) {
    match = match_;
    mismatch = mismatch_;
    gap = gap_;
}

/// compute the global aligment of all vs. all sequences and return the sum of scores
int Alignment::compute(const std::vector <std::string> &seqs, const int threads) {
    int getscore = 0;

#pragma omp parallel for num_threads(threads)
    for (unsigned x = 0; x < seqs.size(); ++x) {

        for (unsigned y = x + 1; y < seqs.size(); ++y) {

            const std::string& seq_h = seqs[x];
            const std::string& seq_v = seqs[y];
            const unsigned h_size = seq_h.size() + 1;
            const unsigned v_size = seq_v.size() + 1;
            std::vector<int> matrix_(h_size * v_size, 0);


            for (unsigned i = 1; i < h_size; ++i) {
                matrix_[i] = i * gap;

            }

            for (unsigned i = 1; i < v_size; ++i) {
                matrix_[h_size * i] = i * gap;

            }


            int score;

            for (unsigned x = 1; x < v_size; ++x) {

                for (unsigned y = 1; y < h_size; ++y) {

                    if (seq_v[x - 1] == seq_h[y - 1]) {
                        score = match;
                    } else {
                        score = mismatch;
                    }
                    //Horizontal
                    if (matrix_[x * h_size + (y - 1)] + gap > matrix_[(x - 1) * h_size + y] + gap &&
                        matrix_[x * h_size + (y - 1)] + gap > matrix_[(x - 1) * h_size + (y - 1)] + score) {

                        matrix_[x * h_size + y] = matrix_[x * h_size + (y - 1)] + gap;
                        //Vertikal
                    } else if (matrix_[(x - 1) * h_size + y] + gap > matrix_[(x - 1) * h_size + (y - 1)] + score &&
                               matrix_[(x - 1) * h_size + y] + gap >= matrix_[x * h_size + (y - 1)] + gap) {

                        matrix_[x * h_size + y] = matrix_[(x - 1) * h_size + y] + gap;
                        //Diagonal
                    } else {
                        matrix_[x * h_size + y] = matrix_[(x - 1) * h_size + (y - 1)] + score;

                    }
                }
            }


            #pragma omp atomic
            getscore += matrix_[matrix_.size() - 1];

        }
    }

    return getscore;
}
