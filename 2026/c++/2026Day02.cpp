/// \file 2026Day02.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-02.

#include <iostream>
#include <string>
#include <cassert>
#include <map>

using Problem = std::string;
using Distance = unsigned long long;
using DistanceMapping = std::map<char, std::map<char, Distance>>;

const Problem order = "roygbv";

Distance
naiveRunProgram (const Problem& prob, const DistanceMapping& distances) {
  Distance total = 0;
  char currentWaypoint = 'r';
  for (char c : prob) {
    total += distances.at(currentWaypoint).at(c);
    currentWaypoint = c;
  }
  return total;
}

DistanceMapping
buildDistanceMap () {
  DistanceMapping map {};
  for (char c1 : order) {
    map[c1] = {};
    for (char c2 : order) {
      if (c1 == c2) {
        map.at (c1)[c2] = order.length ();
      }
      else {
        map.at (c1)[c2] = (order.find (c2) + order.length () - order.find (c1)) % order.length ();
      }
    }
  }
  return map;
}

Problem
getInput () {
  Problem problem;
  std::cin >> problem;
  for (char c : problem) {
    assert (order.find(c) != order.size ());
  }
  return problem;
}

Problem
greedyLengthen (const Problem& p, const DistanceMapping& map) {
  Problem newProgram;
  std::map<char, Distance> remainingCounts;
  for (char c : order) {
    remainingCounts[c] = 0;
  }
  for (char c : p) {
    ++remainingCounts[c];
  }
  char currentWaypoint = 'r';
  while (newProgram.length () < p.length ()) {
    char longest = currentWaypoint;
    for (char c : order) {
      if (remainingCounts.at (longest) == 0) { longest = c; }
      if (remainingCounts.at (c) != 0 && map.at (currentWaypoint).at (c) > map.at (currentWaypoint).at (longest)) {
        longest = c;
      }
    }
    newProgram.push_back (longest);
    --remainingCounts[longest];
    currentWaypoint = longest;
  }
  for (char c : order) {
    assert (remainingCounts.at (c) == 0);
  }
  return newProgram;
}

int
main (int argc, char* argv[])
{
  Problem prob = getInput ();
  DistanceMapping map = buildDistanceMap ();
  std::cout << naiveRunProgram (prob, map) << "\n";
  Problem lengthened = greedyLengthen (prob, map);
  std::cout << naiveRunProgram (lengthened, map) << "\n";
  return EXIT_SUCCESS;
}

