/// \file 2026Day06.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-06.

#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <set>
#include <map>

using Light = long;
using Wire = std::pair<Light, Light>;

struct Graph {
  std::set<Light> lights;
  std::map<Light, std::set<Light>> wires;
};

using Problem = Graph;

Problem
getInput () {
  Problem prob;
  std::string line;
  while (std::getline (std::cin, line)) {
    size_t hyphenIndex = line.find ('-');
    assert (hyphenIndex < line.size ());
    std::string source = line.substr (0, hyphenIndex);
    std::string destinations = line.substr (hyphenIndex + 1);
    for (char c : source) {
      assert (isdigit (c));
    }
    Light sourceNum = std::stol (source);
    prob.lights.insert (sourceNum);
    if (prob.wires.count (sourceNum) == 0) { prob.wires[sourceNum] = {}; }
    size_t commaIndex = destinations.find (',');
    std::set<std::string> destStrs;
    while (commaIndex < destinations.size ()) {
      std::string destination = destinations.substr (0, commaIndex);
      destinations = destinations.substr (commaIndex + 1);
      destStrs.insert (destination);
      commaIndex = destinations.find (',');
    }
    destStrs.insert (destinations);
    for (const std::string& s : destStrs) {
      for (char c : s) {
        assert (isdigit (c));
      }
      Light destinationNum = std::stol (s);
      prob.lights.insert (destinationNum);
      if (prob.wires.count (destinationNum) == 0) { prob.wires[destinationNum] = {}; }
      prob.wires[sourceNum].insert (destinationNum);
      prob.wires[destinationNum].insert (sourceNum);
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

