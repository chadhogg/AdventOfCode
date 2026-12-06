/// \file 2026Day06.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-06.

#include <cstddef>
#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <set>
#include <map>
#include <algorithm>

// Number of points  :  1   9  25  49
// Distance to center:  0   2   4   6

using Light = long;

struct Graph {
  std::set<Light> lights;
  std::map<Light, std::set<Light>> wires;
};

using Problem = Graph;
using Grid = std::vector<std::vector<Light>>;

size_t
intSquareRoot (size_t n) {
  for (size_t i = 1; i < n; ++i) {
    if (i * i == n) { return i; }
  }
  return 0;
}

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
  for (Light l : prob.lights) {
    assert (prob.wires.at (l).size () >= 2);
    assert (prob.wires.at (l).size () <= 4);
  }
  size_t root = intSquareRoot (prob.lights.size ());
  assert (root % 2 == 1);
  return prob;
}

using Path = std::vector<Light>;

Path
shortestPath (const Problem& prob, Light source, Light destination, size_t max) {
  // A depth-limited depth-first search, because BFS ate all of my memory.
  std::vector<Path> frontier;
  frontier.push_back ({source});
  while (!frontier.empty ()) {
    Path current = frontier.back ();
    frontier.pop_back ();
    if (current.back () == destination) { return current; }
    if (current.size () > max) {
      // Anything longer than this will be too long, so give up on it.
      continue;
    }
    for (Light l : prob.wires.at (current.back ())) {
      if (std::find (current.begin (), current.end (), l) == current.end ()) {
        Path next = current;
        next.push_back (l);
        frontier.push_back (next);
      }
    }
  }
  return {};
}

bool
shortestPathIsExactly (const Problem& prob, Light source, Light destination, size_t desiredLength) {
  // Idea: Use Iterative Deepening to determine whether or not the shortest path between two points has a certain length.
  for (size_t length = 0; length <= desiredLength; ++length) {
    Path shortest = shortestPath (prob, source, destination, length);
    if (shortest.size () != 0) {
      return (length == desiredLength);
    }
    std::cout << "Tried " << length << " without finding a path.\n";
  }
  return false;
}

std::vector<Light>
findCorners (const Problem& prob) {
  std::vector<Light> corners;
  for (Light l : prob.lights) {
    if (prob.wires.at (l).size () == 2) { corners.push_back (l); }
  }
  assert (corners.size () == 4);
  return corners;
}

Light
part1 (const Problem& prob) {
  // Idea: Actually placing stuff on the grid will be hard, so don't bother.
  //       There are exactly 4 corners, and we can easily identify them.
  //       There should be exactly one light that is sqrt(n) - 1 from each corner.
  //       Finding it shouldn't be too hard, right?
  // Result: It was too hard.  Solves the sample instantly, but gave up on mine after 2.5 hours.
  std::vector<Light> corners = findCorners (prob);
  size_t expectedDistance = ((intSquareRoot (prob.lights.size ()) / 2) * 2);
  std::set<Light> equidistantFromAllCorners;
  for (Light l : prob.lights) {
    if (shortestPathIsExactly (prob, l, corners[0], expectedDistance)
      && shortestPathIsExactly (prob, l, corners[1], expectedDistance)
      && shortestPathIsExactly (prob, l, corners[2], expectedDistance)
      && shortestPathIsExactly (prob, l, corners[3], expectedDistance)) {
      equidistantFromAllCorners.insert (l);
    }
  }
  assert (equidistantFromAllCorners.size () == 1);
  return *equidistantFromAllCorners.begin ();
}

Grid
buildGrid (const Problem& prob) {
  size_t width = intSquareRoot(prob.lights.size ());
  std::cout << "Width is " << width << "\n";
  Grid grid;
  grid.push_back (std::vector <Light> (width));
  std::set<Light> unused = prob.lights;
  std::vector<Light> corners = findCorners (prob);
  // Arbitrarily choose a corner to be the upper-left.
  grid[0][0] = corners[0];
  unused.erase (grid[0][0]);
  // There should be exactly two lights that touch it.
  // Arbitrarily pick one to go to its right.
  assert (prob.wires.at (grid[0][0]).size () == 2);
  grid[0][1] = *prob.wires.at (grid[0][0]).begin ();
  unused.erase (grid[0][1]);
  // For most of the rest of the top row, there should be exactly one connected on the left
  //   that has three neighbors.
  for (size_t x = 2; x < width - 1; ++x) {
    std::set<Light> found;
    for (Light l : prob.wires.at (grid[0][x - 1])) {
      if (unused.count (l) == 1 && prob.wires.at (l).size () == 3) {
        found.insert (l);
      }
    }
    assert (found.size () == 1);
    grid[0][x] = *found.begin ();
    unused.erase (grid[0][x]);
  }
  // The final one should be a corner connected on the left.
  std::set<Light> found;
  for (Light l : corners) {
    if (l != grid[0][0]) {
      if (prob.wires.at (l).count (grid[0][width - 2]) == 1) {
        found.insert (l);
      }
    }
  }
  assert (found.size () == 1);
  grid[0][width - 1] = *found.begin ();
  unused.erase (grid[0][width - 1]);
  // For each remaining space, there should be exactly one unused light that is
  //   directly attached to the space above it.
  for (size_t y = 1; y < width; ++y) {
    grid.push_back (std::vector<Light> (width));
    for (size_t x = 0; x < width; ++x) {
      Light above = grid[y - 1][x];
      std::set<Light> found;
      for (Light l : unused) {
        if (prob.wires.at (above).count (l) != 0) {
          found.insert (l);
        }
      }
      assert (found.size () == 1);
      grid[y][x] = *found.begin ();
      unused.erase (grid[y][x]);
    }
  }
  assert (unused.empty ());
  return grid;
}

