#include <algorithm>
#include <charconv>
#include <functional>
#include <iostream>
#include <ranges>
#include <utility>
#include <vector>

template <class... Ts>
constexpr void constLog(const Ts&... xs) {
  if !consteval {
    (std::cout << ... << xs);
  }
}

constexpr int find_solution() {
  const char fileContent[] = {
#embed "./days/1.txt"
    };
  auto nonEmptyLine = [](auto l) {
    return !std::ranges::empty(l);
  };

  auto lineToInt = [](auto line) {
    int n = 0;
    std::from_chars(line.data(), line.data() + line.size(), n);
    return n;
  };

  auto numbers = std::views::split(fileContent, '\n') | std::views::filter(nonEmptyLine) |
                 std::views::transform(lineToInt) | std::ranges::to<std::vector>();
  std::ranges::sort(numbers);

  auto biggestNumbers = numbers | std::views::chunk_by(std::ranges::equal_to{}) | std::views::transform([](auto chunk) {
                          return std::pair{chunk.front(), std::ranges::ssize(chunk)};
                        }) |
                        std::ranges::to<std::vector>();

  std::ranges::sort(biggestNumbers, [](const auto& a, const auto& b) {
    return a.second < b.second;
  });

  return biggestNumbers[0].first * biggestNumbers[1].first * biggestNumbers[2].first;
}

int main() {
  constexpr int s = find_solution();
  std::cout << s;
}
