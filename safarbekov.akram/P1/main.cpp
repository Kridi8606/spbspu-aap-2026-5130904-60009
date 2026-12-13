#include <iostream>
#include <cstddef>
#include <limits>

namespace safarbekov
{
  constexpr int exit_success = 0;
  constexpr int exit_invalid_sequence = 1;
  constexpr int exit_incalculable = 2;

  constexpr std::size_t counter_max = std::numeric_limits< std::size_t >::max();

  class AfterMaxCounter
  {
  public:
    void operator()(int next);
    std::size_t operator()() const;
    bool canCalculate() const;

  private:
    int max_ = 0;
    bool has_max_ = false;
    bool overflow_ = false;
    std::size_t count_after_ = 0;
  };

  class GreaterLessCounter
  {
  public:
    void operator()(int next);
    std::size_t operator()() const;
    bool canCalculate() const;

  private:
    int previous_;
    int current_;
    bool has_previous_ = false;
    bool has_current_ = false;
    std::size_t count_greater_less_ = 0;
    bool overflow_ = false;
  };

  int processSequence(std::istream& in, std::ostream& out, std::ostream& err);
}

void safarbekov::AfterMaxCounter::operator()(const int next)
{
  if (!has_max_ || next > max_)
  {
    max_ = next;
    count_after_ = 0;
    has_max_ = true;
    overflow_ = false;
  }

  else if (count_after_ == counter_max)
  {
    overflow_ = true;
  }

  else
  {
    ++count_after_;
  }
}

std::size_t safarbekov::AfterMaxCounter::operator()() const
{
  return count_after_;
}

bool safarbekov::AfterMaxCounter::canCalculate() const
{
  return has_max_ && !overflow_;
}

void safarbekov::GreaterLessCounter::operator()(const int next)
{
  if (has_previous_ && previous_ > current_ && current_ > next)
  {
    if (count_greater_less_ == counter_max)
    {
      overflow_ = true;
    }
    else
    {
      ++count_greater_less_;
    }
  }

  if (has_current_)
  {
    previous_ = current_;
    has_previous_ = true;
  }

  current_ = next;
  has_current_ = true;
}

std::size_t safarbekov::GreaterLessCounter::operator()() const
{
  return count_greater_less_;
}

bool safarbekov::GreaterLessCounter::canCalculate() const
{
  return !overflow_;
}

int safarbekov::processSequence(std::istream& in, std::ostream& out, std::ostream& err)
{
  AfterMaxCounter after_max;
  GreaterLessCounter greater_less;
  int number = 0;

  while (in >> number && number != 0)
  {
    after_max(number);
    greater_less(number);
  }

  if (!in)
  {
    err << "Bad input" << std::endl;
    return exit_invalid_sequence;
  }

  if (!after_max.canCalculate())
  {
    err << "cannot calculate AFTER MAX" << std::endl;
    return exit_incalculable;
  }

  if (!greater_less.canCalculate())
  {
    err << "cannot calculate GREATER LESS" << std::endl;
    return exit_incalculable;
  }

  out << after_max() << std::endl;
  out << greater_less() << std::endl;
  return exit_success;
}

int main()
{
  return safarbekov::processSequence(std::cin, std::cout, std::cerr);
}

