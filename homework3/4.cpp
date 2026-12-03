/*
Я добавил две команды для удаления заявок по приоритету.
keep_priority_at_most x удаляет заявки с приоритетом больше x.
keep_priority_at_least x удаляет заявки с приоритетом меньше x.
Если приоритет равен x, заявка остаётся в обоих случаях.
*/

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Request {
 private:
  int id_;
  int course_;
  int priority_;

 public:
  Request(int id, int course, int priority)
      : id_(id), course_(course), priority_(priority) {}
  int id() const { return id_; }

  int course() const { return course_; }

  int priority() const { return priority_; }

  friend std::ostream& operator<<(std::ostream& out, const Request& r) {
    return out << r.id_ << ':' << r.course_ << ':' << r.priority_;
  }
};

struct IsCourse {
  int course;

  bool operator()(const Request& r) const { return r.course() == course; }
};

void Filter(std::vector<Request>& requests,
            const std::function<bool(const Request&)>& keep) {
  std::erase_if(requests, [&keep](const Request& r) { return !keep(r); });
}

void SortPriority(std::vector<Request>& requests) {
  std::sort(requests.begin(), requests.end(),
            [](const Request& a, const Request& b) {
              return a.priority() > b.priority();
            });
}

int ReadInt(std::istringstream& input) {
  std::string token;
  if (!(input >> token)) throw std::invalid_argument("error");

  std::istringstream number(token);
  int value;
  char extra;
  if (!(number >> value) || (number >> extra)) {
    throw std::invalid_argument("error");
  }
  return value;
}

void CheckEnd(std::istringstream& input) {
  std::string extra;
  if (input >> extra) throw std::invalid_argument("error");
}

int main() {
  std::vector<Request> requests;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command;
      if (!(input >> command)) throw std::invalid_argument("error");

      if (command == "add") {
        int id = ReadInt(input);
        int course = ReadInt(input);
        int priority = ReadInt(input);
        CheckEnd(input);
        requests.emplace_back(id, course, priority);

      } else if (command == "print") {
        CheckEnd(input);
        if (requests.empty()) std::cout << "(empty)";
        for (std::size_t i = 0; i < requests.size(); ++i) {
          if (i > 0) std::cout << ' ';
          std::cout << requests[i];
        }
        std::cout << '\n';

      } else if (command == "filter_course") {
        int course = ReadInt(input);
        CheckEnd(input);
        Filter(requests, IsCourse{course});

      } else if (command == "sort_priority") {
        CheckEnd(input);
        SortPriority(requests);

      } else if (command == "keep_priority_at_most") {
        int x = ReadInt(input);
        CheckEnd(input);
        Filter(requests, [x](const Request& r) { return r.priority() <= x; });

      } else if (command == "keep_priority_at_least") {
        int x = ReadInt(input);
        CheckEnd(input);
        Filter(requests, [x](const Request& r) { return r.priority() >= x; });

      } else if (command == "quit") {
        CheckEnd(input);
        break;

      } else {
        throw std::invalid_argument("error");
      }
    } catch (const std::invalid_argument& e) {
      std::cout << e.what() << '\n';
    }
  }
}
