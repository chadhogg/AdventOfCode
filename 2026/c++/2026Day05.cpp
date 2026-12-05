/// \file 2026Day05.cpp
/// \author Chad Hogg
/// \brief My solution to Advent Of Code for 2026-12-05.

#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <format>
#include <set>

using Value = unsigned long long;

struct Button {
  virtual ~Button () {}
  virtual Value apply (Value current) = 0;
};

struct AppendButton : public Button {
  AppendButton (Value a) : A (a) {}
  virtual ~AppendButton () {}
  virtual Value apply (Value current) {
    return current * 10 + A;
  }
  Value A;
};

struct MultiplyButton : public Button {
  MultiplyButton (Value a) : A (a) {}
  virtual ~MultiplyButton () {}
  virtual Value apply (Value current) {
    return current * A;
  }
  Value A;
};

struct DivideButton : public Button {
  DivideButton (Value a) : A (a) {}
  virtual ~DivideButton () {}
  virtual Value apply (Value current) {
    return current / A;
  }
  Value A;
};

struct ReplaceButton : public Button {
  ReplaceButton (Value a, Value b) : A (a), B (b) {}
  virtual ~ReplaceButton () {}
  virtual Value apply (Value current) {
    std::string s = std::to_string (current);
    for (size_t pos = 0; pos < s.size (); ++pos) {
      if (s.at (pos) == (char)A + '0') { s[pos] = (char)B + '0'; }
    }
    return std::stoul (s);
  }
  Value A;
  Value B;
};

struct OctalButton : public Button {
  virtual ~OctalButton () {}
  virtual Value apply (Value current) {
    std::string octal = std::format ("{:o}", current);
    return std::stoul (octal);
  }
};

struct BackspaceButton : public Button {
  virtual ~BackspaceButton () {}
  virtual Value apply (Value current) {
    return current / 10;
  }
};

using Problem = std::vector<Button *>;

Problem
getInput () {
  // NOTE: Assumes that all A and B values are single digits, as the sample and my input are.
  Problem problem;
  std::string word;
  while (std::cin >> word) {
    assert (word[0] == '[');
    assert (word[word.size () - 1] == ']');
    if (word == "[bksp]") {
      problem.push_back (new BackspaceButton ());
    }
    else if (word == "[oct]") {
      problem.push_back (new OctalButton ());
    }
    else if (word.size () == 6 && word.find ("->") != word.size ()) {
      assert (std::isdigit (word.at (1)));
      assert (std::isdigit (word.at (4)));
      Value A = std::stoul (word.substr (1, 1));
      Value B = std::stoul (word.substr (4, 1));
      problem.push_back (new ReplaceButton (A, B));
    }
    else if (word[1] == '/') {
      assert (word.size () == 4);
      assert (std::isdigit (word.at (2)));
      Value A = std::stoul (word.substr (2, 1));
      problem.push_back (new DivideButton (A));
    }
    else if (word[1] == '*') {
      assert (word.size () == 4);
      assert (std::isdigit (word.at (2)));
      Value A = std::stoul (word.substr (2, 1));
      problem.push_back (new MultiplyButton (A));
    }
    else {
      assert (word.size () == 3);
      assert (std::isdigit (word.at (1)));
      Value A= std::stoul (word.substr (1, 1));
      problem.push_back (new AppendButton (A));
    }
  }
  return problem;
}

std::set<Value>
reachableIn (const Problem& prob, size_t number) {
  std::set<Value> results;
  using PartialSolution = std::pair<size_t, Value>;
  std::set<PartialSolution> frontier;
  std::set<PartialSolution> explored;
  frontier.insert ({0, 0});
  while (!frontier.empty ()) {
    PartialSolution current = *frontier.begin ();
    frontier.erase (current);
    explored.insert (current);
    results.insert (current.second);
    if (current.first < number) {
      for (size_t index = 0; index < prob.size (); ++index) {
        PartialSolution next {current.first + 1, prob.at (index)->apply (current.second)};
        if (explored.count (next) == 0) {
          frontier.insert (next);
        }
      }
    }
  }
  return results;
}

std::set<Value>
reachableWithoutFourDigits (const Problem& prob) {
  std::set<Value> results;
  std::set<Value> frontier;
  std::set<Value> explored;
  frontier.insert ({0, 0});
  while (!frontier.empty ()) {
    Value current = *frontier.begin ();
    frontier.erase (current);
    explored.insert (current);
    results.insert (current);
    for (size_t index = 0; index < prob.size (); ++index) {
      Value next = prob.at (index)->apply (current);
      if (explored.count (next) == 0 && next < 10000) {
        frontier.insert (next);
      }
    }
  }
  return results;
}


Value
sum (const std::set<Value>& values) {
  Value result = 0;
  for (Value v : values) {
    //std::cout << v << "\n";
    result += v;
  }
  return result;
}

int
main (int argc, char* argv[])
{
  Problem prob = getInput ();
  std::cout << sum (reachableIn (prob, 3)) << "\n";
  std::cout << sum (reachableWithoutFourDigits(prob)) << "\n";
  for (Button* button : prob) {
    delete button;
  }
  return EXIT_SUCCESS;
}

