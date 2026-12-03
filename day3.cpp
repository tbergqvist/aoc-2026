#include "util.h"
#include <ranges>
#include <vector>

constexpr char fileContent[] = {
#embed "./days/3.txt"
  };

constexpr int findSolutionA() {
  auto lineToArray = [](auto l) {
    return std::ranges::to<std::vector<char>>(l);
  };

  auto forest = std::views::split(fileContent, '\n') | std::views::transform(lineToArray) |
                std::ranges::to<std::vector<std::vector<char>>>();

  int trees = 0;
  for (int y = 0; y < forest.size(); ++y) {
    for (int x = 0; x < forest[y].size(); ++x) {
      if (forest[y][x] == '#') {
        for (int x2 = x + 1; x2 < forest[y].size(); ++x2) {
          int distance = x2 - x;
          int y2 = y + distance;
          if (y2 >= forest.size()) {
            break;
          }
          if (forest[y][x2] == '#' && forest[y + distance][x] == '#' && forest[y + distance][x2] == '#') {
            ++trees;
          }
        }
      }
    }
  }
  return trees;
}

constexpr int findSolutionB() {
  auto lineToArray = [](auto l) {
    return std::ranges::to<std::vector<char>>(l);
  };

  auto forest = std::views::split(fileContent, '\n') | std::views::transform(lineToArray) |
                std::ranges::to<std::vector<std::vector<char>>>();

  int trees = 0;
  for (int y = 0; y < forest.size(); ++y) {
    for (int x = 0; x < forest[y].size(); ++x) {
      if (forest[y][x] == '#') {
        for (int distance = 1; (distance + x) < forest[y].size(); ++distance) {
          for (int rot = 0; rot <= x; ++rot) {
            if (y + rot >= forest.size() || (y + distance + rot) >= forest.size()) {
              break;
            }

            if (
              forest[y + rot][x + distance] == '#' && forest[y + distance][x - rot] == '#' &&
              forest[y + distance + rot][x + distance - rot] == '#'
            ) {
              ++trees;
            }
          }
        }
      }
    }
  }
  return trees;
}

int main() {
  constexpr int a = findSolutionA();
  constexpr int b = findSolutionB();
  constLog("A: ", a, " B: ", b);
}