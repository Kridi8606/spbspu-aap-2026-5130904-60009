#include <cstddef>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace yuzhakov {
  constexpr int success = 0;
  constexpr int failure = 1;
  constexpr size_t initial_capacity = 32;
  constexpr char second_string[] = "abc ef";

  char *readLine(std::istream &in, size_t *length);
  char *commonSymbols(char *result, const char *first, const char *second) noexcept;
  int hasEqualAdjacent(const char *text) noexcept;
  int process(std::istream &in, std::ostream &out, std::ostream &err);
}

char *yuzhakov::readLine(std::istream &in, size_t *const length)
{
  size_t capacity = initial_capacity;
  size_t size = 0;
  char *buffer = new char[capacity];
  try {
    char symbol = '\0';
    while (in.get(symbol) && symbol != '\n') {
      if (symbol == '\0') {
        throw std::invalid_argument("null in input");
      }
      if (size == capacity - 1) {
        size_t const max_size = std::numeric_limits< size_t >::max();
        if (capacity == max_size) {
          throw std::length_error("input is too long");
        }
        size_t const new_capacity = capacity > max_size / 2 ? max_size : capacity * 2;
        char *const expanded = new char[new_capacity];
        for (size_t i = 0; i < size; ++i) {
          expanded[i] = buffer[i];
        }
        delete[] buffer;
        buffer = expanded;
        capacity = new_capacity;
      }
      buffer[size++] = symbol;
    }
    if (!in) {
      throw std::runtime_error("input error");
    }
    buffer[size] = '\0';
    *length = size;
    return buffer;
  } catch (...) {
    delete[] buffer;
    throw;
  }
}

char *yuzhakov::commonSymbols(char *const result, const char *const first, const char *const second) noexcept
{
  size_t position = 0;
  for (size_t i = 0; first[i] != '\0'; ++i) {
    bool common = false;
    for (size_t j = 0; second[j] != '\0'; ++j) {
      if (first[i] == second[j]) {
        common = true;
        break;
      }
    }
    for (size_t k = 0; common && k < position; ++k) {
      if (result[k] == first[i]) {
        common = false;
      }
    }
    if (common) {
      result[position++] = first[i];
    }
  }
  result[position] = '\0';
  return result;
}

int yuzhakov::hasEqualAdjacent(const char *const text) noexcept
{
  for (size_t i = 0; text[i] != '\0'; ++i) {
    if (text[i] == text[i + 1]) {
      return 1;
    }
  }
  return 0;
}

int yuzhakov::process(std::istream &in, std::ostream &out, std::ostream &err)
{
  const char *source = nullptr;
  char *result = nullptr;
  try {
    size_t length = 0;
    source = readLine(in, &length);
    result = new char[length + 1];
    commonSymbols(result, source, second_string);
    int const adjacent = hasEqualAdjacent(source);
    out << result << '\n' << adjacent << '\n';
    out.flush();
    if (!out) {
      throw std::runtime_error("output error");
    }
  } catch (const std::exception &error) {
    delete[] result;
    delete[] source;
    err << error.what() << '\n';
    return failure;
  }
  delete[] result;
  delete[] source;
  return success;
}

int main()
{
  return yuzhakov::process(std::cin, std::cout, std::cerr);
}
