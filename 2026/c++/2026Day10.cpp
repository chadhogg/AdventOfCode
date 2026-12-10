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
// Thought process for part 2:
// 1) I should be able to do the same thing, its just now on a tuple of positions, one for each robot in the region.
// 2) BFS this way is using way too much memory.
// 3) The furthest any individual robot still needs to move is an admissible heuristic, and hopefully close to the true cost.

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

using CostMap = std::vector<std::vector<int>>;

/// \brief Finds the costs to get from each reachable position in a region to its shelter.
/// \param[in] region The region to search in.
/// \return A 2-d array of costs.
CostMap
buildCostMapForSingleRobotRegion (const Region& region) {
  const int UNREACHABLE = 10000;
  CostMap costs;
  for (size_t rowIndex = 0; rowIndex < region.size (); ++rowIndex) {
    costs.push_back (std::vector<int> (region.front ().size (), UNREACHABLE));
  }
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
  frontier.push ({shelter});
  costs[shelter.row][shelter.col] = 0;
  while (!frontier.empty ()) {
    Position current = frontier.front ();
    frontier.pop ();
    for (Direction direction : DIRECTIONS) {
      Position next = {current.row + direction.rowOffset, current.col + direction.colOffset};
      if (region.at (next.row).at (next.col) != TILE_CRYSTAL) {
        if (costs[next.row][next.col] == UNREACHABLE) {
          costs[next.row][next.col] = costs[current.row][current.col] + 1;
          frontier.push (next);
        }
        else {
          assert (costs[next.row][next.col] <= costs[current.row][current.col] + 1);
        }
      }
    }
  }
  return costs;
}

/// \brief Finds the maximum cost for any robot in a region to move directly to its shelter.
/// \param[in] positions The position of each robot.
/// \param[in] maps The cost maps for each robot.
/// \return The largest cost map value for where a robot is located.
int
maxFutureCost (const std::vector<Position>& positions, const std::vector<CostMap>& maps) {
  int largest = 0;
  for (size_t index = 0; index < positions.size (); ++index) {
    const Position& pos = positions.at (index);
    largest = std::max (largest, maps.at (index).at (pos.row).at (pos.col));
  }
  return largest;
}

/// \brief Finds the length of the shortest broadcast message for a region.
/// \param[in] subRegions All the part of this region.
/// \return The length of the shortest message.
long long
aStarMultipleRobotRegion (const std::vector<Region>& subRegions) {
  using Positions = std::vector<Position>;
  Positions starts;
  Positions shelters;
  std::vector<CostMap> estimatedFutureCosts;
  for (const Region& sub : subRegions) {
    Position start = INVALID_POS;
    Position shelter = INVALID_POS;
    for (int rowIndex = 1; rowIndex < (int)sub.size (); ++rowIndex) {
      for (int colIndex = 1; colIndex < (int)sub.front ().size (); ++colIndex) {
        if (sub.at (rowIndex).at (colIndex) == TILE_ROBOT) {
          assert (start == INVALID_POS);
          start = {rowIndex, colIndex};
        }
        if (sub.at (rowIndex).at (colIndex) == TILE_SHELTER) {
          assert (shelter == INVALID_POS);
          shelter = {rowIndex, colIndex};
        }
      }
    }
    starts.push_back (start);
    shelters.push_back (shelter);
    estimatedFutureCosts.push_back (buildCostMapForSingleRobotRegion (sub));
  }

  struct SearchNode {
    long long totalEstimatedCost;
    long long costSoFar;
    long long estimatedFutureCost;
    Positions state;
    auto operator<=> (const SearchNode&) const = default;
  };
  std::priority_queue<SearchNode, std::vector<SearchNode>, std::greater<>> frontier;
  frontier.push ({maxFutureCost (starts, estimatedFutureCosts), 0, maxFutureCost (starts, estimatedFutureCosts), starts});
  std::map<Positions, Positions> previousPositions;
  std::map<Positions, long long> costs;
  previousPositions[starts] = starts;
  costs[starts] = 0;
  while (!frontier.empty ()) {
    SearchNode currents = frontier.top ();
    frontier.pop ();
    if (currents.state == shelters) {
      return currents.costSoFar;
    }
    if (currents.costSoFar > costs.at (currents.state)) { continue; }
    for (Direction direction : DIRECTIONS) {
      Positions nexts = {};
      for (size_t regionIndex = 0; regionIndex < subRegions.size (); ++regionIndex) {
        Position next = {currents.state[regionIndex].row + direction.rowOffset, currents.state[regionIndex].col + direction.colOffset};
        if (subRegions.at (regionIndex).at (next.row).at (next.col) == TILE_CRYSTAL) {
          // Stays still.
          nexts.push_back (currents.state[regionIndex]);
        }
        else {
          // Moves
          nexts.push_back (next);
        }
      }
      long long newCost = currents.costSoFar + 1;
      auto it = costs.find (nexts);
      if (it == costs.end () || newCost < it->second) {
        costs[nexts] = newCost;
        int mfc = maxFutureCost (nexts, estimatedFutureCosts);
        frontier.push ({newCost + mfc, newCost, mfc, nexts});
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

long long
part2 (const std::vector<SubRegion>& subRegions) {
  long long total = 1;
  std::vector<std::vector<Region>> rejoinedRegions;
  for (const SubRegion& sub : subRegions) {
    if ((int)rejoinedRegions.size () == sub.originalRegionIndex) { rejoinedRegions.push_back ({}); }
    rejoinedRegions[sub.originalRegionIndex].push_back (sub.tiles);
  }
  for (const std::vector<Region>& group : rejoinedRegions) {
    total *= aStarMultipleRobotRegion(group);
  }
  return total;
}

int
main (int argc, char* argv[])
{
  Problem prob = getInput ();
  std::vector<SubRegion> subRegions = splitRegions(prob);
  std::cout << part1 (subRegions) << "\n";
  std::cout << part2 (subRegions) << "\n";
  return EXIT_SUCCESS;
}

