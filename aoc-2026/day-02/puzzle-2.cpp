#include <iostream>
#include <string>

int main() {
  std::string line{};
  std::getline(std::cin, line);

  int sub{0};
  for (const char c : line) {
    switch (c) {
      case 'v':
        if (sub < 1) sub = 1;
        break;

      case 'b':
        if (sub < 2) sub = 2;
        break;

      case 'g':
        if (sub < 3) sub = 3;
        break;

      case 'y':
        if (sub < 4) sub = 4;
        break;

      case 'o':
        if (sub < 5) sub = 5;
        break;
    }
  }

  std::cout << line.size() * 6 - sub << '\n';

  return 0;
}
