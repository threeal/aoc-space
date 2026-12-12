#include <iostream>
#include <string>

int main() {
  std::string line{};
  std::getline(std::cin, line);

  int curr{0}, distance{0};
  for (const char c : line) {
    int next{};
    switch (c) {
      case 'r':
        next = 0;
        break;

      case 'o':
        next = 1;
        break;

      case 'y':
        next = 2;
        break;

      case 'g':
        next = 3;
        break;

      case 'b':
        next = 4;
        break;

      case 'v':
        next = 5;
        break;
    }

    if (next > curr) {
      distance += next - curr;
    } else {
      distance += 6 + next - curr;
    }
    curr = next;
  }

  std::cout << distance << "\n";

  return 0;
}
