#include <algorithm>
#include <cstdlib>
#include <fmt/base.h>
#include <fmt/core.h>
#include <fstream>
#include <string>
#include <unordered_map>

int main(int argc, char *argv[]) {

  if (argc < 2) {
    fmt::println("Pass input file");
    return EXIT_FAILURE;
  }

  int total = 1;
  const std::string file_name = argv[1];
  std::unordered_map<std::string, int> ids;

  std::string id;
  std::ifstream fp(file_name);

  while (getline(fp, id)) {
    if (ids.find(id) != ids.end())
      ids[id]++;
    else
      ids.emplace(id, 0);
  }

  for (int i = 0; i < 3; ++i) {
    /*
        auto it = std::max_element(
            ids.begin(), ids.end(),
            [](const auto &l, const auto &r) { return l.second < r.second; });
    */

    auto it = std::min_element(
        ids.begin(), ids.end(),
        [](const auto &l, const auto &r) { return l.second < r.second; });

    total *= std::stoi(it->first);
    ids.erase(it);
  }

  fmt::println("{}", total);

  return EXIT_SUCCESS;
}
