#include <cstddef>
#include <iostream>
#include <limits>

namespace soloviev {
  const int IN_ERR = 1;
  const int CALC_ERR = 2;

  void inc(std::size_t *cnt, bool *err)
  {
    if (*cnt == std::numeric_limits< std::size_t >::max()) {
      *err = true;
    } else {
      ++(*cnt);
    }
  }

  void variant1(int a, int *state, std::size_t *cnt, bool *err)
  {
    if (state[0] != 0) {
      if (a > state[0]) {
        inc(cnt, err);
      }
    }
    state[0] = a;
  }

  void variant3(int a, int *state, std::size_t *cnt, bool *err)
  {
    if (state[1] == 0 || a > state[1]) {
      state[1] = a;
      *cnt = 1;
      *err = false;
    } else if (a == state[1]) {
      inc(cnt, err);
    }
  }
}

int main()
{
  const std::size_t N_VARIANTS = 2;
  void (*const funcs[N_VARIANTS])(int, int *, std::size_t *, bool *) = {soloviev::variant1, soloviev::variant3};
  std::size_t res[N_VARIANTS] = {0};
  int state[N_VARIANTS] = {0};
  bool errors[N_VARIANTS] = {false};

  int a = 0;
  while (std::cin >> a) {
    if (a == 0) {
      break;
    }
    for (std::size_t i = 0; i < N_VARIANTS; i++) {
      funcs[i](a, state, res + i, errors + i);
    }
  }
  if (std::cin.fail()) {
    std::cerr << "Invalid input\n";
    return soloviev::IN_ERR;
  }

  if (state[1] == 0) {
    errors[1] = true;
  }
  bool err = false;
  for (std::size_t i = 0; i < N_VARIANTS; i++) {
    if (errors[i]) {
      std::cerr << "Cannot compute characteristic\n";
      err = true;
    } else {
      std::cout << res[i] << '\n';
    }
  }
  return err ? soloviev::CALC_ERR : 0;
}
