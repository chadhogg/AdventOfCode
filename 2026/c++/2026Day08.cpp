/// \file 2026Day08.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-08.

#include <iostream>
#include <string>
#include <cassert>
#include <algorithm>
#include <cmath>

/*
Looking for a pattern that helps me figure out where character N gets copied from in the sample.
n     prev(n)   step in which prev(n) was created
5     0         1
6     2         2
7     1         2
8     4         3
9     3         3
10    2         3
11    6         4
12    5         4
13    4         4
14    3         4
15-19 8-4       5
20-25 10-5      6
26-32 12-6      7
33-40 14-7      8
41-49 16-8      9
50-59 18-9      10
60-70 20-10     11

Conclusions:
- The number of characters created by each step equals the step number (obvious from the problem description, but verified here).
- The number of characters created before we get to step x should be x(x-1)/2, right?
- So length(extended) before taking step x is length(seed) + x(x-1)/2 and length(extended) after taking step x is that + x.
- When taking step x, the last index we copy from happens to be x-1.
- Since taking step x involves copying x values in reverse order, the first index we copy from must be 2x-2.

Still needed:
- For an index n, which step (x) created it?
  - length(seed) + x(x-1)/2 <= n < length(seed) + x(x-1)/2 + x
  - x(x-1)/2 <= n - length(seed) < x(x-1)/2 + x
  - x^2 - x <= 2(n - length(seed)) < x^2 - x + 2x
  - x^2 - x <= 2(n - length(seed)) < x^2 + x
  - x^2 - x <= 2(n - length(seed)) and also 2(n - length(seed)) < x^2 + x
  - x^2 - x - 2(n - length(seed)) <= 0 and also x^2 + x - 2(n - length(seed)) > 0
  - x <= (1 + sqrt(1 + 8(n - length(seed)))) / 2 and also x > (-1 + sqrt(1 + 8(n - length(seed)))) / 2
  - Check for length(seed) = 5, n = 40:
    - x <= (1 + sqrt(1 + 280)) / 2 and also x > (-1 + sqrt(-1 + 280)) / 2
    - x <= 8.88... and also x > 7.85...
- For an index n, how many characters did step x copy before it created that one?
  - We already determined it copies from 2x-2, then 2x-3, then 2x-4, ... then x-1.
  - So if n = length(seed) + x(x-1)/2 it copies from 2x-2.
  - Let p be where it copies from, which is what I want.
  - When n increases by 1, p decreases by 1.
  - So length(seed) + x(x-1)/2 + 2x-2 is a constant n+p.
  - So p = length(seed) + x(x-1)/2 + 2x-2 - n.
  - Check for lenth(seed) = 5, n = 40:
    - We already determined that x is 8.
    - p = 5 + 28 + 14 - 40 = 7.
*/

struct Problem {
  std::string seed;
  size_t start;
  size_t length;
};

Problem
getInput () {
  Problem prob;
  std::string line;
  size_t lineNo = 0;
  while (std::getline (std::cin, line)) {
    if (lineNo == 0) {
      assert (line.substr (0, 6) == "Seed: ");
      prob.seed = line.substr (6);
      for (char c : prob.seed) { assert (islower (c)); }
    }
    else if (lineNo == 1) {
      assert (line.substr (0, 16) == "Password start: ");
      prob.start = stoul (line.substr (16));
      assert (prob.start > 0);
    }
    else if (lineNo == 2) {
      assert (line.substr (0, 17) == "Password length: ");
      prob.length = stoul (line.substr (17));
      assert (prob.length > 0);
    }
    else {
      assert (false);
    }
    ++lineNo;
  }
  return prob;
}

std::string
part1 (const Problem& prob) {
  // The straightforward algorithm described by the problem itself.
  const size_t NEEDED_LENGTH = prob.start + prob.length;
  std::string extended = prob.seed;
  size_t stepNo = 1;
  while (extended.length () < NEEDED_LENGTH) {
    std::string extra = extended.substr (stepNo - 1, stepNo);
    std::reverse (extra.begin (), extra.end ());
    extended += extra;
    ++stepNo;
  }
  return extended.substr (prob.start - 1, prob.length);
}

char
findChar (const Problem& prob, size_t index) {
  // Based on all of the math documented above.
  if (index < prob.seed.size ()) { return prob.seed.at (index); }
  size_t step = (1 + sqrt(1 + 8 * (index - prob.seed.size ()))) / 2;
  size_t prevIndex = prob.seed.size () + step * (step - 1) / 2 + 2 * step - 2 - index;
  return findChar (prob, prevIndex);
}

std::string
part2 (const Problem& prob) {
  std::string result;
  for (size_t index = prob.start - 1; index < prob.start - 1 + prob.length; ++index) {
    result += findChar (prob, index);
  }
  return result;
}

int
main (int argc, char* argv[])
{
  Problem prob = getInput ();
  std::cout << part1 (prob) << "\n";
  prob.start += 100000000000000ul;
  std::cout << part2 (prob) << "\n";
  return EXIT_SUCCESS;
}

