#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace yuzhakov {
  constexpr int calculate_error = 2;
  constexpr int invalid_input = 1;
  constexpr int success = 0;
  constexpr unsigned long long max_count = std::numeric_limits< unsigned long long >::max();

  class LocalMaxCounter {
  public:
    LocalMaxCounter();
    void operator()(int next) noexcept;
    unsigned long long operator()() const;
  private:
    int first_;
    int second_;
    unsigned int size_;
    unsigned long long count_;
    bool overflow_;
  };

  class PythagoreanCounter {
  public:
    PythagoreanCounter();
    void operator()(int next) noexcept;
    unsigned long long operator()() const;
  private:
    int first_;
    int second_;
    unsigned int size_;
    unsigned long long count_;
    bool overflow_;
  };

  int process(std::istream &in, std::ostream &out, std::ostream &err);
}

yuzhakov::LocalMaxCounter::LocalMaxCounter():
  first_(0),
  second_(0),
  size_(0),
  count_(0),
  overflow_(false)
{}

void yuzhakov::LocalMaxCounter::operator()(int next) noexcept
{
  if (size_ == 2 && first_ < second_ && second_ > next) {
    if (count_ == max_count) {
      overflow_ = true;
    } else {
      ++count_;
    }
  }
  first_ = second_;
  second_ = next;
  if (size_ < 2) {
    ++size_;
  }
}

unsigned long long yuzhakov::LocalMaxCounter::operator()() const
{
  if (size_ == 0) {
    throw std::logic_error("LOC-MAX: empty sequence");
  }
  if (overflow_) {
    throw std::overflow_error("LOC-MAX: overflow");
  }
  return count_;
}

yuzhakov::PythagoreanCounter::PythagoreanCounter():
  first_(0),
  second_(0),
  size_(0),
  count_(0),
  overflow_(false)
{}

void yuzhakov::PythagoreanCounter::operator()(int next) noexcept
{
  if (size_ == 2 && first_ > 0 && second_ > 0 && next > 0) {
    long long const a = first_;
    long long const b = second_;
    long long const c = next;
    if (c * c - b * b == a * a) {
      if (count_ == max_count) {
        overflow_ = true;
      } else {
        ++count_;
      }
    }
  }
  first_ = second_;
  second_ = next;
  if (size_ < 2) {
    ++size_;
  }
}

unsigned long long yuzhakov::PythagoreanCounter::operator()() const
{
  if (overflow_) {
    throw std::overflow_error("PTH-TRP: overflow");
  }
  return count_;
}

int yuzhakov::process(std::istream &in, std::ostream &out, std::ostream &err)
{
  LocalMaxCounter local_maximums;
  PythagoreanCounter pythagorean_triples;
  int value = 0;
  bool terminated = false;

  while (in >> value) {
    if (value == 0) {
      terminated = true;
      break;
    }
    local_maximums(value);
    pythagorean_triples(value);
  }
  if (!terminated) {
    err << "invalid input" << '\n';
    return invalid_input;
  }

  char extra = '\0';
  if (in >> extra) {
    err << "extra data after 0" << '\n';
    return invalid_input;
  }

  int result = success;
  try {
    out << local_maximums() << '\n';
  } catch (const std::exception &error) {
    err << error.what() << '\n';
    result = calculate_error;
  }
  try {
    out << pythagorean_triples() << '\n';
  } catch (const std::exception &error) {
    err << error.what() << '\n';
    result = calculate_error;
  }
  return result;
}

int main()
{
  return yuzhakov::process(std::cin, std::cout, std::cerr);
}
