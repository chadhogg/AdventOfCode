/// \file 2026Day10.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-10.

// Thought process for part 1:
// 1) Each region can be solved independently.
//    Furthermore, it appears that most regions can be divided into entirely independent subregions.
//    So let's start by splitting them up, with splitRegions().
// 2) To solve a subregion with only one robot, I can do a straightforward search.
// 3) To solve a subregion with multiple robots is trickier because the optimal solution may require interleaving.
// 4) Good news: on both the sample any my input, the multiple robot case never happens!

#include <iostream>
#include <string>
#include <cassert>
#include <set>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>

using Tile = char;
const Tile TILE_PATH = '.';
const Tile TILE_CRYSTAL = '#';
const Tile TILE_ROBOT = '@';
const Tile TILE_SHELTER = 'S';
const std::set<Tile> TILE_TYPES = {TILE_PATH, TILE_CRYSTAL, TILE_ROBOT, TILE_SHELTER};

using Region = std::vector<std::string>;
using Problem = std::vector<Region>;

struct Direction {
  char name;
  int rowOffset;
  int colOffset;
};

const Direction UP {'U', -1, 0};
const Direction DOWN {'D', 1, 0};
const Direction LEFT {'L', 0, -1};
const Direction RIGHT { 'R', 0, 1};

const std::vector<Direction> DIRECTIONS = {UP, DOWN, LEFT, RIGHT};

struct Position {
  int row;
  int col;
  auto operator<=>(const Position&) const = default;
  bool operator==(const Position&) const = default;
};

struct SubRegion {
  Region tiles;
  int originalRegionIndex;
};

const Position INVALID_POS = {-1, -1};

using SingleRobotPlan = std::vector<Direction>;

Problem
getInput () {
  Problem prob;
  Region currentRegion;
  std::string line;
  while (std::getline (std::cin, line)) {
    if (line == "") {
      prob.push_back (currentRegion);
      currentRegion.clear ();
    }
    else {
      currentRegion.push_back (line);
    }
  }
  if (!currentRegion.empty ()) {
    prob.push_back (currentRegion);
  }
  for (const Region& r : prob) {
    assert (!r.empty ());
    for (size_t rowNum = 0; rowNum < r.size (); ++rowNum) {
      assert (r.at (rowNum).size () == r.front ().size ());
      for (size_t colNum = 0; colNum < r.at (rowNum).size (); ++colNum) {
        assert (TILE_TYPES.count (r.at (rowNum).at (colNum)) == 1);
        if (rowNum == 0 || rowNum == r.size () - 1 || colNum == 0 || colNum == r.at (rowNum).size () - 1) {
          assert (r.at (rowNum).at (colNum) == TILE_CRYSTAL);
        }
      }
    }
  }
  return prob;
}

/// \brief Searches a region for any non-crystal tile.
/// \param[in] The region to search in.
/// \return Any position that contains a non-crystal tile, or INVALID_POS if there are none.
Position
findNonCrystal (const Region& region) {
  for (int rowIndex = 1; rowIndex < (int)region.size () - 1; ++rowIndex) {
    for (int colIndex = 1; colIndex < (int)region.front ().size () - 1; ++colIndex) {
      if (region.at (rowIndex).at (colIndex) != TILE_CRYSTAL) { return {rowIndex, colIndex}; }
    }
  }
  return INVALID_POS;
}

/// \brief Extracts a subregion from a region.
/// \param[in] region The region to extract from.
/// \param[in] start A position within the subregion that should be extracted.
/// \return A subregion containing only tiles reachable from start (all others will be crystal).
/// \post The extracted region will have been replaced with only TILE_CRYSTAL in the original region.
Region
extractSubRegion (Region& region, const Position& start) {
  assert (start.row > 0 && start.row < (int)region.size () - 1 && start.col > 0 && start.col < (int)region.front ().size () - 1);
  assert (region.at (start.row).at (start.col) != TILE_CRYSTAL);
  std::set<Position> explored;
  std::set<Position> frontier;
  frontier.insert (start);
  while (!frontier.empty ()) {
    Position current = *frontier.begin ();
    frontier.erase (current);
    assert (region.at (current.row).at (current.col) != TILE_CRYSTAL);
    explored.insert (current);
    for (Direction dir : DIRECTIONS) {
      Position next = {current.row + dir.rowOffset, current.col + dir.colOffset};
      if (region.at (next.row).at (next.col) != TILE_CRYSTAL) {
        if (explored.count (next) == 0) { frontier.insert (next); }
      }
    }
  }
  Region extracted = region;
  for (int rowIndex = 1; rowIndex < (int)region.size () - 1; ++rowIndex) {
    for (int colIndex = 1; colIndex < (int)region.front ().size () - 1; ++colIndex) {
      if (explored.count ({rowIndex, colIndex}) == 1) {
        region[rowIndex][colIndex] = TILE_CRYSTAL;
      }
      else {
        extracted[rowIndex][colIndex] = TILE_CRYSTAL;
      }
    }
  }
  return extracted;
}