Light
part1attempt2 (const Grid& grid) {
  return grid.at(grid.size () / 2).at (grid.size () / 2);
}

std::pair<long, long>
findInGrid (const Grid& grid, Light l) {
  for (size_t y = 0; y < grid.size (); ++y) {
    for (size_t x = 0; x < grid.size (); ++x) {
      if (grid.at (y).at (x) == l) {
        return {x, y};
      }
    }
  }
  assert (false);
  return {-1, -1};
}

std::pair<long, long>
part2 (const Problem& prob, const Grid& grid) {
  // Hey, we're translating from one coordinate system to another!
  // Good thing I'm teaching Computer Graphics this semester.
  std::pair<long, long> indicesOf1 = findInGrid (grid, 1);
  std::pair<long, long> indicesOf2 = findInGrid (grid, 2);
  std::pair<long, long> indicesOf3 = findInGrid (grid, 3);
  std::pair<long, long> indicesOf2026 = findInGrid (grid, 2026);
  std::vector<std::vector<long>> before = { {indicesOf1.first, indicesOf2.first, indicesOf3.first},
                                            {indicesOf1.second, indicesOf2.second, indicesOf3.second},
                                            {1, 1, 1}};
  std::vector<std::vector<long>> after = { {47, 29, 56},
                                           {30, 59, 35},
                                          {1, 1, 1}};
  // We need to find a matrix T such that T * B = A
  // So T = A * inv(B)
  long determinant = before[0][0] * (before[1][1] - before[1][2]) - before[0][1] * (before[1][0] - before[1][2]) + before[0][2] * (before[1][0] - before[1][1]);
  assert (determinant != 0);
  std::vector<std::vector<long>> adjugate = { {0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
  adjugate[0][0] = before[1][1] - before[1][2];
  adjugate[0][1] = before[0][2] - before[0][1];
  adjugate[0][2] = before[0][1] * before[1][2] - before[0][2] * before[1][1];
  adjugate[1][0] = before[1][2] - before[1][0];
  adjugate[1][1] = before[0][0] - before[0][2];
  adjugate[1][2] = before[0][2] * before[1][0] - before[0][0] * before[1][2];
  adjugate[2][0] = before[1][0] - before[1][1];
  adjugate[2][1] = before[0][1] - before[0][0];
  adjugate[2][2] = before[0][0] * before[1][1] - before[0][1] * before[1][0];

  std::vector<std::vector<long>> num = { {0, 0, 0}, {0, 0, 0}, {0, 0, 0} };
  for (size_t row = 0; row < 3; ++row) {
    for (size_t col = 0; col < 3; ++col) {
      for (size_t k = 0; k < 3; ++k) {
        num[row][col] += after[row][k] * adjugate[k][col];
      }
    }
  }

  std::vector<std::vector<long>> transform = { {0, 0, 0}, {0, 0, 0}, {0, 0, 0} };
  for (size_t row = 0; row < 3; ++row) {
    for (size_t col = 0; col < 3; ++col) {
      assert (num[row][col] % determinant == 0);
      transform[row][col] = num[row][col] / determinant;
    }
  }
  assert (transform[2][0] == 0);
  assert (transform[2][1] == 0);
  assert (transform[2][2] == 1);
  std::pair<long, long> coordinatesOf2026 = 
    { transform[0][0] * indicesOf2026.first + transform[0][1] * indicesOf2026.second + transform[0][2],
      transform[1][0] * indicesOf2026.first + transform[1][1] * indicesOf2026.second + transform[1][2] };
  return coordinatesOf2026;
}

int
main (int argc, char* argv[])
{
  Problem prob = getInput ();
  Grid grid = buildGrid (prob);
  std::cout << part1attempt2 (grid) << "\n";
  std::pair<long, long> coordinates = part2 (prob, grid);
  std::cout << coordinates.first << "," << coordinates.second << "\n";
  return EXIT_SUCCESS;
}

