/// \file 2026Day09.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-09.

#include <iostream>
#include <string>
#include <cassert>
#include <set>
#include <vector>
#include <map>

using Trace = char;
const Trace OBSTRUCTION = '#';
const Trace DAMAGED = '.';
const Trace VERTICAL = '|';
const Trace HORIZONTAL = '-';
const Trace BELOW_RIGHT = 'F';
const Trace BELOW_LEFT = '7';
const Trace ABOVE_RIGHT = 'L';
const Trace ABOVE_LEFT = 'J';

const std::set<Trace> TRACES = { OBSTRUCTION, DAMAGED, VERTICAL, HORIZONTAL, BELOW_RIGHT, BELOW_LEFT, ABOVE_RIGHT, ABOVE_LEFT};

using Problem = std::vector<std::string>;
using Position = std::pair<size_t, size_t>;
using Option = std::pair<Trace, std::pair<Position, Position>>;
using PositionPlusOptions = std::pair<Position, std::set<Option>>;

/// \brief An implementation of union-find with disjoint sets, based more on Wikipedia than my memory.
/// This implementation assumes that the number of items is known in advance, and that all being in their own sets.
/// It also assumes that each item in the set of n items is a unique number in the range [0, n-1].
class DisjointSet {
  public:
  
  DisjointSet(size_t size) {
    m_storage.reserve (size);
    while (m_storage.size () < size) {
      m_storage.push_back ({m_storage.size (), 1});
    }
  }

  size_t
  getRepresentativeOfContainingSet (size_t x) {
    if (m_storage[x].parentIndex == x) { return x; }
    m_storage[x].parentIndex = getRepresentativeOfContainingSet(m_storage[x].parentIndex);
    return m_storage[x].parentIndex;
  }

  bool
  mergeSets (size_t x, size_t y) {
    x = getRepresentativeOfContainingSet (x);
    y = getRepresentativeOfContainingSet (y);
    if (x == y) { return false; }
    if (m_storage[x].size < m_storage[y].size) {
      size_t z = x;
      x = y;
      y = z;
    }
    m_storage[y].parentIndex = x;
    m_storage[x].size += m_storage[y].size;
    return true;
  }

  size_t
  getSize (size_t x) {
    return m_storage[getRepresentativeOfContainingSet (x)].size;
  }

  private:
  
  struct Element {
    size_t parentIndex;
    size_t size;
  };
  
  std::vector<Element> m_storage;
};

/// \brief A wrapper around DisjointSet that works with Positions.
class DisjointSetOfPositions {
  public:

  DisjointSetOfPositions (size_t height, size_t width) : m_set (height * width), m_height (height), m_width (width) {};

  Position
  getRepresentativeOfContainingSet (const Position& pos) const {
    return indexToPos (m_set.getRepresentativeOfContainingSet (posToIndex(pos)));
  }

  bool
  mergeSets (const Position& x, const Position& y) {
    return m_set.mergeSets (posToIndex (x), posToIndex (y));
  }

  size_t
  getSize (const Position& x) const {
    return m_set.getSize (posToIndex (x));
  }

  bool
  sameSet (const Position& x, const Position& y) const {
    return m_set.getRepresentativeOfContainingSet (posToIndex (x)) == m_set.getRepresentativeOfContainingSet (posToIndex (y));
  }

  private:

  size_t
  posToIndex (const Position& pos) const {
    return pos.first * m_width + pos.second;
  }

  Position
  indexToPos (size_t index) const {
    return {index / m_width, index % m_width};
  }

  mutable DisjointSet m_set;
  size_t m_height;
  size_t m_width;
};

using AugmentedProblem = std::pair<Problem, DisjointSetOfPositions>;

/// \brief Parses the input into a grid.
/// \return The problem to be solved.
Problem
getInput () {
  Problem prob;
  std::string line;
  while (std::getline (std::cin, line)) {
    if (!prob.empty ()) { assert (line.size () == prob[0].size ()); }
    for (Trace c : line) { assert (TRACES.count (c) == 1); }
    prob.push_back (line);
  }
  // All of the examples seem to be square, but I don't see any reason that would matter, so don't assert it.
  return prob;
}

