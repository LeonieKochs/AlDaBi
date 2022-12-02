/*
#include "Alignment.hpp"
#include <iostream>

int main(int argc, const char* argv[])
{
    if (argc == 3){

        std::string seq1 = argv[1];
        std::string seq2 = argv[2];
        Alignment a(seq1, seq2);
        a.compute(3,-1,-2, false);
        std::string a1, a2, gaps;
        a.getAlignment(a1,gaps,a2);
        std::cout << a1 << std::endl;
        std::cout << gaps << std::endl;
        std::cout << a2 << std::endl;
        std::cout << "score: " << a.getScore() << std::endl;
    }
    else if (argc == 6){
        std::string seq1 = argv[1];
        std::string seq2 = argv[2];
        int matches = atoi(argv[3]);
        int mismatches = atoi(argv[4]);
        int gap = atoi(argv[5]);

        Alignment a(seq1, seq2);
        a.compute(matches, mismatches, gap,false);
        std::string a1, a2, gaps;
        a.getAlignment(a1,gaps,a2);
        std::cout << a1 << std::endl;
        std::cout << gaps << std::endl;
        std::cout << a2 << std::endl;
        std::cout << "score: " << a.getScore() << std::endl;
    }
    else if(argc == 7)
    {
        std::string seq1 = argv[1];
        std::string seq2 = argv[2];
        int matches = atoi(argv[3]);
        int mismatches = atoi(argv[4]);
        int gap = atoi(argv[5]);

        Alignment a(seq1, seq2);
        a.compute(matches, mismatches, gap,true);
        std::string a1, a2, gaps;
        a.getAlignment(a1,gaps,a2);
        std::cout << a1 << std::endl;
        std::cout << gaps << std::endl;
        std::cout << a2 << std::endl;
        std::cout << "score: " << a.getScore() << std::endl;

    }
    else
    {
        return 1;
    }


}
*/