#include <iostream>
#include <string>

int main() {
  std::string line{};
  std::string str{};
  while (std::getline(std::cin, str)) line.append(str);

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

  std::cout << n << "\n";

  return 0;
}
