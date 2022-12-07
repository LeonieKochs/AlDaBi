#include "BLAST_Neighborhood.hpp"
#include <stdexcept>
#include <iostream>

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

    if (threads != 1) {
        throw std::invalid_argument("threads != 1");
    }
    std::vector<NHResult> neighbors;

    const std::string alphabet = "ACDEFGHIKLMNPQRSTVWY";

    const unsigned query_size = query.size();
    neighbors.resize(query_size - word_size + 1);
    for (unsigned i = 0; i < query_size - word_size + 1; ++i) {
        neighbors[i].infix = query.substr(i, word_size);
        //std::cout << query.substr(i,word_size) << std::endl;
        if (!check_score(neighbors[i].infix, matrix, score_threshold)) {
            continue;
        }
        for (unsigned x = 0; x < neighbors[i].infix.size(); ++x) {

        }
    }

    return neighbors;
}

/*
int main() {

    BLAST_Neighborhood b;
    ScoreMatrix scoreMatrix;
    try {
        scoreMatrix.load("blosum62");
    }
    catch (IOException e) {
        std::cout << "Es hat nicht geklappt" << std::endl;
    }

    b.generateNeighborhood("AAHILNMY", scoreMatrix, 3, 14, 1);
}
*/