/// \brief Divides each region in the problem into subregions, based on a flood-fill algorithm.
/// \param[in] prob The original problem.
/// \return A variant of the problem in which regions have been divided into subregions.
std::vector<SubRegion>
splitRegions (const Problem& prob) {
  std::vector<SubRegion> subRegions;
  for (int regionIndex = 0; regionIndex < (int)prob.size (); ++regionIndex) {
    Region regionCopy = prob.at (regionIndex);
    Position subRegionStart = findNonCrystal (regionCopy);
    while (subRegionStart != INVALID_POS) {
      Region extracted = extractSubRegion (regionCopy, subRegionStart);
      subRegions.push_back ({extracted, regionIndex});
      subRegionStart = findNonCrystal (regionCopy);
    }
  }
  return subRegions;
}

/// \brief Uses breadth-first search to find the fewest-moves plan to get a robot to its shelter.
/// \param[in] A region that contains a single robot and single shelter.
/// \return A minimum-moves path to get the robot to the shelter.
SingleRobotPlan
bfsSingleRobotRegion (const Region& region) {
  Position start = INVALID_POS;
  Position shelter = INVALID_POS;
  for (int rowIndex = 1; rowIndex < (int)region.size (); ++rowIndex) {
    for (int colIndex = 1; colIndex < (int)region.front ().size (); ++colIndex) {
      if (region.at (rowIndex).at (colIndex) == TILE_ROBOT) {
        assert (start == INVALID_POS);
        start = {rowIndex, colIndex};
      }
      if (region.at (rowIndex).at (colIndex) == TILE_SHELTER) {
        assert (shelter == INVALID_POS);
        shelter = {rowIndex, colIndex};
      }
    }
  }
  std::queue<Position> frontier;
  frontier.push ({start});
  std::map<Position, Position> previousPositions;
  while (!frontier.empty ()) {
    Position current = frontier.front ();
    frontier.pop ();
    if (current == shelter) {
      SingleRobotPlan plan;
      while (current != start) {
        Position previous = previousPositions.at (current);
        for (const Direction dir : DIRECTIONS) {
          if (current == Position {previous.row + dir.rowOffset, previous.col + dir.colOffset}) {
            plan.push_back (dir);
          }
        }
        current = previous;
      }
      std::reverse (plan.begin (), plan.end ());
      return plan;
    }
    for (Direction direction : DIRECTIONS) {
      Position next = {current.row + direction.rowOffset, current.col + direction.colOffset};
      if (region.at (next.row).at (next.col) != TILE_CRYSTAL) {
        if (previousPositions.count (next) == 0) {
          previousPositions[next] = current;
          frontier.push (next);
        }
      }
    }
  }
  assert (false && "Could not find a solution");
}


long long
part1 (const std::vector<SubRegion>& subRegions) {
  std::vector<long long> regionTotals;
  size_t count = 0;
  for (const SubRegion& subRegion : subRegions) {
    SingleRobotPlan plan = bfsSingleRobotRegion (subRegion.tiles);
    if ((int)regionTotals.size () == subRegion.originalRegionIndex) {
      regionTotals.push_back (0);
    }
    regionTotals[subRegion.originalRegionIndex] += plan.size ();
    ++count;
    std::cout << "Solved " << count << " of " << subRegions.size () << " subregions.\n";
  }
  long long product = 1;
  for (long long total : regionTotals) {
    product *= total;
  }
  return product;
}

int
main (int argc, char* argv[])
{
  Problem prob = getInput ();
  std::vector<SubRegion> subRegions = splitRegions(prob);
  std::cout << part1 (subRegions) << "\n";
  return EXIT_SUCCESS;
}

