/// \file 2026Day07.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-07.
/// It's pretty unsatisfying because it uses a system of equation solve written by Gemini when
///   I was asking it for help figuring out why mine wasn't working.

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
#include <cmath>

using Description = std::string;
using Number = long;
using Coordinate = std::pair<Number, Number>;

struct Problem {
  std::map<Description, Coordinate> exacts;
  std::map<Description, std::set<std::pair<Description, Coordinate>>> offsets;
  std::map<Description, std::set<std::pair<Description, Description>>> betweens;
};

Problem getInput() {
  Problem prob;
  std::string line;
  while (std::getline(std::cin, line)) {
    char s1[1024], s2[1024], s3[1024];
    long l1, l2;
    if (std::sscanf(line.c_str(), "%1023s is at %ld,%ld", s1, &l1, &l2) == 3) {
      assert(prob.exacts.count(s1) == 0);
      prob.exacts[s1] = {l1, l2};
    } else if (std::sscanf(line.c_str(), "%1023s is %ld,%ld from %1023s", s1,
                           &l1, &l2, s2) == 4) {
      if (prob.offsets.count(s1) == 0) {
        prob.offsets[s1] = {};
      }
      prob.offsets[s1].insert({s2, {l1, l2}});
    } else if (std::sscanf(line.c_str(), "%1023s is between %1023s and %1023s",
                           s1, s2, s3) == 3) {
      if (prob.betweens.count(s1) == 0) {
        prob.betweens[s1] = {};
      }
      prob.betweens[s1].insert({s2, s3});
    } else {
      assert(false);
    }
  }
  return prob;
}

Coordinate findLocation(const Problem &prob,
                        std::map<Description, Coordinate> &cache,
                        Description target,
                        std::set<Description> inProgress = {}) {
  // Sadly, some decisions apparently cannot be made with a single rule, so
  // abandoning this approach.
  const Coordinate INVALID = {LONG_MAX, LONG_MAX};
  if (inProgress.count(target) > 0) {
    return INVALID;
  }
  inProgress.insert(target);
  if (cache.count(target) == 0) {
    if (prob.exacts.count(target) > 0) {
      cache[target] = prob.exacts.at(target);
    }
    if (prob.offsets.count(target) > 0) {
      for (const std::pair<Description, Coordinate> &option :
           prob.offsets.at(target)) {
        Coordinate start = findLocation(prob, cache, option.first, inProgress);
        if (start != INVALID) {
          cache[target] = {start.first + option.second.first,
                           start.second + option.second.second};
        }
      }
    }
    if (prob.betweens.count(target) > 0) {
      for (const std::pair<Description, Description> &option :
           prob.betweens.at(target)) {
        Coordinate start = findLocation(prob, cache, option.first, inProgress);
        Coordinate end = findLocation(prob, cache, option.second, inProgress);
        if (start != INVALID && end != INVALID) {
          cache[target] = {(start.first + end.first) / 2,
                           (start.second + end.second) / 2};
        }
      }
    }
    for (auto it = prob.offsets.begin(); it != prob.offsets.end(); ++it) {
      for (const std::pair<Description, Coordinate> &option : it->second) {
        if (option.first == target) {
          Coordinate other = findLocation(prob, cache, it->first, inProgress);
          if (other != INVALID) {
            cache[target] = {other.first - option.second.first,
                             other.second - option.second.second};
          }
        }
      }
    }
    for (auto it = prob.betweens.begin(); it != prob.betweens.end(); ++it) {
      for (const std::pair<Description, Description> &option : it->second) {
        if (option.first == target) {
          Coordinate middle = findLocation(prob, cache, it->first, inProgress);
          Coordinate end = findLocation(prob, cache, option.second, inProgress);
          if (middle != INVALID && end != INVALID) {
            cache[target] = {end.first + 2 * (end.first - middle.first),
                             end.second + 2 * (end.second - middle.second)};
          }
        } else if (option.second == target) {
          Coordinate middle = findLocation(prob, cache, it->first, inProgress);
          Coordinate start =
              findLocation(prob, cache, option.first, inProgress);
          if (middle != INVALID && start != INVALID) {
            cache[target] = {start.first + 2 * (middle.first - start.first),
                             start.second + 2 * (middle.second - start.second)};
          }
        }
      }
    }
  }
  if (cache.count(target) == 1) {
    return cache.at(target);
  } else {
    return INVALID;
  }
}

