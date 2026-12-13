#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace safarbekov
{
  constexpr int exit_success = 0;
  constexpr int exit_memory_error = 1;
  constexpr int exit_empty_input = 1;

  constexpr char null_terminator = '\0';
  constexpr char line_end = '\n';
  constexpr int result_true = 1;
  constexpr int result_false = 0;
  constexpr std::size_t initial_capacity = 16;
  constexpr std::size_t alphabet_size = std::numeric_limits< unsigned char >::max() + 1;

  class CharBuffer
  {
  public:
    CharBuffer();
    CharBuffer(const CharBuffer&) = delete;
    CharBuffer& operator=(const CharBuffer&) = delete;
    ~CharBuffer();

    bool push(char symbol);
    const char* data() const;
    std::size_t size() const;

  private:
    bool grow();

    char* data_;
    std::size_t size_;
    std::size_t capacity_;
  };

  bool readLine(std::istream& in, CharBuffer& buffer);
  char* removeLatinLetters(char* destination, const char* source);
  int hasRepeatedSymbols(const char* source);
}

safarbekov::CharBuffer::CharBuffer():
  data_(nullptr),
  size_(0),
  capacity_(0)
{}

safarbekov::CharBuffer::~CharBuffer()
{
  std::free(data_);
}

bool safarbekov::CharBuffer::grow()
{
  const std::size_t new_capacity = (capacity_ == 0) ? initial_capacity : capacity_ * 2;
  if (new_capacity < capacity_)
  {
    return false;
  }

  char* const new_data = static_cast< char* >(std::malloc(new_capacity));
  if (new_data == nullptr)
  {
    return false;
  }

  for (std::size_t i = 0; i < size_; ++i)
  {
    new_data[i] = data_[i];
  }

  std::free(data_);
  data_ = new_data;
  capacity_ = new_capacity;
  return true;
}

bool safarbekov::CharBuffer::push(const char symbol)
{
  if (size_ + 1 >= capacity_ && !grow())
  {
    return false;
  }

  data_[size_] = symbol;
  ++size_;
  data_[size_] = null_terminator;
  return true;
}

const char* safarbekov::CharBuffer::data() const
{
  return (size_ == 0) ? "" : data_;
}

std::size_t safarbekov::CharBuffer::size() const
{
  return size_;
}

bool safarbekov::readLine(std::istream& in, CharBuffer& buffer)
{
  char symbol = null_terminator;
  in >> std::noskipws;

  while (in >> symbol && symbol != line_end)
  {
    if (!buffer.push(symbol))
    {
      in >> std::skipws;
      return false;
    }
  }

  in >> std::skipws;
  return true;
}

char* safarbekov::removeLatinLetters(char* const destination, const char* const source)
{
  std::size_t length = 0;

  for (std::size_t i = 0; source[i] != null_terminator; ++i)
  {
    if (std::isalpha(static_cast< unsigned char >(source[i])) == 0)
    {
      destination[length] = source[i];
      ++length;
    }
  }

  destination[length] = null_terminator;
  return destination;
}

int safarbekov::hasRepeatedSymbols(const char* const source)
{
  int seen[alphabet_size] = {};

  for (std::size_t i = 0; source[i] != null_terminator; ++i)
  {
    const unsigned char symbol = static_cast< unsigned char >(source[i]);

    if (seen[symbol] != result_false)
    {
      return result_true;
    }

    seen[symbol] = result_true;
  }

  return result_false;
}

int main()
{
  safarbekov::CharBuffer input;

  if (!safarbekov::readLine(std::cin, input))
  {
    std::cerr << "Not enough memory" << std::endl;
    return safarbekov::exit_memory_error;
  }

  if (input.size() == 0)
  {
    std::cerr << "Input is empty" << std::endl;
    return safarbekov::exit_empty_input;
  }

  char* const output = static_cast< char* >(std::malloc(input.size() + 1));

  if (output == nullptr)
  {
    std::cerr << "Not enough memory" << std::endl;
    return safarbekov::exit_memory_error;
  }

  safarbekov::removeLatinLetters(output, input.data());

  std::cout << output << std::endl;
  std::cout << safarbekov::hasRepeatedSymbols(input.data()) << std::endl;

  std::free(output);
  return safarbekov::exit_success;
}