/// \brief Makes it possible to check neighbors without constantly handling out-of-bounds.
/// \param[in] problem The problem that should be framed.
/// \return A version that has had a frame added around its perimeter.
Problem
addFrame (const Problem& problem) {
  Problem framed = problem;
  for (size_t rowIndex = 0; rowIndex < framed.size (); ++rowIndex) {
    framed[rowIndex].insert (framed[rowIndex].begin (), OBSTRUCTION);
    framed[rowIndex].push_back (OBSTRUCTION);
  }
  framed.insert (framed.begin (), std::string (framed[0].size (), OBSTRUCTION));
  framed.push_back (std::string (framed[0].size (), OBSTRUCTION));
  return framed;
}

/// \brief Draws a nice picture of a problem.
/// \param[in] problem The problem to draw.
/// \param[in] framed Whether or not to skip the outer perimeter.
void
printProblem (const Problem& problem, bool framed=true) {
  for (size_t rowIndex = (framed ? 1 : 0); rowIndex < problem.size () - (framed ? 1 : 0); ++rowIndex) {
    for (size_t colIndex = (framed ? 1 : 0); colIndex < problem.front ().size () - (framed ? 1 : 0); ++colIndex) {
      std::cout << problem.at (rowIndex).at (colIndex);
    }
    std::cout << "\n";
  }
}

/// \brief Tests whether or not the trace at a specific location connects to the space below it.
/// \param[in] prob The problem we are working on.
/// \param[in] pos The position in question.
/// \param[in] must Whether to say yes only when it is required, not merely when it is an option.
bool
connectsDownward (const Problem& prob, const Position& pos, bool must = true) {
  Trace trace = prob.at (pos.first).at (pos.second);
  return trace == VERTICAL || trace == BELOW_LEFT || trace == BELOW_RIGHT || (must ? false : trace == DAMAGED);
}

bool
connectsUpward (const Problem& prob, const Position& pos, bool must = true) {
  Trace trace = prob.at (pos.first).at (pos.second);
  return trace == VERTICAL || trace == ABOVE_LEFT || trace == ABOVE_RIGHT || (must ? false : trace == DAMAGED);
}

bool
connectsRightward (const Problem& prob, const Position& pos, bool must = true) {
  Trace trace = prob.at (pos.first).at (pos.second);
  return trace == HORIZONTAL || trace == BELOW_RIGHT || trace == ABOVE_RIGHT || (must ? false : trace == DAMAGED);
}

bool
connectsLeftward (const Problem& prob, const Position& pos, bool must = true) {
  Trace trace = prob.at (pos.first).at (pos.second);
  return trace == HORIZONTAL || trace == BELOW_LEFT || trace == ABOVE_LEFT || (must ? false : trace == DAMAGED);
}

