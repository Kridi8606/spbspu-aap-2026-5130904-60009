#include <iostream>
#include <limits>

namespace korchevskii {
  constexpr int unexpeted_input_error = 1;
  constexpr int too_few_elements_error = 2;
  constexpr int counter_overflow_error = 2;
  constexpr int everithing_is_alright = 0;

  constexpr int count_no_num = 0;
  constexpr int count_one_num = 1;
  constexpr int count_two_num_or_more = 2;
}

int main()
{
  int input = 0;
  int max1 = 0;
  int max2 = std::numeric_limits< int >::min();
  int min = 0;
  int count = korchevskii::count_no_num;
  unsigned long long count_min = 0;
  bool is_error = false;

  while (std::cin >> input && input != 0) {
    if (count == korchevskii::count_no_num) {
      count = korchevskii::count_one_num;
      max1 = input;
      min = input;
      count_min = 1;
      continue;
    }
    count = korchevskii::count_two_num_or_more;

    if (input >= max1) {
      max2 = max1;
      max1 = input;
    } else if (input > max2) {
      max2 = input;
    }

    if (input == min) {
      if (count_min == std::numeric_limits< unsigned long long >::max()) {
        is_error = true;
      } else {
        ++count_min;
      }
    } else if (input < min) {
      min = input;
      count_min = 1;
      is_error = false;
    }
  }

  if (std::cin.fail()) {
    std::cerr << "Unexpected input\n";
    return korchevskii::unexpeted_input_error;
  }

  auto status = korchevskii::everithing_is_alright;

  if (count < korchevskii::count_two_num_or_more) {
    std::cerr << "[SUB-MAX] The sequence must contain at least 2 elements\n";
    status = korchevskii::too_few_elements_error;
  } else {
    std::cout << max2 << '\n';
  }

  if (is_error) {
    std::cerr << "Counter overflow\n";
    status = korchevskii::counter_overflow_error;
  } else {
    std::cout << count_min << '\n';
  }

  return status;
}
