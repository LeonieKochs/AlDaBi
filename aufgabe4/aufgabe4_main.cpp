#include "BLAST_Neighborhood.hpp"
#include "iostream"
#include "a4_util.h"
#include "omp.h"
#include <stdexcept>
/*
 * struct NHResult {
    std::string infix;
    std::vector<std::pair<std::string, int> > neighbors;
};
 */

int main(int argc, const char *argv[]) {
    if (argc == 6) {
        std::string query = argv[1];
        const char* matrix = argv[2];
        int word_size = atoi(argv[3]);
        int score_threshold = atoi(argv[4]);
        int threads = atoi(argv[5]);
        ScoreMatrix m;
        m.load(matrix);

        BLAST_Neighborhood nh;

        double t_wall = -omp_get_wtime();
        std::vector<NHResult> r2 = nh.generateNeighborhood(query, m, word_size, score_threshold, threads);
        t_wall += omp_get_wtime(); // Wall clock time
        for (const auto &x: r2) {

            std::cout << x.infix << ": ";

            for (const auto &neighbor: x.neighbors) {

                std::cout << "(" << neighbor.first << ", " << neighbor.second << ") ";
            }
            std::cout << std::endl;
        }
        std::cout << "time: " << t_wall << "s" << std::endl;
    }
    else
    {
        throw std::invalid_argument("you have to give us 6 arguments");
    }
    return 0;
}