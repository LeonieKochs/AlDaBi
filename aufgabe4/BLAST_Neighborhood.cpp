#include "BLAST_Neighborhood.hpp"
#include <stdexcept>




/**
     Berechnet die BLAST Nachbarschaft fuer eine Query.

     @param query           Die Eingabesequenz, welche in Infixe der Länge @p word_size zerlegt wird
     @param matrix          Die Scoring-Matrix fuer das Berechnen der Nachbarschaft
     @param word_size       Die zu verwendende Wortgroesse
     @param score_threshold Der minimale Score den ein Wort haben muss um zur Nachbarschaft zugehoeren
     @param threads         Die Anzahl der Threads die verwendet werden sollen
     @return Die Nachbarschaften der Query-Infixe, sortiert nach Position der Infixe in Query (d.h. 1. Infix, 2. Infix, ...).
	         Die Nachbarschaft jedes Infixes ist alphabetisch sortiert.
     @throw Wirft eine Exception, wenn @p threads != 1 ist (ohne Zusatzaufgabe), bzw <= 0 (mit Zusatzaufgabe)
    */
std::vector<NHResult> BLAST_Neighborhood::generateNeighborhood(const std::string &query,
                                                               const ScoreMatrix &matrix,
                                                               const int word_size,
                                                               const int score_threshold,
                                                               const int threads) {

    if (threads < 1) {
        throw std::invalid_argument("threads != 1");
    }
    if (word_size > int(query.size())) {
        std::vector<NHResult> empty_output;
        return empty_output;
    }
    const std::string alphabet = "ACDEFGHIKLMNPQRSTVWY";

    std::vector<NHResult> nh_result(query.size() - word_size + 1);

    const unsigned query_size = query.size();
    nh_result.resize(query_size - word_size + 1);


#pragma omp parallel for num_threads(threads)

    for (unsigned i = 0; i < query_size - word_size + 1; ++i) {

        nh_result[i].infix = query.substr(i, word_size);
        if (check_score(nh_result[i].infix, matrix, score_threshold)) {
            continue;
        }
        const std::vector<std::string> all_permutations = permutations(word_size, alphabet);

        for(const auto& neighbor : all_permutations)
        {
            int score = 0;
            for (unsigned x=0; x < neighbor.size(); ++x) {
                score += matrix.score(neighbor[x], nh_result[i].infix[x]);
            }
            if(score >= score_threshold)
            {
                nh_result[i].neighbors.emplace_back(neighbor, score);
            }
        }


    }

    return nh_result;
}



