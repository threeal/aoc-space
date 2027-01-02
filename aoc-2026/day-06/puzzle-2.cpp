#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>

int main() {
  std::unordered_map<int, std::vector<int>> idEdges{};

  std::string line{};
  while (std::getline(std::cin, line)) {
    int id{0};
    std::size_t i{0};
    while (line[i] != '-') {
      id = id * 10 + line[i] - '0';
      ++i;
    }

    ++i;
    int next{0};
    while (i < line.size()) {
      if (line[i] == ',') {
        idEdges[id].push_back(next);
        idEdges[next].push_back(id);
        next = 0;
      } else {
        next = next * 10 + line[i] - '0';
      }
      ++i;
    }

    idEdges[id].push_back(next);
    idEdges[next].push_back(id);
  }

  std::queue<int> ids{};
  std::unordered_set<int> visited{};
  for (const auto& [id, edges] : idEdges) {
    if (edges.size() == 2) {
      ids.push(id);
      visited.insert(id);
    }
  }

  while (ids.size() > 1) {
    for (std::size_t n{ids.size()}; n != 0; --n) {
      const int id{ids.front()};
      ids.pop();

      for (const int next : idEdges[id]) {
        if (!visited.contains(next)) {
          ids.push(next);
          visited.insert(next);
        }
      }
    }
  }

  std::cout << ids.front() << "\n";

  return 1;
}
