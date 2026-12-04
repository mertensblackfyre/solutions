#include <algorithm>
#include <cstdlib>
#include <fmt/base.h>
#include <fmt/core.h>
#include <fstream>
#include <string>
#include <vector>

class Solution {

protected:
  std::string pattern = "roygbv";

public:
  std::string solver_two(const std::string &program) {
    std::vector<std::pair<char, int>> vec;
    for (char c : program) {
      switch (c) {
      case 'r':
        vec.push_back({c, 6});
        break;
      case 'o':
        vec.push_back({c, 1});
        break;
      case 'y':
        vec.push_back({c, 2});
        break;
      case 'g':
        vec.push_back({c, 3});
        break;
      case 'b':
        vec.push_back({c, 4});
        break;
      case 'v':
        vec.push_back({c, 5});
        break;
      }
    }

    std::string str = "";
    std::sort(vec.begin(), vec.end(), [](const auto &a, const auto &b) {
      if (a.second != b.second) {
        return a.second > b.second;
      }

      return a.second < b.second;
    });

    for (const auto &[key, val] : vec)
      str.push_back(key);

    return str;
  };
  void solver_one(const std::string &program) {
    int total = 0;
    int program_pointer = 0;
    int pattern_pointer = 0;
    int distance = 0;

    char p;
    if (pattern.at(0) == program[program_pointer])
      total += 6;

    while (program_pointer < program.size()) {

      if (pattern_pointer == pattern.size()) {
        p = pattern.at(0);
        pattern_pointer = 0;
      }
      p = pattern.at(pattern_pointer);

      if (p != program[program_pointer]) {
        pattern_pointer++;
        distance++;
      } else {
        total += distance;
        program_pointer++;
        pattern_pointer++;
        distance = 1;
      }
    }

    fmt::println("{}", total);
  };
};

int main(int argc, char *argv[]) {

  Solution solver;

  if (argc < 2) {
    fmt::println("Pass input file");
    return EXIT_FAILURE;
  }

  const std::string file_name = argv[1];

  std::string program;
  std::ifstream fp(file_name);
  getline(fp, program);

  std::string m = solver.solver_two(program);
  solver.solver_one(m);

  return EXIT_SUCCESS;
};
