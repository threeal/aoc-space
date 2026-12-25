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
        if (lines[i][j] == '#' && lines[i - n][j] == '#' &&
            lines[i][j - n] == '#' && lines[i - n][j - n] == '#') ++count;
      }
    }
  }

  std::cout << count << "\n";

  return 1;
}
