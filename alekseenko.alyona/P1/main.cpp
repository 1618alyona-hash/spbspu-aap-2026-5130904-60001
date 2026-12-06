#include <cstddef>
#include <iostream>

namespace alekseenko {
  const int inputError = 1;
  const int calcError = 2;
  const std::size_t singleLen = 1;
  const std::size_t minLocalMinCount = 2;

  struct Stats {
    std::size_t count = 0;
    int prev = 0;
    int prevPrev = 0;
    std::size_t runLen = 0;
    std::size_t maxLen = 0;
    std::size_t locMin = 0;
  };

  void updateStats(Stats & stats, int number)
  {
    if ((stats.count > 0) && (number >= stats.prev)) {
      ++stats.runLen;
    } else {
      stats.runLen = singleLen;
    }
    if (stats.runLen > stats.maxLen) {
      stats.maxLen = stats.runLen;
    }
    const bool hasTwoPrev = stats.count >= minLocalMinCount;
    if (hasTwoPrev && (stats.prev < stats.prevPrev) && (stats.prev < number)) {
      ++stats.locMin;
    }
    stats.prevPrev = stats.prev;
    stats.prev = number;
    ++stats.count;
  }
}

int main()
{
  alekseenko::Stats stats;
  int number = 0;
  while ((std::cin >> number) && (number != 0)) {
    alekseenko::updateStats(stats, number);
  }
  if (!std::cin) {
    std::cerr << "Error: invalid input\n";
    return alekseenko::inputError;
  }
  std::cout << stats.maxLen << "\n";
  if (stats.count == 0) {
    std::cerr << "Error: cannot calculate local minimums\n";
    return alekseenko::calcError;
  }
  std::cout << stats.locMin << "\n";
  return 0;
}
