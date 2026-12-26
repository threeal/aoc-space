#include <iostream>
#include <memory>
#include <stack>
#include <string>
#include <unordered_set>
#include <vector>

class Operation {
 public:
  virtual int operate(int num) const = 0;
};

class AppendOperation : public Operation {
 private:
  int a;

 public:
  AppendOperation(int a) : a{a} {}

  int operate(int num) const override {
    return num * 10 + a;
  }
};

class MultiplyOperation : public Operation {
 private:
  int a;

 public:
  MultiplyOperation(int a) : a{a} {}

  int operate(int num) const override {
    return num * a;
  }
};

class DivideOperation : public Operation {
 private:
  int a;

 public:
  DivideOperation(int a) : a{a} {}

  int operate(int num) const override {
    return num / a;
  }
};

class ReplaceOperation : public Operation {
 private:
  int a;
  int b;

 public:
  ReplaceOperation(int a, int b) : a{a}, b{b} {}

  int operate(int num) const override {
    if (num == 0 && a == 0) return b;
    for (int i{1}; i <= num; i *= 10) {
      if ((num / i) % 10 == a) {
        num += (b - a) * i;
      }
    }
    return num;
  }
};

class OctalOperation : public Operation {
 public:
  int operate(int num) const override {
    int exp{1}, oct{0};
    while (num != 0) {
      oct += (num % 8) * exp;
      num /= 8;
      exp *= 10;
    }
    return oct;
  }
};

class BackspaceOperation : public Operation {
 public:
  int operate(int num) const override {
    return num / 10;
  }
};

int main() {
  std::string line{};
  if (!std::getline(std::cin, line)) return 1;

  std::vector<std::shared_ptr<Operation>> operations{};

  std::size_t i{0};
  while (i < line.size()) {
    while (i < line.size() && line[i] == ' ') ++i;

    if (i < line.size()) {
      if (line[i] == '[') {
        ++i;
        switch (line[i]) {
          case '*': {
            ++i;
            int a{0};
            while (line[i] != ']') {
              a = (a * 10) + line[i] - '0';
              ++i;
            }
            ++i;
            operations.push_back(std::make_shared<MultiplyOperation>(a));
            break;
          }

          case '/': {
            ++i;
            int a{0};
            while (line[i] != ']') {
              a = (a * 10) + line[i] - '0';
              ++i;
            }
            ++i;
            operations.push_back(std::make_shared<DivideOperation>(a));
            break;
          }

          case 'o':
            i += 4;
            operations.push_back(std::make_shared<OctalOperation>());
            break;

          case 'b':
            i += 5;
            operations.push_back(std::make_shared<BackspaceOperation>());
            break;

          default: {
            int a{0};
            while (line[i] != ']' && line[i] != '-') {
              a = (a * 10) + line[i] - '0';
              ++i;
            }

            if (line[i] == ']') {
              ++i;
              operations.push_back(std::make_shared<AppendOperation>(a));
            } else {
              i += 2;
              int b{0};
              while (line[i] != ']') {
                b = (b * 10) + line[i] - '0';
                ++i;
              }
              ++i;
              operations.push_back(std::make_shared<ReplaceOperation>(a, b));
            }
          }
        }
      } else {
        ++i;
      }
    }
  }

  std::stack<int> nums{};
  std::unordered_set<int> results{};

  nums.push(0);
  results.insert(0);

  while (!nums.empty()) {
    const auto num{nums.top()};
    nums.pop();

    for (const auto op : operations) {
      const int res{op->operate(num)};
      if (res < 10000 && !results.contains(res)) {
        nums.push(res);
        results.insert(res);
      }
    }
  }

  int total{0};
  for (const int res : results) {
    total += res;
  }

  std::cout << total << "\n";

  return 0;
}
