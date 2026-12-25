#include <iostream>
#include <string>
#include <vector>

int main() {
  std::string line{};
  std::vector<std::string> lines{};
  while (std::getline(std::cin, line)) {
    lines.push_back(line);
  }

  int count{0};
  for (std::size_t n{1}; n < lines.size(); ++n) {
    for (std::size_t i{n}; i < lines.size(); ++i) {
      for (std::size_t j{n}; j < lines[i].size(); ++j) {
        for (std::size_t k{0}; k < n; ++k) {
          if (lines[i][j - k] == '#' && lines[i - n + k][j] == '#' &&
              lines[i - k][j - n] == '#' && lines[i - n][j - n + k] == '#') ++count;
        }
      }
    }
  }

  std::cout << count << "\n";

  return 0;
}
