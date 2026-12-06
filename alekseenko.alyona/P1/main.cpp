#include <cstddef>
#include <iostream>

namespace alekseenko {
  struct Stats {
    size_t count = 0;
    int prev = 0;
    int prevPrev = 0;
    size_t len = 0;
    size_t maxLen = 0;
    size_t locMin = 0;
  };

  void update(Stats & s, int num) {
    if (s.count > 0 && num >= s.prev) {
      ++s.len;
    } else {
      s.len = 1;
    }
    if (s.len > s.maxLen) {
      s.maxLen = s.len;
    }
    if (s.count >= 2 && s.prev < s.prevPrev && s.prev < num) {
      ++s.locMin;
    }
    s.prevPrev = s.prev;
    s.prev = num;
    ++s.count;
  }
}

int main() {
  alekseenko::Stats s;
  int num = 0;
  while (std::cin >> num && num != 0) {
    alekseenko::update(s, num);
  }
  if (!std::cin) {
    std::cerr << "Error: invalid input\n";
    return 1;
  }
  std::cout << s.maxLen << "\n";
  if (s.count == 0) {
    std::cerr << "Error: cannot calculate local minimums\n";
    return 2;
  }
  std::cout << s.locMin << "\n";
  return 0;
}
