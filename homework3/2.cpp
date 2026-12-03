/*
Я добавил концепт Printable, который проверяет, можно ли вывести значение в
поток. В PairElement я ещё проверяю, что значения можно сравнивать на равенство.
Например, Pair<std::vector<int>, int> не скомпилируется, потому что у вектора
нет оператора вывода. Я добавил метод Swapped(), который возвращает новую пару с
полями в обратном порядке.
*/

#include <concepts>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

template <typename T>
concept Printable = requires(std::ostream& os, const T& val) {
  { os << val } -> std::same_as<std::ostream&>;
};

template <typename T>
concept PairElement = Printable<T> && std::equality_comparable<T>;

template <PairElement F, PairElement S>
class Pair {
 public:
  F first;
  S second;
  Pair(F first, S second)
      : first(std::move(first)), second(std::move(second)) {}

  Pair<S, F> Swapped() const { return {second, first}; }

  bool operator==(const Pair<F, S>& other) const {
    return (first == other.first && second == other.second);
  }

  friend std::ostream& operator<<(std::ostream& os, const Pair& p) {
    return os << '(' << p.first << ", " << p.second << ')';
  }
};

class CommandError : public std::runtime_error {
 public:
  CommandError() : std::runtime_error("error") {}
};

std::string ReadWord(std::istringstream& input) {
  std::string word;
  if (!(input >> word)) throw CommandError();
  return word;
}

int ReadInt(std::istringstream& input) {
  std::istringstream number(ReadWord(input));
  int value;
  char extra;
  if (!(number >> value) || (number >> extra)) throw CommandError();
  return value;
}

void CheckEnd(std::istringstream& input) {
  std::string extra;
  if (input >> extra) throw CommandError();
}

template <PairElement F, PairElement S>
void PrintJournal(const std::vector<Pair<F, S>>& journal) {
  for (std::size_t i = 0; i < journal.size(); ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << journal[i];
  }
  std::cout << '\n';
}

template <PairElement F, PairElement S>
bool EqualAt(const std::vector<Pair<F, S>>& journal, int i, int j) {
  if (i < 0 || j < 0 || std::cmp_greater_equal(i, journal.size()) ||
      std::cmp_greater_equal(j, journal.size())) {
    throw CommandError();
  }
  return journal[i] == journal[j];
}

void FindRoom(const std::vector<Pair<std::string, int>>& room,
              const std::string& name) {
  for (const auto& entry : room) {
    if (entry.first == name) {
      std::cout << entry << '\n';
      return;
    }
  }
  throw CommandError();
}

int main() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command = ReadWord(input);
      if (command == "quit") {
        CheckEnd(input);
        break;
      }

      std::string journal = ReadWord(input);
      if (journal != "room" && journal != "course") throw CommandError();

      if (command == "put") {
        if (journal == "room") {
          std::string name = ReadWord(input);
          int aud = ReadInt(input);
          CheckEnd(input);
          room.emplace_back(name, aud);
        } else {
          int slot = ReadInt(input);
          std::string title = ReadWord(input);
          CheckEnd(input);
          course.emplace_back(slot, title);
        }
      } else if (command == "print") {
        CheckEnd(input);
        if (journal == "room") {
          PrintJournal(room);
        } else {
          PrintJournal(course);
        }
      } else if (command == "find" && journal == "room") {
        std::string name = ReadWord(input);
        CheckEnd(input);
        FindRoom(room, name);
      } else if (command == "eq") {
        int i = ReadInt(input);
        int j = ReadInt(input);
        CheckEnd(input);
        bool equal =
            journal == "room" ? EqualAt(room, i, j) : EqualAt(course, i, j);
        std::cout << (equal ? "equal" : "not equal") << '\n';
      } else {
        throw CommandError();
      }
    } catch (const CommandError& e) {
      std::cout << e.what() << '\n';
    }
  }
}