std::set<Description> findRelevantDescriptions(const Problem &prob,
                                               const Description &target) {
  std::set<Description> explored;
  std::set<Description> frontier;
  frontier.insert(target);
  while (!frontier.empty()) {
    Description current = *frontier.begin();
    frontier.erase(current);
    explored.insert(current);
    for (auto iter = prob.offsets.begin(); iter != prob.offsets.end(); ++iter) {
      for (auto iter2 = iter->second.begin(); iter2 != iter->second.end();
           ++iter2) {
        if (iter->first == current) {
          if (explored.count(iter2->first) == 0) {
            frontier.insert(iter2->first);
          }
        }
        if (iter2->first == current) {
          if (explored.count(iter->first) == 0) {
            frontier.insert(iter->first);
          }
        }
      }
    }
    for (auto iter = prob.betweens.begin(); iter != prob.betweens.end();
         ++iter) {
      for (auto iter2 = iter->second.begin(); iter2 != iter->second.end();
           ++iter2) {
        if (iter->first == current) {
          if (explored.count(iter2->first) == 0) {
            frontier.insert(iter2->first);
          }
          if (explored.count(iter2->second) == 0) {
            frontier.insert(iter2->second);
          }
        }
        if (iter2->first == current) {
          if (explored.count(iter->first) == 0) {
            frontier.insert(iter->first);
          }
          if (explored.count(iter2->second) == 0) {
            frontier.insert(iter2->second);
          }
        }
        if (iter2->second == current) {
          if (explored.count(iter->first) == 0) {
            frontier.insert(iter->first);
          }
          if (explored.count(iter2->first) == 0) {
            frontier.insert(iter2->first);
          }
        }
      }
    }
  }
  return explored;
}

// A system of linear equations, modeled as an augmented matrix.
// Originally written when solving 2021 day 19, and shamelessly stolen to
// re-use here.
// Except it doesn't actually work because it assumes a square matrix, and we have a bunch of extra variables.
class SystemOfEquations {
public:
  using Row = std::vector<double>;
  using Matrix = std::vector<Row>;

  /// \brief Adds an equation to the system.
  /// \param[in] row A vector of coefficient values.
  /// \post This equation has been added to the system.
  void addEquation(Row const &row) { m_matrix.push_back(row); }

  /// \brief Attempts to solve the system of equations using Gauss-Jordan
  /// Elimination.
  /// \post The equations are solved such that each has the value of one
  /// variable.
  /// \return The values of each of the variables.
  std::vector<double> solve() {
    for (size_t rowNum = 0; rowNum < m_matrix.size (); ++rowNum) {
      assert (m_matrix.size () + 1 == m_matrix.at (rowNum).size ());
    }
    std::cout << m_matrix.size() << " equations\n";
    moveZeroesToBottom();
    triangularForm();
    if (hasAllZeroesRow()) {
      throw std::runtime_error("There are an infinite number of solutions to "
                               "the system of equations.");
    } else if (hasAlmostAllZeroesRow()) {
      throw std::runtime_error(
          "There is no solution to the system of equations.");
    }
    reduce();
    backSubstitute();
    std::vector<double> results;
    for (Row const &row : m_matrix) {
      results.push_back(row.back());
    }
    return results;
  }

private:
  inline static bool approxEqual(double x, double y) {
    return std::abs(x - y) < 0.00001;
  }

  void swapRows(unsigned int rowIndexA, unsigned int rowIndexB) {
    Row temp = m_matrix[rowIndexA];
    m_matrix[rowIndexA] = m_matrix[rowIndexB];
    m_matrix[rowIndexB] = temp;
  }

  unsigned int countLeadingZeroes(unsigned int rowIndex) const {
    for (unsigned int index{0U}; index < m_matrix.at(rowIndex).size();
         ++index) {
      if (!approxEqual(m_matrix.at(rowIndex).at(index), 0.0f)) {
        return index;
      }
    }
    return m_matrix.at(rowIndex).size();
  }