/// \brief Fills in a problem making all of the possible forced moves.
/// \param[in] prob The problem to fill in, which will be modified.
void
fillInAsPossible (Problem& prob) {
  // Find all of the positions where we could potential replace a damaged trace with a real one.
  std::set<Position> frontier;
  for (size_t rowIndex = 0; rowIndex < prob.size (); ++rowIndex) {
    for (size_t colIndex = 0; colIndex < prob.front ().size (); ++colIndex) {
      if (prob[rowIndex][colIndex] == DAMAGED) {
        frontier.insert ({rowIndex, colIndex});
      }
    }
  }

  // Continue until there are no damaged traces that could potentially be forced into a specific trace.
  while (!frontier.empty ()) {
    Position current = *frontier.begin ();
    frontier.erase (current);
    assert (prob[current.first][current.second] == DAMAGED);
    bool aboveDef = connectsDownward (prob, {current.first - 1, current.second}, true);
    bool belowDef = connectsUpward (prob, {current.first + 1, current.second}, true);
    bool leftDef = connectsRightward (prob, {current.first, current.second - 1}, true);
    bool rightDef = connectsLeftward (prob, {current.first, current.second + 1}, true);
    bool abovePoss = connectsDownward (prob, {current.first - 1, current.second}, false);
    bool belowPoss = connectsUpward (prob, {current.first + 1, current.second}, false);
    bool leftPoss = connectsRightward (prob, {current.first, current.second - 1}, false);
    bool rightPoss = connectsLeftward (prob, {current.first, current.second + 1}, false);
    // If two of its neighbors *must* connect here, then we know what it is.
    if (aboveDef && belowDef) {
      assert (!leftDef && !rightDef);
      prob[current.first][current.second] = VERTICAL;
    }
    else if (leftDef && rightDef) {
      assert (!aboveDef && !belowDef);
      prob[current.first][current.second] = HORIZONTAL;
    }
    else if (belowDef && rightDef) {
      assert (!aboveDef && !leftDef);
      prob[current.first][current.second] = BELOW_RIGHT;
    }
    else if (belowDef && leftDef) {
      assert (!aboveDef && !rightDef);
      prob[current.first][current.second] = BELOW_LEFT;
    }
    else if (aboveDef && rightDef) {
      assert (!belowDef && !leftDef);
      prob[current.first][current.second] = ABOVE_RIGHT;
    }
    else if (aboveDef && leftDef) {
      assert (!belowDef && !rightDef);
      prob[current.first][current.second] = ABOVE_LEFT;
    }
    // If only two of its neighbors *can* connect here, then we know what it is.
    else if (!leftPoss && !rightPoss) {
      assert (abovePoss && belowPoss);
      prob[current.first][current.second] = VERTICAL;
    }
    else if (!abovePoss && !belowPoss) {
      assert (leftPoss && rightPoss);
      prob[current.first][current.second] = HORIZONTAL;
    }
    else if (!abovePoss && !leftPoss) {
      assert (belowPoss && rightPoss);
      prob[current.first][current.second] = BELOW_RIGHT;
    }
    else if (!abovePoss && !rightPoss) {
      assert (belowPoss && leftPoss);
      prob[current.first][current.second] = BELOW_LEFT;
    }
    else if (!belowPoss && !leftPoss) {
      assert (abovePoss && rightPoss);
      prob[current.first][current.second] = ABOVE_RIGHT;
    }
    else if (!belowPoss && !rightPoss) {
      assert (abovePoss && leftPoss);
      prob[current.first][current.second] = ABOVE_LEFT;
    }

    // If we changed this, we need to reconsider its neighbors.
    if (prob[current.first][current.second] != DAMAGED) {
      std::set<Position> neighbors {{current.first - 1, current.second}, {current.first + 1, current.second}, {current.first, current.second - 1}, {current.first, current.second + 1}};
      for (Position neighbor : neighbors) {
        if (prob[neighbor.first][neighbor.second] == DAMAGED) {
          frontier.insert (neighbor);
        }
      }
    }
  }
}

/// \brief Computes how long it takes to print a mainboard.
/// \param[in] prob The problem to be printed.
/// \param[in] framed Whether or not to pretend the outer perimeter does not exist.
unsigned long
computePrintTime (const Problem& prob, bool framed = true) {
  static std::map<Trace, unsigned long> baseTimes = {{VERTICAL, 2}, {HORIZONTAL, 3}, 
    {BELOW_RIGHT, 5}, {BELOW_LEFT, 7}, {ABOVE_RIGHT, 11}, {ABOVE_LEFT, 13}, 
    {OBSTRUCTION, 0}, {DAMAGED, 0} };
  unsigned long total = 0;
  for (size_t rowIndex = 0; rowIndex < prob.size (); ++rowIndex) {
    for (size_t colIndex = 0; colIndex < prob.front().size (); ++colIndex) {
      unsigned long positionFactor = 1 
        + 1 * (rowIndex - (framed ? 1 : 0)) 
        + 1000 * (colIndex - (framed ? 1 : 0));
      total += baseTimes.at (prob.at (rowIndex).at (colIndex)) * positionFactor;
    }
  }
  return total;
}


