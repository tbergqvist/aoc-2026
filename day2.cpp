#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

template <class... Ts>
constexpr void constLog(const Ts&... xs) {
  if !consteval {
    (std::cout << ... << xs);
  }
}

// "rvbgyo"

constexpr int charToDistance(char c) {
  switch (c) {
    case 'r':
      return 1;
    case 'o':
      return 2;
    case 'y':
      return 3;
    case 'g':
      return 4;
    case 'b':
      return 5;
    case 'v':
      return 6;
  }
  throw "unknown char";
}

constexpr int charToSort(char c) {
  switch (c) {
    case 'r':
      return 1;
    case 'o':
      return 6;
    case 'y':
      return 5;
    case 'g':
      return 4;
    case 'b':
      return 3;
    case 'v':
      return 2;
  }
  throw "unknown char";
}

constexpr char fileContent[] = {
#embed "./days/2.txt"
  };

constexpr int findSolutionA() {
  int currentPosition = 1;
  int totalDistance = 0;
  for (auto c : fileContent) {
    int nextPosition = charToDistance(c);
    int distance = 0;
    if (currentPosition == nextPosition) {
      distance = 6;
    } else if (currentPosition > nextPosition) {
      distance = (6 - currentPosition + nextPosition);
    } else {
      distance = nextPosition - currentPosition;
    }
    totalDistance += distance;
    constLog("distance:", distance, "total: ", totalDistance, "\n");
    currentPosition = nextPosition;
  }

  return totalDistance;
}

constexpr int findSolutionB() {
  int currentPosition = 1;
  int totalDistance = 0;
  std::vector<char> positions(std::begin(fileContent), std::end(fileContent));
  std::sort(positions.begin(), positions.end(), [](char a, char b) {
    return charToSort(a) < charToSort(b);
  });

  for (auto c : positions) {
    int nextPosition = charToDistance(c);
    int distance = 0;
    if (currentPosition == nextPosition) {
      distance = 6;
    } else if (currentPosition > nextPosition) {
      distance = (6 - currentPosition + nextPosition);
    } else {
      distance = nextPosition - currentPosition;
    }
    totalDistance += distance;
    currentPosition = nextPosition;
  }

  return totalDistance;
}

int main() {
  constexpr int a = findSolutionA();
  constexpr int b = findSolutionB();
  constLog("A: ", a, " B: ", b);
}