  void moveZeroesToBottom() {
    for (int targetRow{(int)m_matrix.size() - 1}; targetRow > 0; --targetRow) {
      unsigned int indexWithMostLeadingZeroes = targetRow;
      for (int otherRow{targetRow - 1}; otherRow >= 0; --otherRow) {
        if (countLeadingZeroes(otherRow) >
            countLeadingZeroes(indexWithMostLeadingZeroes)) {
          indexWithMostLeadingZeroes = otherRow;
        }
      }
      swapRows(targetRow, indexWithMostLeadingZeroes);
    }
  }

  void triangularForm() {
    for (unsigned int killerRow{0U}; killerRow < m_matrix.size(); ++killerRow) {
      for (unsigned int killedRow{killerRow + 1U}; killedRow < m_matrix.size();
           ++killedRow) {
        double factor = m_matrix.at(killedRow).at(killerRow) /
                        m_matrix.at(killerRow).at(killerRow);
        for (unsigned int col{0U}; col < m_matrix.at(0).size(); ++col) {
          m_matrix[killedRow][col] =
              m_matrix[killedRow][col] - factor * m_matrix[killerRow][col];
        }
      }
      moveZeroesToBottom();
    }
  }

  bool hasAllZeroesRow() const {
    for (unsigned int row{0U}; row < m_matrix.size(); ++row) {
      if (countLeadingZeroes(row) == m_matrix.at(row).size()) {
        return true;
      }
    }
    return false;
  }

  bool hasAlmostAllZeroesRow() const {
    for (unsigned int row{0U}; row < m_matrix.size(); ++row) {
      if (countLeadingZeroes(row) == m_matrix.at(row).size() - 1) {
        return true;
      }
    }
    return false;
  }

  void reduce() {
    for (unsigned int row{0U}; row < m_matrix.size(); ++row) {
      double factor = m_matrix.at(row).at(row);
      for (unsigned int col{0U}; col < m_matrix.at(row).size(); ++col) {
        m_matrix[row][col] /= factor;
      }
    }
  }

  void backSubstitute() {
    for (int rowUsed{(int)m_matrix.size() - 1}; rowUsed >= 0; --rowUsed) {
      for (int rowModified{rowUsed - 1}; rowModified >= 0; --rowModified) {
        double factor = m_matrix.at(rowModified).at(rowUsed);
        for (unsigned int col{0U}; col < m_matrix.at(0).size(); ++col) {
          m_matrix[rowModified][col] -= factor * m_matrix[rowUsed][col];
        }
      }
    }
  }

  Matrix m_matrix;
};

class SystemOfEquations2 {
public:
  using Row = std::vector<double>;
  using Matrix = std::vector<Row>;

  void addEquation(Row const &row) { m_matrix.push_back(row); }