/// \brief Essentially, a Minimum Values Remaining heuristic for damaged traces.
/// \param[in] prob A partially-solved problem with some remaining damaged traces.
/// \return The position of the most constrained damaged trace, along with the tiles that could be tried there.
PositionPlusOptions
mostConstrainedDamaged (const AugmentedProblem& prob) {
  // Count the total number of traces, because we will later want to know if they are all in one connected component.
  size_t traceCount = 0;
  for (size_t rowIndex = 0; rowIndex < prob.first.size (); ++rowIndex) {
    for (size_t colIndex = 0; colIndex < prob.first.front ().size (); ++colIndex) {
      if (prob.first.at (rowIndex).at (colIndex) != OBSTRUCTION) { ++traceCount; }
    }
  }

  // Search for the damaged trace that has the fewest potential replacements.
  const Position OUTSIDE {0, 0};
  PositionPlusOptions best = {OUTSIDE, {}};
  for (size_t rowIndex = 1; rowIndex < prob.first.size () - 1; ++rowIndex) {
    for (size_t colIndex = 1; colIndex < prob.first.front ().size () - 1; ++colIndex) {
      Position current = {rowIndex, colIndex};
      // Only damaged traces are interesting.
      if (prob.first.at (rowIndex).at (colIndex) == DAMAGED) {
        using Option = std::pair<Trace, std::pair<Position, Position>>;
        Position above = {current.first - 1, current.second};
        Position below = {current.first + 1, current.second};
        Position left = {current.first, current.second - 1};
        Position right = {current.first, current.second + 1};
        // Determine which types of traces fit with our neighbors.
        std::set<Option> choices;
        bool aboveDef = connectsDownward (prob.first, above, true);
        bool belowDef = connectsUpward (prob.first, below, true);
        bool leftDef = connectsRightward (prob.first, left, true);
        bool rightDef = connectsLeftward (prob.first, right, true);
        bool abovePoss = connectsDownward (prob.first, above, false);
        bool belowPoss = connectsUpward (prob.first, below, false);
        bool leftPoss = connectsRightward (prob.first, left, false);
        bool rightPoss = connectsLeftward (prob.first, right, false);
        if (abovePoss && belowPoss && !leftDef && !rightDef) { choices.insert ({VERTICAL, {below, above}}); }
        if (leftPoss && rightPoss && !aboveDef && !belowDef) { choices.insert ({HORIZONTAL, {left, right}}); }
        if (belowPoss && rightPoss && !aboveDef && !leftDef) { choices.insert ({BELOW_RIGHT, {below, right}}); }
        if (belowPoss && leftPoss && !aboveDef && !rightDef) { choices.insert ({BELOW_LEFT, {below, left}}); }
        if (abovePoss && rightPoss && !belowDef && !leftDef) { choices.insert ({ABOVE_RIGHT, {above, right}}); }
        if (abovePoss && leftPoss && !belowDef && !rightDef) { choices.insert ({ABOVE_LEFT, {above, left}}); }
        // Remove choices that would close a loop (unless that loop contains every single trace).
        for (auto iter = choices.begin (); iter != choices.end (); ) {
          if (!prob.second.sameSet (iter->second.first, iter->second.second) || prob.second.getSize (iter->second.first) + (prob.second.sameSet (iter->second.first, current) ? 0 : 1) == traceCount) {
            ++iter;
          }
          else {
            iter = choices.erase (iter);
          }
        }
        // If this is the first damaged trace found or is more constrained than the best so far, replace it.
        if (best.first == OUTSIDE || choices.size () < best.second.size ()) {
          best = {current, choices};
        }
      }
    }
  }
  return best;
}

/// \brief Checks that a problem is in fact solved.
/// \param[in] The augmented problem.
/// \return True if the problem has been solved.
/// This exists for sanity-checking purposes only.
bool
allTracesAreDegree2AndInOneLoop (const AugmentedProblem& prob) {
  // Check that every non-obstruction connects to exactly two neighbors.
  for (size_t rowIndex = 1; rowIndex < prob.first.size () - 1; ++rowIndex) {
    for (size_t colIndex = 1; colIndex < prob.first.front ().size () - 1; ++colIndex) {
      Position above = {rowIndex - 1, colIndex};
      Position below = {rowIndex + 1, colIndex};
      Position left = {rowIndex, colIndex - 1};
      Position right = {rowIndex, colIndex + 1};
      bool aboveDef = connectsDownward (prob.first, above, true);
      bool belowDef = connectsUpward (prob.first, below, true);
      bool leftDef = connectsRightward (prob.first, left, true);
      bool rightDef = connectsLeftward (prob.first, right, true);
      switch (prob.first.at (rowIndex).at (colIndex)) {
        case OBSTRUCTION: break;
        case VERTICAL: if (!(aboveDef && belowDef && !leftDef && !rightDef)) { return false; } break;
        case HORIZONTAL: if (!(!aboveDef && !belowDef && leftDef && rightDef)) { return false; } break;
        case BELOW_RIGHT: if (!(!aboveDef && belowDef && !leftDef && rightDef)) { return false; } break;
        case BELOW_LEFT: if (!(!aboveDef && belowDef && leftDef && !rightDef)) { return false; } break;
        case ABOVE_RIGHT: if (!(aboveDef && !belowDef && !leftDef && rightDef)) { return false; } break;
        case ABOVE_LEFT: if (!(aboveDef && !belowDef && leftDef && !rightDef)) { return false; } break;
        default: assert (false);
      }
    }
  }

  // Check that all trace tiles are in a single connected component.
  std::set<Position> traces;
  for (size_t rowIndex = 1; rowIndex < prob.first.size () - 1; ++rowIndex) {
    for (size_t colIndex = 1; colIndex < prob.first.front ().size () - 1; ++colIndex) {
      if (prob.first.at (rowIndex).at (colIndex) != OBSTRUCTION) { traces.insert ({rowIndex, colIndex}); }
    }
  }
  return prob.second.getSize (*traces.begin ()) == traces.size ();
}

