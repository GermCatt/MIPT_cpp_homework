/*
Я использовал copy-and-swap в операторе присваивания копированием:
делаю временную копию и обмениваю её поля с полями текущего черновика.
В операторе присваивания перемещением использую move-and-swap:
переношу буфер во временный объект и делаю такой же обмен.
При move a a текст остаётся прежним. После move b a черновик a пуст.
*/

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

class Draft {
 private:
  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;

  void Swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

 public:
  Draft() = default;

  ~Draft() { delete[] data_; }

  Draft(const Draft& other) {
    if (other.size_ > 0) {
      data_ = new char[other.size_];
      std::copy_n(other.data_, other.size_, data_);
      size_ = capacity_ = other.size_;
    }
  }

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    Swap(copy);
    return *this;
  }

  Draft(Draft&& other) noexcept { Swap(other); }

  Draft& operator=(Draft&& other) noexcept {
    if (this != &other) {
      Draft moved(std::move(other));
      Swap(moved);
    }
    return *this;
  }

  void append(const std::string& text) {
    if (text.empty()) return;
    const auto limit = std::numeric_limits<std::size_t>::max();
    if (text.size() > limit - size_) throw std::length_error("Draft too large");
    const std::size_t new_size = size_ + text.size();

    if (new_size > capacity_) {
      std::size_t new_capacity = new_size;
      if (capacity_ <= limit / 2) {
        new_capacity = std::max(new_size, capacity_ * 2);
      }
      char* new_data = new char[new_capacity];
      if (size_ > 0) std::copy_n(data_, size_, new_data);
      delete[] data_;
      data_ = new_data;
      capacity_ = new_capacity;
    }

    std::copy(text.begin(), text.end(), data_ + size_);
    size_ = new_size;
  }

  void clear() {
    Draft empty;
    Swap(empty);
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size_ == 0) return out << "(empty)";
    return out.write(draft.data_, draft.size_);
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

void CheckEnd(std::istringstream& input) {
  std::string extra;
  if (input >> extra) throw CommandError();
}

int main() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif
  std::map<std::string, Draft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command = ReadWord(input);
      if (command == "quit") {
        CheckEnd(input);
        break;
      }

      std::string name = ReadWord(input);
      if (command == "new") {
        CheckEnd(input);
        drafts[name].clear();
        continue;
      }

      auto it = drafts.find(name);
      if (it == drafts.end()) throw CommandError();
      Draft& draft = it->second;
      if (command == "append") {
        std::string text = ReadWord(input);
        CheckEnd(input);
        draft.append(text);
      } else if (command == "show") {
        CheckEnd(input);
        std::cout << draft << '\n';
      } else if (command == "copy" || command == "move") {
        std::string source_name = ReadWord(input);
        CheckEnd(input);
        auto source = drafts.find(source_name);
        if (source == drafts.end()) throw CommandError();
        if (command == "copy") {
          draft = source->second;
        } else {
          draft = std::move(source->second);
        }
      } else {
        throw CommandError();
      }
    } catch (const CommandError& e) {
      std::cout << e.what() << '\n';
    }
  }
}
