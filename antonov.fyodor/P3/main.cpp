#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>

namespace antonov
{

  enum StorageMode
  {
    fixed_storage = 1,
    dynamic_storage = 2
  };

  enum StatusCode
  {
    status_ok = 0,
    status_bad_usage = 1,
    status_bad_data = 2
  };

  enum Capacity
  {
    max_fixed_elements = 10000,
    required_argc = 4
  };

  enum ArgIndex
  {
    arg_mode = 1,
    arg_input = 2,
    arg_output = 3
  };

  bool parseMode(const char *const text, StorageMode &mode)
  {
    if (text[0] == '1' && text[1] == '\0')
    {
      mode = fixed_storage;
      return true;
    }
    if (text[0] == '2' && text[1] == '\0')
    {
      mode = dynamic_storage;
      return true;
    }
    return false;
  }

  bool endOfMatrix(std::istream &input)
  {
    char extra = '\0';
    if (input >> extra)
    {
      return false;
    }
    return input.eof();
  }

  bool readValue(std::istream &input, int &value)
  {
    return static_cast< bool >(input >> value);
  }

  bool readShape(std::istream &input, std::size_t &rows, std::size_t &cols, std::size_t &count, std::size_t capacity)
  {
    long long input_rows = 0;
    long long input_cols = 0;

    if (!(input >> input_rows >> input_cols))
    {
      return false;
    }

    if (input_rows < 0 || input_cols < 0)
    {
      return false;
    }

    rows = static_cast<std::size_t>(input_rows);
    cols = static_cast<std::size_t>(input_cols);

    if (cols != 0 && rows > capacity / cols)
    {
      return false;
    }
    count = rows * cols;
    return true;
  }

  bool readElements(std::istream &input, int *const data, std::size_t count)
  {
    for (std::size_t index = 0; index < count; ++index)
    {
      if (!readValue(input, data[index]))
      {
        return false;
      }
    }
    return endOfMatrix(input);
  }

  int elementAt(const int *const data, std::size_t cols, std::size_t row, std::size_t col)
  {
    return data[row * cols + col];
  }

  bool isLowerTriangular(const int *const data, std::size_t rows, std::size_t cols)
  {
    const std::size_t side = (rows < cols) ? rows : cols;
    if (side == 0)
    {
      return false;
    }
    for (std::size_t row = 0; row < side; ++row)
    {
      for (std::size_t col = row + 1; col < side; ++col)
      {
        if (elementAt(data, cols, row, col) != 0)
        {
          return false;
        }
      }
    }
    return true;
  }

  int countSaddlePoints(const int *const data, std::size_t rows, std::size_t cols)
  {
    if (rows == 0 || cols == 0)
    {
      return 0;
    }
    int count = 0;
    for (std::size_t row = 0; row < rows; ++row)
    {
      int row_min = elementAt(data, cols, row, 0);
      for (std::size_t col = 1; col < cols; ++col)
      {
        const int value = elementAt(data, cols, row, col);
        if (value < row_min)
        {
          row_min = value;
        }
      }
      for (std::size_t col = 0; col < cols; ++col)
      {
        const int value = elementAt(data, cols, row, col);
        if (value != row_min)
        {
          continue;
        }
        int col_max = elementAt(data, cols, 0, col);
        for (std::size_t other = 1; other < rows; ++other)
        {
          const int candidate = elementAt(data, cols, other, col);
          if (candidate > col_max)
          {
            col_max = candidate;
          }
        }
        if (value == col_max)
        {
          ++count;
        }
      }
    }
    return count;
  }

  bool writeResults(std::ostream &output, const int *const data, std::size_t rows, std::size_t cols)
  {
    output << std::boolalpha << isLowerTriangular(data, rows, cols) << '\n';
    output << countSaddlePoints(data, rows, cols) << '\n';
    output.flush();
    return output.good();
  }

  int processLoaded(std::istream &input, std::ostream &output, int *const data, std::size_t rows, std::size_t cols, std::size_t count)
  {
    if (!readElements(input, data, count))
    {
      std::cerr << "Error: invalid matrix\n";
      return status_bad_data;
    }
    if (!writeResults(output, data, rows, cols))
    {
      std::cerr << "Error: cannot write output file\n";
      return status_bad_data;
    }
    return status_ok;
  }

}

int main(int argc, char *const *const argv)
{
  if (argc != antonov::required_argc)
  {
    std::cerr << "Error: invalid arguments\n";
    return antonov::status_bad_usage;
  }

  antonov::StorageMode mode = antonov::fixed_storage;
  if (!antonov::parseMode(argv[antonov::arg_mode], mode))
  {
    std::cerr << "Error: invalid arguments\n";
    return antonov::status_bad_usage;
  }

  std::ifstream input{argv[antonov::arg_input]};
  if (!input)
  {
    std::cerr << "Error: cannot open input file\n";
    return antonov::status_bad_usage;
  }

  std::ofstream output{argv[antonov::arg_output], std::ios::out | std::ios::binary};
  if (!output)
  {
    std::cerr << "Error: cannot open output file\n";
    return antonov::status_bad_usage;
  }

  std::size_t rows = 0;
  std::size_t cols = 0;
  std::size_t count = 0;
  const std::size_t capacity = (mode == antonov::fixed_storage)
    ? static_cast<std::size_t>(antonov::max_fixed_elements)
    : std::numeric_limits< std::size_t >::max();
  if (!antonov::readShape(input, rows, cols, count, capacity))
  {
    std::cerr << "Error: invalid matrix\n";
    return antonov::status_bad_data;
  }

  if (mode == antonov::fixed_storage)
  {
    int data[antonov::max_fixed_elements] = {};
    return antonov::processLoaded(input, output, data, rows, cols, count);
  }

  int *data = nullptr;
  try
  {
    if (count > 0)
    {
      data = new int[count];
    }
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Error: invalid matrix\n";
    return antonov::status_bad_data;
  }

  const int code = antonov::processLoaded(input, output, data, rows, cols, count);
  delete[] data;
  return code;
}
