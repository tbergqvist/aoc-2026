#include <iostream>

template <class... Ts>
constexpr void constLog(const Ts&... xs) {
  if !consteval {
    (std::cout << ... << xs);
  }
}