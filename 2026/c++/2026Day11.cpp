/// \file 2026Day11.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-11.


#include <iostream>
#include <string>
#include <cassert>
#include <set>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>
#include <cstdio>

using Number = long long;

enum Operation {
  OP_ADD,
  OP_SUBTRACT
};

enum Condition {
  COND_LESS_THAN,
  COND_GREATER_THAN,
  COND_NONE
};

struct Instruction {
  Number amount;
  Operation op;
  Condition condition;
  Number threshold;

  void
  execute (Number& acc) const {
    if (condition == COND_NONE 
      || (condition == COND_LESS_THAN && acc < threshold) 
      || (condition == COND_GREATER_THAN && acc > threshold)) {
      if (op == OP_ADD) { acc += amount; }
      else { acc = amount - acc; }
    }
  }
};

using Program = std::vector<Instruction>;

Program
getInput () {
  Program prog;
  std::string line;
  Number n;
  char c;
  Number t;
  while (std::getline (std::cin, line)) {
    if (sscanf (line.c_str (), "acc = acc + %lld if acc %c %lld", &n, &c, &t) == 3) {
      assert (c == '<' || c == '>');
      prog.push_back ({n, OP_ADD, (c == '<' ? COND_LESS_THAN : COND_GREATER_THAN), t});
    }
    else if (sscanf (line.c_str (), "acc = %lld - acc if acc %c %lld", &n, &c, &t) == 3) {
      assert (c == '<' || c == '>');
      prog.push_back ({n, OP_SUBTRACT, (c == '<' ? COND_LESS_THAN : COND_GREATER_THAN), t});
    }
    else if (sscanf (line.c_str (), "acc = acc + %lld", &n)) {
      prog.push_back ({n, OP_ADD, COND_NONE, 0});
    }
    else if (sscanf (line.c_str (), "acc = %lld - acc", &n)) {
      prog.push_back ({n, OP_SUBTRACT, COND_NONE, 0});
    }
    else {
      std::cerr << "What is this? \"" + line + "\"\n";
      assert (false && "Bad instruction");
    }
  }
  return prog;
}

Number
execute (const Program& prog, Number initial) {
  Number acc = initial;
  for (const Instruction& inst : prog) {
    inst.execute (acc);
  }
  return acc;
}

int
main (int argc, char* argv[])
{
  Program prog = getInput ();
  std::cout << execute (prog, 2026) << "\n";
  return EXIT_SUCCESS;
}

