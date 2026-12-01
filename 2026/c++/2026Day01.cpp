/// \file 2026Day01.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-01.

#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using ID = int;
using Count = long long;
using Problem = std::vector<ID>;

Problem
getInput () {
  Problem problem;
  ID token;
  while (std::cin >> token) {
    problem.push_back (token);
  }
  return problem;
}

std::map<ID, Count>
computeCounts (const Problem& prob) {
  std::map<ID, Count> counts;
  for (ID x : prob) {
    if (counts.count (x) == 0) { counts[x] = 0; }
    ++counts[x];
  }
  return counts;
}

std::vector<ID>
orderByFrequency (const std::map<ID, Count>& counts) {
  std::vector<ID> ordered;
  for (auto pair : counts) { ordered.push_back (pair.first); }
  std::sort (ordered.begin (), ordered.end (), 
  [counts](ID a, ID b) {
    return counts.at(a) >= counts.at(b);
  });
  return ordered;
}

int
main (int argc, char* argv[])
{
  Problem prob = getInput ();
  std::map<ID, Count> counts = computeCounts (prob);
  std::vector<ID> ordered = orderByFrequency (counts);
  std::cout << ordered[0] * ordered[1] * ordered[2] << "\n";
  std::cout << ordered[ordered.size () - 1] * ordered[ordered.size () - 2] * ordered[ordered.size () - 3] << "\n";
  return EXIT_SUCCESS;
}

