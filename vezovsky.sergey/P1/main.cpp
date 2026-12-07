#include <iostream>
#include <limits>

namespace vezovsky
{
  constexpr int success = 0;
  constexpr int invalid_input = 1;
  constexpr int impossible_calculate = 2;
  constexpr int max_int = std::numeric_limits< int >::max();
  constexpr int min_int = std::numeric_limits< int >::min();

  bool isSum(int first, int second, int result)
  {
    if (second > 0 && first > max_int - second)
    {
      return false;
    }
    if (second < 0 && first < min_int - second)
    {
      return false;
    }
    return first + second == result;
  }

  int laba()
  {
    int first = 0;
    int second = 0;
    int next = 0;
    int increase = 0;
    int sum_count = 0;
    bool increase_overflow = false;
    bool sum_overflow = false;
    bool sum_calculated = false;
    bool zero_reached = false;

    while (std::cin >> next)
    {
      if (next == 0)
      {
        zero_reached = true;
        break;
      }

      if (second != 0 && next > second)
      {
        if (increase == max_int)
        {
          increase_overflow = true;
        }
        else
        {
          ++increase;
        }
      }

      if (first != 0)
      {
        sum_calculated = true;
        if (isSum(first, second, next))
        {
          if (sum_count == max_int)
          {
            sum_overflow = true;
          }
          else
          {
            ++sum_count;
          }
        }
      }

      first = second;
      second = next;
    }

    if (!zero_reached)
    {
      std::cerr << "Error: invalid input\n";
      return invalid_input;
    }

    int result = success;

    if (increase_overflow)
    {
      std::cerr << "Error: overflow in increase count\n";
      result = impossible_calculate;
    }
    else
    {
      std::cout << increase << '\n';
    }

    if (!sum_calculated)
    {
      std::cerr << "Error: not enough elements\n";
      result = impossible_calculate;
    }
    else if (sum_overflow)
    {
      std::cerr << "Error: overflow in sum count\n";
      result = impossible_calculate;
    }
    else
    {
      std::cout << sum_count << '\n';
    }

    return result;
  }
}

int main()
{
  return vezovsky::laba();
}
