/// \file 2026Day04.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-04.

#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <set>

using Barcode = std::string;
using Problem = std::vector<Barcode>;
using InstructionCount = unsigned long;

const Barcode COLORS = "roygbv";
const char UNDETERMINED = '?';

Problem
getInput () {
  Problem problem;
  std::string line;
  while (std::getline (std::cin, line)) {
    problem.push_back (line);
  }
  for (size_t row = 0; row < problem.size (); ++row) {
    for (char c : problem[row]) {
      assert (COLORS.find (c) != COLORS.length () || c == UNDETERMINED);
    }
  }
  return problem;
}

bool
matches (const Barcode& code, const Barcode& prefix) {
  for (size_t codeIndex = 0; codeIndex < code.size (); ++codeIndex) {
    size_t prefixIndex = codeIndex % prefix.size ();
    if (code.at (codeIndex) != UNDETERMINED
    && code.at (codeIndex) != prefix.at (prefixIndex)) {
      return false;
    }
  }
  return true;
}

size_t
firstFailure (const Barcode& code, const Barcode& prefix) {
  for (size_t codeIndex = 0; codeIndex < code.size (); ++codeIndex) {
    size_t prefixIndex = codeIndex % prefix.size ();
    if (code.at (codeIndex) != UNDETERMINED
    && code.at (codeIndex) != prefix.at (prefixIndex)) {
      return codeIndex;
    }
  }
  return code.size ();
}

Barcode
bruteForceOptimize (const Barcode& code) {
  Barcode best = code;
  std::vector<Barcode> frontier;
  frontier.push_back ({});
  while (!frontier.empty ()) {
    Barcode current = frontier.back ();
    frontier.pop_back ();
    if (best.size () < current.size () + 1) { continue; }
    std::string options;
    if (code.at (current.size ()) == UNDETERMINED) {
      options = COLORS;
    }
    else {
      options += code.at (current.size ());
    }
    for (char c : options) {
      Barcode next = current + c;
      size_t failureIndex = firstFailure (code, next);
      if (failureIndex == code.size ()) {
        best = next;
      }
      else if (failureIndex >= next.size ()) {
        frontier.push_back (next);
      }
    }
  }
  return best;
}

Barcode
smarterOptimize (const Barcode& code) {
  //std::cout << code << ": ";
  for (size_t length = 1; length < code.size (); ++length) {
    bool good = true;
    Barcode pattern;
    for (size_t patternIndex = 0; patternIndex < length; ++patternIndex) {
      std::set<char> chars;
      for (size_t codeIndex = patternIndex; codeIndex < code.size (); codeIndex += length) {
        chars.insert (code.at (codeIndex));
      }
      if (chars.size () > 2) { good = false; break; }
      else if (chars.size () == 2 && chars.count (UNDETERMINED) == 0) { good = false; break; }
      else if (chars.size () == 2) { pattern += UNDETERMINED; }
      else { pattern += *chars.begin (); }
    }
    if (good) {
      //std::cout << pattern << "\n";
      return pattern;
    }
  }
  //std::cout << code << "\n";
  return code;
}


InstructionCount
part1 (const Problem& prob) {
  InstructionCount count = 0;
  for (const Barcode& b : prob) {
    count += smarterOptimize (b).size ();
  }
  return count;
}

InstructionCount
part2 (const Problem& prob) {
  Barcode total;
  for (const Barcode& b : prob) {
    total += b;
  }
  return smarterOptimize (total).size ();
}

int
main (int argc, char* argv[])
{
  Problem prob = getInput ();
  std::cout << part1 (prob) << "\n";
  std::cout << part2 (prob) << "\n";
  return EXIT_SUCCESS;
}