/// Finds all traces (including itself) reachable from a trace.
/// \param[in] prob The problem being solved.
/// \param[in] start The position we are searching from, which must be a non-damaged trace.
/// \return A set of all traces reachable from it.
/// This also exists only for sanity checking.
std::set<Position>
reachable (const Problem& prob, const Position& start) {
  std::set<Position> explored;
  std::set<Position> frontier;
  frontier.insert (start);
  // Because each trace can only be connected to two others, this is pretty much a linear search.
  while (!frontier.empty ()) {
    Position current = *frontier.begin ();
    frontier.erase (frontier.begin ());
    explored.insert (current);
    Position above = {current.first - 1, current.second};
    Trace aboveTrace = prob.at (above.first).at (above.second);
    Position below = {current.first + 1, current.second};
    Trace belowTrace = prob.at (below.first).at (below.second);
    Position left = {current.first, current.second - 1};
    Trace leftTrace = prob.at (left.first).at (left.second);
    Position right = {current.first, current.second + 1};
    Trace rightTrace = prob.at (right.first).at (right.second);
    switch (prob.at (current.first).at (current.second)) {
      case VERTICAL: {
        if (aboveTrace == VERTICAL || aboveTrace == BELOW_LEFT || aboveTrace == BELOW_RIGHT) {
          if (explored.count (above) == 0) { frontier.insert (above); }
        }
        else { assert (aboveTrace == DAMAGED); }
        if (belowTrace == VERTICAL || belowTrace == ABOVE_LEFT || belowTrace == ABOVE_RIGHT) {
          if (explored.count (below) == 0) { frontier.insert (below); }
        }
        else {assert (belowTrace == DAMAGED); }
        break;
      }
      case HORIZONTAL: {
        if (leftTrace == HORIZONTAL || leftTrace == ABOVE_RIGHT || leftTrace == BELOW_RIGHT) {
          if (explored.count (left) == 0) { frontier.insert (left); }
        }
        else { assert (leftTrace == DAMAGED); }
        if (rightTrace == HORIZONTAL || rightTrace == ABOVE_LEFT || rightTrace == BELOW_LEFT) {
          if (explored.count (right) == 0) { frontier.insert (right); }
        }
        else { assert (rightTrace == DAMAGED); }
        break;
      }
      case BELOW_RIGHT: {
        if (belowTrace == VERTICAL || belowTrace == ABOVE_RIGHT || belowTrace == ABOVE_LEFT) {
          if (explored.count (below) == 0) { frontier.insert (below); }
        }
        else { assert (belowTrace == DAMAGED); }
        if (rightTrace == HORIZONTAL || rightTrace == ABOVE_LEFT || rightTrace == BELOW_LEFT) {
          if (explored.count (right) == 0) { frontier.insert (right); }
        }
        else { assert (rightTrace == DAMAGED); }
        break;
      }
      case BELOW_LEFT: {
        if (belowTrace == VERTICAL || belowTrace == ABOVE_RIGHT || belowTrace == ABOVE_LEFT) {
          if (explored.count (below) == 0) { frontier.insert (below); }
        }
        else { assert (belowTrace == DAMAGED); }
        if (leftTrace == HORIZONTAL || leftTrace == ABOVE_RIGHT || leftTrace == BELOW_RIGHT) {
          if (explored.count (left) == 0) { frontier.insert (left); }
        }
        else { assert (leftTrace == DAMAGED); }
        break;
      }
      case ABOVE_RIGHT: {
        if (aboveTrace == VERTICAL || aboveTrace == BELOW_RIGHT || aboveTrace == BELOW_LEFT) {
          if (explored.count (above) == 0) { frontier.insert (above); }
        }
        else { assert (aboveTrace == DAMAGED); }
        if (rightTrace == HORIZONTAL || rightTrace == BELOW_LEFT || rightTrace == ABOVE_LEFT) {
          if (explored.count (right) == 0) { frontier.insert (right); }
        }
        else {assert (rightTrace == DAMAGED); }
        break;
      }
      case ABOVE_LEFT: {
        if (aboveTrace == VERTICAL || aboveTrace == BELOW_RIGHT || aboveTrace == BELOW_LEFT) {
          if (explored.count (above) == 0) { frontier.insert (above); }
        }
        else { assert (aboveTrace == DAMAGED); }
        if (leftTrace == HORIZONTAL || leftTrace == BELOW_RIGHT || leftTrace == ABOVE_RIGHT) {
          if (explored.count (left) == 0) { frontier.insert (left); }
        }
        break;
      }
      default: assert (false && "tried to find reachable locations from an obstruction or damaged trace.");
    }
  }
  return explored;
}

