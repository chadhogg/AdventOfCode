/// \file 2026Day07.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-07.

#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <set>
#include <map>
#include <algorithm>

using Description = std::string;
using Number = long;
using Coordinate = std::pair<Number, Number>;

struct Problem {
  std::map<Description, Coordinate> exacts;
  std::map<Description, std::set<std::pair<Description, Coordinate>>> offsets;
  std::map<Description, std::set<std::pair<Description, Description>>> betweens;
};


Problem
getInput () {
  Problem prob;
  std::string line;
  while (std::getline (std::cin, line)) {
    char s1[1024], s2[1024], s3[1024];
    long l1, l2;
    if (std::sscanf (line.c_str (), "%1023s is at %ld,%ld", s1, &l1, &l2) == 3) {
      assert (prob.exacts.count (s1) == 0);
      prob.exacts[s1] = {l1, l2};
    }
    else if (std::sscanf (line.c_str (), "%1023s is %ld,%ld from %1023s", s1, &l1, &l2, s2) == 4) {
      if (prob.offsets.count (s1) == 0) { prob.offsets[s1] = {}; }
      prob.offsets[s1].insert ({s2, {l1, l2}});
    }
    else if (std::sscanf (line.c_str (), "%1023s is between %1023s and %1023s", s1, s2, s3) == 3) {
      if (prob.betweens.count (s1) == 0) { prob.betweens[s1] = {}; }
      prob.betweens[s1].insert ({s2, s3});
    }
    else {
      assert (false);
    }
  }
  return prob;
}

int
main (int argc, char* argv[])
{
  Problem prob = getInput ();

  return EXIT_SUCCESS;
}

