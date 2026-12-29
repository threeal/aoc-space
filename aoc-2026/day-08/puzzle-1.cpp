#include <algorithm>
#include <iostream>
#include <string>

int main() {
  std::string line{};
  if (!std::getline(std::cin, line)) return 1;

  std::string str{line.substr(6)};

  if (!std::getline(std::cin, line)) return 1;

  std::size_t start{0};
  for (std::size_t i{16}; i < line.size(); ++i) {
    start = start * 10 + line[i] - '0';
  }

  if (!std::getline(std::cin, line)) return 1;

  std::size_t length{0};
  for (std::size_t i{17}; i < line.size(); ++i) {
    length = length * 10 + line[i] - '0';
  }

  const std::size_t end{start + length};
  for (std::size_t i{1}; end >= str.size(); ++i) {
    std::string substr{str.substr(i - 1, i)};
    std::reverse(substr.begin(), substr.end());
    str += substr;
  }

  std::cout << str.substr(start - 1, length) << "\n";

  return 0;
}
