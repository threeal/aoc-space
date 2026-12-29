#include <iostream>
#include <string>

int main() {
  std::string line{};
  if (!std::getline(std::cin, line)) return 1;
  if (!std::getline(std::cin, line)) return 1;
  if (!std::getline(std::cin, line)) return 1;

  return 1;
}
