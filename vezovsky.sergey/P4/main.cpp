#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <iostream>

namespace vezovsky
{
  constexpr int success = 0;
  constexpr int failure = 1;
  constexpr int memory_error = 1;
  constexpr int empty_input = 2;
  constexpr char memory_message[] = "Error: not enough memory\n";
  constexpr char empty_input_message[] = "Error: empty input\n";

  const std::size_t start_size = 32;
  const std::size_t letters = 26;
  const char second[] = "abc";

  char* readLine(std::istream& in, int& error);
  std::size_t strLen(const char* s) noexcept;
  char* excludeChars(char* res, const char* a, const char* b) noexcept;
  char* missingLetters(char* res, const char* s) noexcept;
  int runLab();
}

char* vezovsky::readLine(std::istream& in, int& error)
{
  std::size_t size = start_size;
  std::size_t len = 0;
  error = success;
  char* str = static_cast< char* >(std::malloc(size));
  if (str == nullptr)
  {
    error = memory_error;
    return nullptr;
  }

  char c = '\0';
  while (in.get(c) && c != '\n')
  {
    if (len + 1 == size)
    {
      const std::size_t new_size = size * 2;
      char* const bigger = static_cast< char* >(std::malloc(new_size));
      if (bigger == nullptr)
      {
        std::free(str);
        error = memory_error;
        return nullptr;
      }
      for (std::size_t i = 0; i < len; i++)
      {
        bigger[i] = str[i];
      }
      std::free(str);
      str = bigger;
      size = new_size;
    }
    str[len] = c;
    len++;
  }

  if (len == 0 && in.eof())
  {
    std::free(str);
    error = empty_input;
    return nullptr;
  }
  str[len] = '\0';
  return str;
}

std::size_t vezovsky::strLen(const char* s) noexcept
{
  std::size_t n = 0;
  while (s[n] != '\0')
  {
    n++;
  }
  return n;
}

char* vezovsky::excludeChars(char* res, const char* a, const char* b) noexcept
{
  std::size_t k = 0;
  for (std::size_t i = 0; a[i] != '\0'; i++)
  {
    int found = 0;
    for (std::size_t j = 0; b[j] != '\0'; j++)
    {
      if (a[i] == b[j])
      {
        found = 1;
      }
    }
    if (found == 0)
    {
      res[k] = a[i];
      k++;
    }
  }
  res[k] = '\0';
  return res;
}

char* vezovsky::missingLetters(char* res, const char* s) noexcept
{
  int used[letters] = {};
  for (std::size_t i = 0; s[i] != '\0'; i++)
  {
    const unsigned char c = static_cast< unsigned char >(s[i]);
    if (std::isalpha(c) != 0)
    {
      const int low = std::tolower(c);
      if (low >= 'a' && low <= 'z')
      {
        used[low - 'a'] = 1;
      }
    }
  }

  std::size_t k = 0;
  for (std::size_t i = 0; i < letters; i++)
  {
    if (used[i] == 0)
    {
      res[k] = static_cast< char >('a' + i);
      k++;
    }
  }
  res[k] = '\0';
  return res;
}

int vezovsky::runLab()
{
  int error = success;
  char* const line = readLine(std::cin, error);
  if (line == nullptr)
  {
    if (error == memory_error)
    {
      std::cerr << memory_message;
    }
    else
    {
      std::cerr << empty_input_message;
    }
    return failure;
  }

  char* const first = static_cast< char* >(std::malloc(strLen(line) + 1));
  char* const last = static_cast< char* >(std::malloc(letters + 1));
  if (first == nullptr || last == nullptr)
  {
    std::cerr << memory_message;
    std::free(first);
    std::free(last);
    std::free(line);
    return failure;
  }

  excludeChars(first, line, second);
  missingLetters(last, line);
  std::cout << first << '\n' << last << '\n';

  std::free(first);
  std::free(last);
  std::free(line);
  return success;
}

int main()
{
  return vezovsky::runLab();
}
