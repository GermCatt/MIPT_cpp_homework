/*
Я моделирую один слот принтера. Пока принтер занят, флаг busy равен true.
Я добавил метод Rename, который меняет имя принтера в сообщениях.
При исключении сначала выводится released, затем error.
После catch я проверяю флаг: если принтер свободен, выводится free.
*/

#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
 private:
  bool& flag_;
  std::string name_;

 public:
  PrinterGuard(bool& flag, const std::string& name = "lab-printer")
      : flag_(flag), name_(name) {
    if (flag_) {
      throw std::runtime_error("printer is busy");
    }
    std::cout << "acquired " << name_ << '\n';
    flag_ = true;
  }

  ~PrinterGuard() noexcept {
    flag_ = false;
    try {
      std::cout << "released " << name_ << '\n';
    } catch (...) {
      // Принтер уже свободен. Ошибка вывода не должна прерывать раскрутку стека.
    }
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  void use() const {
    if (flag_) {
      std::cout << "using " << name_ << '\n';
    }
  }

  void Rename(const std::string& name) { name_ = name; }
};

int main() {
  bool busy = false;

  {
    PrinterGuard printer(busy);
    printer.Rename("office-printer");
    printer.use();
  }
  std::cout << (busy ? "busy" : "free") << '\n';

  try {
    PrinterGuard printer(busy);
    throw std::runtime_error("simulated failure");
  } catch (const std::runtime_error& e) {
    std::cout << "error: " << e.what() << '\n';
  }
  std::cout << (busy ? "busy" : "free") << '\n';

  {
    PrinterGuard first(busy);

    try {
      PrinterGuard second(busy);
    } catch (const std::runtime_error& e) {
      std::cout << "error: " << e.what() << '\n';
    }

    std::cout << (busy ? "busy" : "free") << '\n';
    first.use();
  }

  std::cout << (busy ? "busy" : "free") << '\n';
}
