#include <iostream>
#include <stdexcept>
#include <limits>
namespace stamboliyski
{
  void taskSix(int new_num, int old_num, size_t &local_lenght, size_t &max_lenght, const int lim_check, int &errcheck)
  {
    if (local_lenght == 0)
    {
      local_lenght++;
    }
    if (new_num >= old_num)
    {
      if (local_lenght > std::numeric_limits< size_t >::max() - lim_check)
      {
        errcheck++;
      }
      local_lenght++;
    }
    else
    {
      local_lenght = 1;
    }
    if (local_lenght > max_lenght)
    {
      max_lenght = local_lenght;
    }
  }
  void taskSixteen(int new_num, int &smallest_num, size_t &lenght_count, const int lim_check, int &errcheck)
  {
    if (new_num < smallest_num)
    {
      lenght_count = 1;
      smallest_num = new_num;
    }
    else if (new_num == smallest_num)
    {
      if (lenght_count > std::numeric_limits< size_t >::max() - lim_check)
      {
        errcheck++;
      }
      lenght_count++;
    }
  }
}
int main()
{
  size_t task_six_local = 0;
  size_t task_six_longest = 0;
  int task_sixteen_element = 0;
  size_t task_sixteen_count = 0;
  int sequence_num = 0;
  int old_sequence_number = 0;
  const int invalid_arg_err = 1;
  const int logic_err = 2;
  const int num_lim = 1;
  int err_one = 0;
  int err_two = 0;
  try
  {
    if (!(std::cin >> sequence_num))
    {
      throw std::invalid_argument("error");
    }
    if (sequence_num == 0)
    {
      throw std::logic_error("error");
    }
    task_sixteen_count = sequence_num;
    task_sixteen_element = sequence_num;
    while (sequence_num != 0)
    {
      old_sequence_number = sequence_num;
      if (!(std::cin >> sequence_num))
      {
        throw std::invalid_argument("error");
      }
      if (sequence_num + task_six_longest == 0)
      {
        task_six_longest = 1;
      }
      if (sequence_num != 0)
      {
        stamboliyski::taskSix(sequence_num, old_sequence_number, task_six_local, task_six_longest, num_lim, err_one);
        stamboliyski::taskSixteen(sequence_num, task_sixteen_element, task_sixteen_count, num_lim, err_two);
      }
    }
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << "Invalid Input\n";
    return invalid_arg_err;
  }
  catch (const std::logic_error &e)
  {
    std::cerr << "Invalid Input / logic error\n";
    return logic_err;
  }
  if (err_one != 0)
  {
    std::cerr << "Overflow error\n";
    return logic_err;
  }
  else
  {
    std::cout << task_six_longest << "\n";
  }
  if (err_two != 0)
  {
    std::cerr << "Overflow error\n";
    return logic_err;
  }
  else
  {
    std::cout << task_sixteen_count << "\n";
  }
  return 0;
}