/// \brief Searches for a complete solution to a problem.
/// \param[in] prob The problem to solve.
/// \return A version of the problem in which all damaged traces have been replaced.
Problem
backtrackingSearch (const Problem& prob) {
  size_t traceCount = 0;
  std::vector<AugmentedProblem> frontier;

  // Build the correct existing connected components and count total traces.
  DisjointSetOfPositions set (prob.size (), prob.front ().size ());
  for (size_t rowIndex = 1; rowIndex < prob.size () - 1; rowIndex++) {
    for (size_t colIndex = 1; colIndex < prob.front ().size () - 1; colIndex++) {
      Trace here = prob.at (rowIndex).at (colIndex);
      Trace below = prob.at (rowIndex + 1).at (colIndex);
      Trace beside = prob.at (rowIndex).at (colIndex + 1);
      if ((here == VERTICAL || here == BELOW_RIGHT || here == BELOW_LEFT) && (below == VERTICAL || below == ABOVE_RIGHT || below == ABOVE_LEFT)) {
        set.mergeSets ({rowIndex, colIndex}, {rowIndex + 1, colIndex});
      }
      if ((here == HORIZONTAL || here == BELOW_RIGHT || here == ABOVE_RIGHT) && (beside == HORIZONTAL || beside == BELOW_LEFT || beside == ABOVE_LEFT)) {
        set.mergeSets ({rowIndex, colIndex}, {rowIndex, colIndex + 1});
      }
      if (here != OBSTRUCTION) { ++traceCount; }
    }
  }
  frontier.push_back ({prob, set});

  // Another search, though this one should exit early.
  while (!frontier.empty ()) {
    AugmentedProblem current = frontier.back ();
    frontier.pop_back ();
    size_t damagedCount = 0;
    for (size_t rowIndex = 0; rowIndex < current.first.size (); ++rowIndex) {
      for (size_t colIndex = 0; colIndex < current.first.front ().size (); ++colIndex) {
        if (current.first.at (rowIndex).at (colIndex) == DAMAGED) { ++damagedCount; }
      }
    }

    // If the problem has been solved, return our answer.
    if (damagedCount == 0) {
      assert (allTracesAreDegree2AndInOneLoop(current));
      return current.first;
    }

    // Choose the position with the smallest branching factor (hopefully 1!)
    PositionPlusOptions nextMoves = mostConstrainedDamaged (current);

    // Add problems with each potential replacement for that position to the frontier.
    for (Option option : nextMoves.second) {
      AugmentedProblem next = current;
      next.first.at (nextMoves.first.first).at (nextMoves.first.second) = option.first;
      for (Position nb : {option.second.first, option.second.second}) {
        if (next.first.at (nb.first).at (nb.second) != DAMAGED) { next.second.mergeSets (nb, nextMoves.first); }
      }
      frontier.push_back (next);
    }
  }
  assert (false && "The problem had no solution.");
}

int
main (int argc, char* argv[])
{
  Problem prob = getInput ();
  Problem framed = addFrame (prob);
  fillInAsPossible (framed);
  std::cout << computePrintTime (framed, true) << "\n";
  Problem finished = backtrackingSearch (framed);
  std::cout << computePrintTime (finished, true) << "\n";
  return EXIT_SUCCESS;
}

