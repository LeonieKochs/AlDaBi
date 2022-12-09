#include "AlignmentChallenge.h"
#include <stdexcept>
#include <omp.h>
#include <iostream>
/// Constructor to define the scoring scheme
Alignment::Alignment(const int match, const int mismatch, const int gap)
{
    match_ = match;
    mismatch_ = mismatch;
    gap_ = gap;
}
  
  /// compute the global aligment of all vs. all sequences and return the sum of scores
  int Alignment::compute(const std::vector<std::string>& seqs, const int threads)
  {
    int score = 0;

    #pragma omp parallel for num_threads(threads)
    for(unsigned x = 0; x < seqs.size(); ++x)
    {
        
        for(unsigned y = x + 1; y < seqs.size(); ++y)
        {
            std::vector<int> matrix_;
            const std::string seq_h = seqs[x];
            const std::string seq_v = seqs[y];
            const unsigned h_size = seq_h.size() + 1;
            const unsigned v_size = seq_v.size() + 1;
            matrix_.resize(v_size * h_size);

            initializeNW(matrix_, gap_, v_size, h_size);
            recurrentNW(matrix_, match_, mismatch_, gap_, seq_v, seq_h, v_size, h_size);
            #pragma omp critical
            {
                score += getScore(matrix_);
            }
        }
    }
    return score;
  }


void Alignment::initializeNW(std::vector<int>& matrix_, const int& gap, const unsigned& v_size, const unsigned& h_size){
    matrix_[0] = 0;
    

    for (unsigned i = 1; i < h_size; ++i) {
        matrix_[i] = i * gap;
        
    }

    for (unsigned i = 1; i < v_size; ++i) 
    {
        matrix_[h_size * i] = i * gap;
        
    }
}

void Alignment::recurrentNW(std::vector<int>& matrix_, const int& match, const int& mismatch, const int& gap, const std::string& seq_v, const std::string& seq_h,
                            const unsigned& v_size, const unsigned& h_size) {

    int score;
    for (unsigned x = 1; x < v_size; ++x) {

        for (unsigned y = 1; y < h_size; ++y) {

            if (seq_v[x - 1] == seq_h[y - 1]) {
                score = match;
            }
            else
            {
                score = mismatch;
            }

            if (matrix_[(x - 1) * h_size + (y - 1)] + score >= matrix_[(x - 1) * h_size + y] + gap &&
                matrix_[(x - 1) * h_size + (y - 1)] + score >= matrix_[x * h_size + (y - 1)] + gap) 
            {

                matrix_[x * h_size + y] = matrix_[(x - 1) * h_size + (y - 1)] + score;
                
            } 
            else if (matrix_[(x - 1) * h_size + y] + gap > matrix_[(x - 1) * h_size + (y - 1)] + score &&
                       matrix_[(x - 1) * h_size + y] + gap >= matrix_[x * h_size + (y - 1)] + gap) 
            {

                matrix_[x * h_size + y] = matrix_[(x - 1) * h_size + y] + gap;
                
            } 
            else 
            {
                matrix_[x * h_size + y] = matrix_[x * h_size + (y - 1)] + gap;
                
            }
        }
    }
}


int Alignment::getScore(std::vector<int>& matrix_) const {
    return matrix_[matrix_.size() - 1];
}