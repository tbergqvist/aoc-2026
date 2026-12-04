#include "util.h"
#include <algorithm>
#include <cmath>
#include <ranges>
#include <span>
#include <string>
#include <vector>

constexpr char fileContent[] = {
#embed "./days/4.txt"
  };

bool isSame(std::span<char>& s1, std::span<char>& s2) {
  for (int j = 0; j < s2.size(); ++j) {
    if (s1[j] == '?' && s2[j] != '?') {
      s1[j] = s2[j];
    }
    if (s2[j] == '?' && s1[j] != '?') {
      s2[j] = s1[j];
    }
    if (s1[j] != '?' && s1[j] != s2[j] && s2[j] != '?') {
      return false;
    }
  }
  return true;
}

int findSolutionA() {
  auto barcodes = std::views::split(fileContent, '\n') | std::ranges::to<std::vector<std::string>>();

  int totalInstructions = 0;
  for (const auto& barcode : barcodes) {
    int instructions = barcode.size();
    for (int window = 1; window < barcode.size(); ++window) {
      bool same = true;
      std::string barcodeCopy = barcode;
      std::span<char> bla = barcodeCopy;
      for (int range = 0; range < ceil((double)barcode.size() / window); ++range) {
        auto s1 = bla.subspan(0, window);
        auto s2 = bla.subspan(range * window, std::min((size_t)window, barcode.size() - range * window));
        if (!isSame(s1, s2)) {
          same = false;
          break;
        }
      }
      if (same) {
        instructions = window;
        break;
      }
    }
    totalInstructions += instructions;
  }
  return totalInstructions;
}

int findSolutionB() {
  auto barcode = std::views::filter(
                   fileContent,
                   [](char c) {
                     return c != '\n';
                   }
                 ) |
                 std::ranges::to<std::string>();

  for (int window = 1; window < barcode.size(); ++window) {
    bool same = true;
    std::string barcodeCopy = barcode;
    std::span<char> bla = barcodeCopy;
    for (int range = 0; range < ceil((double)barcode.size() / window); ++range) {
      auto s1 = bla.subspan(0, window);
      auto s2 = bla.subspan(range * window, std::min((size_t)window, barcode.size() - range * window));
      if (!isSame(s1, s2)) {
        same = false;
        break;
      }
    }
    if (same) {
      return window;
    }
  }
  return barcode.size();
}

int main() {
  int a = findSolutionA();
  int b = findSolutionB();
  constLog("A: ", a, " B: ", b);
}