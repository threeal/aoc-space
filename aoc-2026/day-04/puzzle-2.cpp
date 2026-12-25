#include <iostream>
#include <string>

int main() {
  std::size_t total{0};

  std::string line{};
  while (std::getline(std::cin, line)) {
    bool ok{false};
    std::size_t n{1};
    while (!ok && n < line.size()) {
      ok = true;
      for (std::size_t i{0}; ok && i < n; ++i) {
        char c{'?'};
        for (std::size_t j{i}; ok && j < line.size(); j += n) {
          if (line[j] == '?') continue;
          if (line[j] != c) {
            if (c == '?') {
              c = line[j];
            } else {
              ok = false;
            }
          }
        }
      }
      if (!ok) ++n;
    }

    total += n;
  }

  std::cout << total << "\n";

  return 1;
}
