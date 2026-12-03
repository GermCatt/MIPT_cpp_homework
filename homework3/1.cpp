/*
Я добавил функцию info id которая возвращает баллы за работы с таким id
Если работ с таким id нет - возвращается ошибка ContainsError
Пример:
add 1 1
add 1 2
add 2 3
info 1
>>1 2
info 2
>>3

Т.е. выводятся баллы всех лаб с таким id
*/

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

class LabError : public std::runtime_error {
 public:
  explicit LabError(const std::string& message) : std::runtime_error(message) {}
};

class RangeError : public LabError {
 public:
  explicit RangeError(const std::string& message) : LabError(message) {}
};

class ParseError : public LabError {
 public:
  explicit ParseError(const std::string& message) : LabError(message) {}
};

class StateError : public LabError {
 public:
  explicit StateError(const std::string& message) : LabError(message) {}
};

class ContainsError : public LabError {
 public:
  explicit ContainsError(const std::string& message) : LabError(message) {}
};

class Record {
 private:
  int id_;
  int score_;

 public:
  Record() = delete;
  Record(int id, int score) {
    if (score < 0 || score > 10) {
      throw RangeError(
          "Значение параметра SCORE выходит за заданный диапазон!");
    }
    id_ = id;
    score_ = score;
  }
  int id() const { return id_; }
  int score() const { return score_; }
};

std::ostream& operator<<(std::ostream& out, const Record& r) {
  return out << r.id() << ':' << r.score();
}

class Journal {
 private:
  std::vector<Record> body_;

 public:
  void Add(int id, int score) { body_.push_back({id, score}); }

  void Undo() {
    if (body_.empty()) {
      throw StateError("Журнал пуст: нечего отменять!");
    }
    body_.pop_back();
  }

  bool Empty() const { return body_.empty(); }

  const std::vector<Record>& List() const { return body_; }

  std::vector<Record> Information(int id) const {
    std::vector<Record> res;
    for (const auto& i : body_) {
      if (i.id() == id) {
        res.push_back(i);
      }
    }
    if (!res.empty()) {
      return res;
    }
    throw ContainsError("В журнале нет работ с таким ID!");
  }
};

int ReadInt(std::istringstream& input, const std::string& name) {
  std::string token;
  if (!(input >> token)) {
    throw ParseError("Пропущен аргумент " + name);
  }

  std::istringstream number(token);
  int value;
  char extra;
  if (!(number >> value) || (number >> extra)) {
    throw ParseError("Аргумент " + name + " должен быть целым числом");
  }
  return value;
}

void CheckEnd(std::istringstream& input) {
  std::string extra;
  if (input >> extra) {
    throw ParseError("Лишний аргумент: " + extra);
  }
}

int main() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif
  Journal journal;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command;
      if (!(input >> command)) {
        throw ParseError("Пустая команда");
      }

      if (command == "add") {
        int id = ReadInt(input, "id");
        int score = ReadInt(input, "score");
        CheckEnd(input);
        journal.Add(id, score);
      } else if (command == "undo") {
        CheckEnd(input);
        journal.Undo();
      } else if (command == "list") {
        CheckEnd(input);
        if (journal.Empty()) {
          std::cout << "(empty)";
        }
        const auto& records = journal.List();
        for (std::size_t i = 0; i < records.size(); ++i) {
          if (i > 0) std::cout << ' ';
          std::cout << records[i];
        }
        std::cout << '\n';
      } else if (command == "info") {
        int id = ReadInt(input, "id");
        CheckEnd(input);
        const auto records = journal.Information(id);
        for (std::size_t i = 0; i < records.size(); ++i) {
          if (i > 0) std::cout << ' ';
          std::cout << records[i].score();
        }
        std::cout << '\n';
      } else if (command == "stop") {
        CheckEnd(input);
        break;
      } else {
        throw ParseError("Неизвестная команда: " + command);
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}
