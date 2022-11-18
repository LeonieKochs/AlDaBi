#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>

#include "aufgabe2.hpp"

using namespace std;

int main(int argc, const char* argv[]) {

  std::vector<uint32_t> sa;

  if (argc == 2)
  {
    string text = argv[1];
    construct(sa, text);
    if(sa.empty())
    {
      return 0;
    }
    for (unsigned int i = 0; i < sa.size(); ++i)
    {
      std::cout << sa[i] <<"\n";
    }
  }

  else if (argc > 2)
  {
    std::vector<uint32_t> hits;
    string wort;
    string text = argv[1];
    construct(sa, text);
    if (sa.empty())
    {
      return 0;
    }
    for (int j = 2; j < argc; ++j)
    {
      wort = argv[j];
      find(wort, sa, text, hits);
      cout << wort << ": ";
      for (unsigned l = 0; l < hits.size() && hits.size() != 0; ++l)
      {
        cout << hits[l] << " ";
      }
      std::cout << "\n";
    }

  }
  else
  {
    std::cout << " false input " << "\n";
    return 1;
  }

  return 0;
}
