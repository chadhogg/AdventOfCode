/// \file 2026Day03.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-03.

#include <iostream>
#include <string>
#include <cassert>
#include <vector>

const char TREE = '#';
const char GROUND = '.';

using Problem = std::vector<std::string>;

Problem
getInput () {
  Problem problem;
  std::string line;
  while (std::getline (std::cin, line)) {
    problem.push_back (line);
  }
  for (size_t row = 0; row < problem.size (); ++row) {
    assert (problem[row].length () == problem[0].length ());
    for (char c : problem[row]) {
      assert (c == TREE || c == GROUND);
    }
  }
  return problem;
}

unsigned long
naiveCountSquares (const Problem& prob) {
  unsigned long answer = 0;
  for (size_t row1 = 0; row1 < prob.size () - 1; ++row1) {
    for (size_t col1 = 0; col1 < prob.at (row1).size () - 1; ++col1) {
      if (prob.at (row1).at (col1) == TREE) {
        for (size_t row2 = row1 + 1; row2 < prob.size (); ++row2) {
          if (prob.at (row2).at (col1) == TREE) {
            size_t col2 = (row2 - row1) + col1;
            if (col2 < prob.at (row1).size ()) {
              if (prob.at (row1).at (col2) == TREE && prob.at (row2).at (col2) == TREE) {
                assert (row2 > row1 && col2 > col1 
                  && prob.at (row1).at (col1) == TREE
                  && prob.at (row1).at (col2) == TREE 
                  && prob.at (row2).at (col1) == TREE
                  && prob.at (row2).at (col2) == TREE);
                ++answer;
              }
            }
          }
        }
      }
    }
  }
  return answer;
}

bool
existsAndIsTree (const Problem& prob, int row, int col) {
  return (row >= 0 && row < (int)prob.size ()
        && col >= 0 && col < (int)prob.at (row).size ()
        && prob.at (row).at (col) == TREE);
}

bool
isRotatedSquare (const Problem& prob, size_t row1, size_t col1, int rowDiff, int colDiff) {
  assert (existsAndIsTree (prob, row1, col1));
  int row2 = row1 + rowDiff;
  int col2 = col1 + colDiff;
  if (!existsAndIsTree (prob, row2, col2)) { return false; }
  int row3 = row2 - colDiff;
  int col3 = col2 + rowDiff;
  if (!existsAndIsTree (prob, row3, col3)) { return false; }
  int row4 = row3 - rowDiff;
  int col4 = col3 - colDiff;
  if (!existsAndIsTree (prob, row4, col4)) { return false; }
  //std::cout << "Found square at (" << col1 << ", " << row1 << ") and (" << col2 << ", " << row2 << ") and (" << col3 << ", " << row3 << ") and (" << col4 << ", " << row4 << ")\n";
  return true;
}

unsigned long
naiveCountRotatedSquares (const Problem& prob) {
  unsigned long answer = 0;
  for (size_t row1 = 0; row1 < prob.size (); ++row1) {
    for (size_t col1 = 0; col1 < prob.at (row1).size (); ++col1) {
      if (prob.at (row1).at (col1) == TREE) {
        for (int rowDiff = -prob.size (); rowDiff <= (int)prob.size (); ++rowDiff) {
          for (int colDiff = -prob.at (row1).size (); colDiff <= (int)prob.at (row1).size (); ++colDiff) {
            if (rowDiff != 0 || colDiff != 0) {
              if (isRotatedSquare (prob, row1, col1, rowDiff, colDiff)) { ++answer; }
            }
          }
        }
      }
    }
  }
  // I "found" the square 4 times, once with each vertex as the starting one.
  return answer / 4;
}


int
main (int argc, char* argv[])
{
  Problem prob = getInput ();
  std::cout << naiveCountSquares (prob) << "\n";
  std::cout << naiveCountRotatedSquares (prob) << "\n";
  return EXIT_SUCCESS;
}
