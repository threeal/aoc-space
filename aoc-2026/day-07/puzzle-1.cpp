#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

struct Coord {
  int x;
  int y;
};

class Instruction;

using Instructions =
    std::unordered_map<std::string, std::shared_ptr<Instruction>>;

class Instruction {
 public:
  virtual Coord locate(Instructions&) const = 0;
};

class ExactInstruction : public Instruction {
 private:
  Coord coord;

 public:
  ExactInstruction(const Coord& coord) : coord{coord} {};

  Coord locate(Instructions&) const override { return coord; }
};

class RelativeInstruction : public Instruction {
 private:
  std::string x;
  Coord diff;

 public:
  RelativeInstruction(const std::string& x, const Coord& diff)
      : x{x}, diff{diff} {}

  Coord locate(Instructions& instructions) const override {
    Coord coord{instructions[x]->locate(instructions)};
    coord.x += diff.x;
    coord.y += diff.y;
    return coord;
  }
};

class BetweenInstruction : public Instruction {
 private:
  std::string x;
  std::string y;

 public:
  BetweenInstruction(const std::string& x, const std::string& y)
      : x{x}, y{y} {}

  Coord locate(Instructions& instructions) const override {
    Coord cx{instructions[x]->locate(instructions)};
    Coord cy{instructions[y]->locate(instructions)};
    return {.x = (cx.x + cy.x) / 2, .y = (cx.y + cy.y) / 2};
  }
};

int main() {
  Instructions instructions{};

  std::string line{};
  while (std::getline(std::cin, line)) {
    std::size_t i{0};
    while (line[i] != ' ') ++i;
    std::string str{line.substr(0, i)};

    i += 4;
    switch (line[i]) {
      case 'a': {
        Coord coord{.x = 0, .y = 0};

        i += 3;
        while (line[i] != ',') {
          coord.x = coord.x * 10 + line[i] - '0';
          ++i;
        }

        ++i;
        while (i < line.size()) {
          coord.y = coord.y * 10 + line[i] - '0';
          ++i;
        }

        instructions.emplace(str, std::make_shared<ExactInstruction>(coord));
        break;
      }

      case 'b': {
        i += 8;
        std::size_t start{i};
        while (line[i] != ' ') ++i;
        const std::string x{line.substr(start, i - start)};
        const std::string y{line.substr(i + 5)};

        instructions.emplace(str, std::make_shared<BetweenInstruction>(x, y));
        break;
      }

      default: {
        Coord diff{.x = 0, .y = 0};
        bool isNeg{line[i] == '-'};

        ++i;
        while (line[i] != ',') {
          diff.x = diff.x * 10 + line[i] - '0';
          ++i;
        }
        if (isNeg) diff.x = -diff.x;

        isNeg = line[i + 1] == '-';
        i += 2;
        while (line[i] != ' ') {
          diff.y = diff.y * 10 + line[i] - '0';
          ++i;
        }
        if (isNeg) diff.y = -diff.y;

        std::string x{line.substr(i += 6)};

        instructions.emplace(
            str, std::make_shared<RelativeInstruction>(x, diff));
        break;
      }
    }
  }

  Coord coord{instructions["SHOVEL"]->locate(instructions)};
  std::cout << coord.x << "," << coord.y << "\n";

  return 0;
}
