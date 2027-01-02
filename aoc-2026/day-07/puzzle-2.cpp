#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

struct Coord {
  int x;
  int y;
};

class Instruction {
 public:
  virtual ~Instruction() = default;
  virtual std::optional<Coord> locate(
      std::unordered_set<std::string>& visitedLabels) const = 0;
};

class Location {
 private:
  mutable std::optional<Coord> coord;
  std::string label;
  std::vector<std::shared_ptr<Instruction>> instructions{};

 public:
  Location(const std::string& label) : label{label} {}

  template <typename T, typename... Args>
  void addInstruction(Args&&... args) {
    instructions.push_back(std::make_shared<T>(std::forward<Args>(args)...));
  }

  std::optional<Coord> locate(
      std::unordered_set<std::string>& visitedLabels) const {
    if (!coord && !visitedLabels.contains(label)) {
      visitedLabels.insert(label);
      for (const auto& instruction : instructions) {
        coord = instruction->locate(visitedLabels);
        if (coord) break;
      }
      visitedLabels.erase(label);
    }

    return coord;
  }
};

class Locations {
 private:
  std::unordered_map<std::string, std::shared_ptr<Location>> locations;

 public:
  std::shared_ptr<Location> get(const std::string& label) {
    const auto it = locations.find(label);
    if (it != locations.end()) return it->second;

    const auto location = std::make_shared<Location>(label);
    locations.emplace(label, location);

    return location;
  }
};

class ExactInstruction : public Instruction {
 private:
  Coord coord;

 public:
  ExactInstruction(const Coord& coord) : coord{coord} {};

  std::optional<Coord> locate(std::unordered_set<std::string>&) const override {
    return coord;
  }
};

class RelativeInstruction : public Instruction {
 private:
  std::weak_ptr<Location> xLocation;
  Coord diff;

 public:
  RelativeInstruction(
      const std::weak_ptr<Location>& xLocation, const Coord& diff)
      : xLocation{xLocation}, diff{diff} {}

  std::optional<Coord> locate(
      std::unordered_set<std::string>& visitedLabels) const override {
    auto coord = xLocation.lock()->locate(visitedLabels);
    if (coord) {
      coord->x += diff.x;
      coord->y += diff.y;
    }
    return coord;
  }
};

class BetweenInstruction : public Instruction {
 private:
  std::weak_ptr<Location> xLocation;
  std::weak_ptr<Location> yLocation;

 public:
  BetweenInstruction(
      const std::weak_ptr<Location>& xLocation,
      const std::weak_ptr<Location>& yLocation)
      : xLocation{xLocation}, yLocation{yLocation} {}

  std::optional<Coord> locate(
      std::unordered_set<std::string>& visitedLabels) const override {
    const auto cx = xLocation.lock()->locate(visitedLabels);
    if (!cx) return std::nullopt;

    const auto cy = yLocation.lock()->locate(visitedLabels);
    if (!cy) return std::nullopt;

    return Coord{
        .x = (cx->x + cy->x) / 2,
        .y = (cx->y + cy->y) / 2};
  }
};

class BehindInstruction : public Instruction {
 private:
  std::weak_ptr<Location> zLocation;
  std::weak_ptr<Location> yLocation;

 public:
  BehindInstruction(
      const std::weak_ptr<Location>& zLocation,
      const std::weak_ptr<Location>& yLocation)
      : zLocation{zLocation}, yLocation{yLocation} {}

  std::optional<Coord> locate(
      std::unordered_set<std::string>& visitedLabels) const override {
    const auto cz = zLocation.lock()->locate(visitedLabels);
    if (!cz) return std::nullopt;

    const auto cy = yLocation.lock()->locate(visitedLabels);
    if (!cy) return std::nullopt;

    return Coord{
        .x = 2 * cz->x - cy->x,
        .y = 2 * cz->y - cy->y};
  }
};

class EqualInstruction : public Instruction {
 private:
  std::weak_ptr<Location> xLocation;

 public:
  EqualInstruction(const std::weak_ptr<Location>& xLocation)
      : xLocation{xLocation} {}

  std::optional<Coord> locate(
      std::unordered_set<std::string>& visitedLabels) const override {
    return xLocation.lock()->locate(visitedLabels);
  }
};

int main() {
  Locations locations{};

  std::unordered_map<std::string, std::vector<std::weak_ptr<Location>>>
      equalLocations{};

  std::string line{};
  while (std::getline(std::cin, line)) {
    std::size_t i{0};
    while (line[i] != ' ') ++i;
    const std::string label{line.substr(0, i)};
    const auto location = locations.get(label);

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

        location->addInstruction<ExactInstruction>(coord);
        break;
      }

      case 'b': {
        i += 8;
        std::size_t start{i};
        while (line[i] != ' ') ++i;
        const std::string xLabel{line.substr(start, i - start)};
        const auto xLocation = locations.get(xLabel);

        const std::string yLabel{line.substr(i + 5)};
        const auto yLocation = locations.get(yLabel);

        location->addInstruction<BetweenInstruction>(xLocation, yLocation);
        xLocation->addInstruction<BehindInstruction>(location, yLocation);
        yLocation->addInstruction<BehindInstruction>(location, xLocation);

        const std::string key{
            xLabel < yLabel
              ? xLabel + "<->" + yLabel
              : yLabel + "<->" + xLabel};

        const std::string xKey{label + "->" + yLabel};
        const std::string yKey{label + "->" + xLabel};

        auto& locations = equalLocations[key];
        auto& xLocations = equalLocations[xKey];
        auto& yLocations = equalLocations[yKey];

        for (auto loc : locations) {
          location->addInstruction<EqualInstruction>(loc);
          loc.lock()->addInstruction<EqualInstruction>(location);
        }

        for (auto loc : xLocations) {
          xLocation->addInstruction<EqualInstruction>(loc);
          loc.lock()->addInstruction<EqualInstruction>(xLocation);
        }

        for (auto loc : yLocations) {
          yLocation->addInstruction<EqualInstruction>(loc);
          loc.lock()->addInstruction<EqualInstruction>(yLocation);
        }

        locations.push_back(location);
        xLocations.push_back(xLocation);
        yLocations.push_back(yLocation);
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

        const std::string xLabel{line.substr(i += 6)};
        const auto xLocation = locations.get(xLabel);

        location->addInstruction<RelativeInstruction>(xLocation, diff);

        diff.x = -diff.x;
        diff.y = -diff.y;

        xLocation->addInstruction<RelativeInstruction>(location, diff);
        break;
      }
    }
  }

  std::unordered_set<std::string> visitedLabels{};
  const auto coord = locations.get("X")->locate(visitedLabels);
  if (!coord) return 1;

  std::cout << coord->x << "," << coord->y << "\n";

  return 0;
}
