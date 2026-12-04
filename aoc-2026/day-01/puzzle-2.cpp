#include <iostream>
#include <string>

int main() {
  int freqs[1000]{0};
  freqs[0] = 9999;

  std::string line{};
  while (std::getline(std::cin, line)) {
    int id{0};
    for (std::size_t i{0}; i < line.size(); ++i) {
      id = id * 10 + line[i] - '0';
    }
    ++freqs[id];
  }

  int a{0}, b{0}, c{0};
  for (int id{0}; id < 1000; ++id) {
    if (freqs[id] == 0) continue;
    if (freqs[id] < freqs[c]) {
      if (freqs[id] < freqs[b]) {
        c = b;
        if (freqs[id] < freqs[a]) {
          b = a;
          a = id;
        } else {
          b = id;
        }
      } else {
        c = id;
      }
    }
  }

  std::cout << a * b * c << "\n";

  return 0;
}