  /// \brief Solves for a single target variable column using Gauss-Jordan RREF.
  /// \param[in] targetCol The 0-based variable column index you care about.
  /// \return The unique value of variable targetCol.
  double solveFor(unsigned int targetCol) {
    std::cout << m_matrix.size () << " equations.\n";
    const unsigned int numRows = m_matrix.size();
    const unsigned int numVars = m_matrix.at(0).size() - 1;
    std::vector<int> pivotRowForCol(numVars, -1);

    unsigned int pivotRow = 0;
    for (unsigned int col = 0; col < numVars && pivotRow < numRows; ++col) {
      // Partial pivoting: find largest magnitude entry in this column at/below
      // pivotRow
      unsigned int bestRow = pivotRow;
      for (unsigned int r = pivotRow + 1; r < numRows; ++r) {
        if (std::abs(m_matrix[r][col]) > std::abs(m_matrix[bestRow][col])) {
          bestRow = r;
        }
      }

      // Free variable column: advance col, NOT pivotRow
      if (approxEqual(m_matrix[bestRow][col], 0.0)) {
        continue;
      }

      std::swap(m_matrix[pivotRow], m_matrix[bestRow]);
      pivotRowForCol[col] = static_cast<int>(pivotRow);

      // Normalize pivot row
      double pivotVal = m_matrix[pivotRow][col];
      for (unsigned int c = col; c <= numVars; ++c) {
        m_matrix[pivotRow][c] /= pivotVal;
      }

      // Eliminate this column in ALL other rows (both above and below)
      for (unsigned int r = 0; r < numRows; ++r) {
        if (r == pivotRow)
          continue;
        double factor = m_matrix[r][col];
        if (approxEqual(factor, 0.0))
          continue;
        for (unsigned int c = col; c <= numVars; ++c) {
          m_matrix[r][c] -= factor * m_matrix[pivotRow][c];
        }
      }

      ++pivotRow;
    }

    // Check consistency of any remaining zeroed-out rows
    for (unsigned int r = pivotRow; r < numRows; ++r) {
      if (!approxEqual(m_matrix[r][numVars], 0.0)) {
        throw std::runtime_error(
            "There is no solution to the system of equations.");
      }
    }

    // Check if targetCol was uniquely determined
    int targetRow = pivotRowForCol.at(targetCol);
    if (targetRow == -1) {
      throw std::runtime_error(
          "Target variable is a free variable (underdetermined).");
    }
    for (unsigned int c = 0; c < numVars; ++c) {
      if (c != targetCol && !approxEqual(m_matrix[targetRow][c], 0.0)) {
        throw std::runtime_error("Target variable depends on free variables.");
      }
    }

    return m_matrix[targetRow][numVars];
  }

private:
  inline static bool approxEqual(double x, double y) {
    return std::abs(x - y) < 1e-7;
  }

  Matrix m_matrix;
};

std::vector<std::string> getAllVariables(const Problem &prob) {
  std::set<std::string> varsSet;
  for (auto iter = prob.exacts.begin(); iter != prob.exacts.end(); ++iter) {
    varsSet.insert(iter->first + "x");
    varsSet.insert(iter->first + "y");
  }
  for (auto iter = prob.offsets.begin(); iter != prob.offsets.end(); ++iter) {
    varsSet.insert(iter->first + "x");
    varsSet.insert(iter->first + "y");
    for (auto iter2 = iter->second.begin(); iter2 != iter->second.end();
         ++iter2) {
      varsSet.insert(iter2->first + "x");
      varsSet.insert(iter2->first + "y");
    }
  }
  for (auto iter = prob.betweens.begin(); iter != prob.betweens.end(); ++iter) {
    varsSet.insert(iter->first + "x");
    varsSet.insert(iter->first + "y");
    for (auto iter2 = iter->second.begin(); iter2 != iter->second.end();
         ++iter2) {
      varsSet.insert(iter2->first + "x");
      varsSet.insert(iter2->first + "y");
      varsSet.insert(iter2->second + "x");
      varsSet.insert(iter2->second + "y");
    }
  }
  std::vector<std::string> varsVec(varsSet.begin(), varsSet.end());
  return varsVec;
}

SystemOfEquations2 buildEquations(const Problem &prob,
                                  const std::vector<std::string> varsVec) {
  std::map<std::string, size_t> varToPosMap;
  for (size_t index = 0; index < varsVec.size(); ++index) {
    varToPosMap[varsVec.at(index)] = index;
  }

  SystemOfEquations2 eqs;

  for (auto iter = prob.exacts.begin(); iter != prob.exacts.end(); ++iter) {
    // Each "A is at X,Y" line produce two equations:
    //   Ax = X
    //   Ay = Y.
    if (varToPosMap.count (iter->first + "x") > 0 && varToPosMap.count (iter->first + "y") > 0) {
      SystemOfEquations2::Row xPart (varsVec.size() + 1);
      xPart[varToPosMap.at (iter->first + "x")] = 1.0;
      xPart[varsVec.size()] = iter->second.first;
      eqs.addEquation (xPart);
      SystemOfEquations2::Row yPart (varsVec.size() + 1);
      yPart[varToPosMap.at (iter->first + "y")] = 1.0;
      yPart[varsVec.size()] = iter->second.second;
      eqs.addEquation (yPart);
    }
  }

  for (auto iter = prob.offsets.begin(); iter != prob.offsets.end(); ++iter) {
    // Each "A is X,Y from B" line produces two equations:
    //   Ax - Bx = X
    //   Ay - By = Y
    for (auto iter2 = iter->second.begin(); iter2 != iter->second.end();
         ++iter2) {
      if (varToPosMap.count (iter->first + "x") > 0 && varToPosMap.count (iter->first + "y") > 0) {
        if (varToPosMap.count (iter2->first + "x") > 0 && varToPosMap.count (iter2->first + "y") > 0) {
          SystemOfEquations2::Row xPart (varsVec.size() + 1);
          xPart[varToPosMap.at (iter->first + "x")] = 1.0;
          xPart[varToPosMap.at (iter2->first + "x")] = -1.0;
          xPart[varsVec.size()] = iter2->second.first;
          eqs.addEquation (xPart);
          SystemOfEquations2::Row yPart (varsVec.size() + 1);
          yPart[varToPosMap.at (iter->first + "y")] = 1.0;
          yPart[varToPosMap.at (iter2->first + "y")] = -1.0;
          yPart[varsVec.size()] = iter2->second.second;
          eqs.addEquation (yPart);
        }
      }
    }
  }

  for (auto iter = prob.betweens.begin(); iter != prob.betweens.end(); ++iter) {
    // Each "A is between B and C" line produces two equations:
    //   Ax - 0.5Bx - 0.5Cx = 0
    //   Zy - 0.5By - 0.5Cy = 0
    for (auto iter2 = iter->second.begin(); iter2 != iter->second.end();
         ++iter2) {
      if (varToPosMap.count (iter->first + "x") > 0 && varToPosMap.count (iter->first + "y") > 0) {
        if (varToPosMap.count (iter2->first + "x") > 0 && varToPosMap.count (iter2->first + "y") > 0) {
          if (varToPosMap.count (iter2->second + "x") > 0 && varToPosMap.count (iter2->second + "y") > 0) {
            SystemOfEquations2::Row xPart (varsVec.size() + 1);
            xPart[varToPosMap.at (iter->first + "x")] = 1.0;
            xPart[varToPosMap.at (iter2->first + "x")] = -0.5;
            xPart[varToPosMap.at (iter2->second + "x")] = -0.5;
            eqs.addEquation (xPart);
            SystemOfEquations2::Row yPart (varsVec.size() + 1);
            yPart[varToPosMap.at (iter->first + "y")] = 1.0;
            yPart[varToPosMap.at (iter2->first + "y")] = -0.5;
            yPart[varToPosMap.at (iter2->second + "y")] = -0.5;
            eqs.addEquation (yPart);
          }
        }
      }
    }
  }
  return eqs;
}

Coordinate part2(const Problem &prob) {
  std::vector<std::string> varsVec = getAllVariables(prob);
  std::set<Description> relevant = findRelevantDescriptions (prob, "X");
  for (auto it = varsVec.begin (); it != varsVec.end (); ) {
    if (relevant.count (it->substr (0, it->size () - 1)) == 0) {
      varsVec.erase (it);
    }
    else {
      ++it;
    }
  }
  std::map<std::string, size_t> varToPosMap;
  for (size_t index = 0; index < varsVec.size(); ++index) {
    varToPosMap[varsVec.at(index)] = index;
  }
  SystemOfEquations2 eqs = buildEquations(prob, varsVec);
  std::cout << varsVec.size() << " variables.\n";
  long Xx = (long)eqs.solveFor (varToPosMap["Xx"]);
  long Xy = (long)eqs.solveFor (varToPosMap["Xy"]);
  return {Xx, Xy};
}

int main(int argc, char *argv[]) {
  Problem prob = getInput();
  std::map<Description, Coordinate> cache;
  Coordinate shovelCo = findLocation(prob, cache, "SHOVEL");
  std::cout << shovelCo.first << "," << shovelCo.second << "\n";
  Coordinate xCo = part2(prob);
  std::cout << xCo.first << "," << xCo.second << "\n";
  return EXIT_SUCCESS;
}
