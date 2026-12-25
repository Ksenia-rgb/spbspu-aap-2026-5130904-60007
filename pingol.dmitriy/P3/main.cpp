#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>

namespace pingol
{
  bool isEqualStr(const char *lhs, const char *rhs)
  {
    std::size_t idx = 0;
    while (lhs[idx] != '\0' && rhs[idx] != '\0')
    {
      if (lhs[idx] != rhs[idx])
      {
        return false;
      }
      ++idx;
    }
    return lhs[idx] == rhs[idx];
  }

  bool readMatrixData(std::istream &in, int *data, std::size_t total)
  {
    for (std::size_t i = 0; i < total; ++i)
    {
      if (!(in >> data[i]))
      {
        return false;
      }
    }
    int extra = 0;
    return !(in >> extra) && in.eof();
  }

  bool isLocalMax(const int *matrix, std::size_t cols, std::size_t r, std::size_t c)
  {
    const int current = matrix[r * cols + c];
    for (std::size_t dr = r - 1; dr <= r + 1; ++dr)
    {
      for (std::size_t dc = c - 1; dc <= c + 1; ++dc)
      {
        if ((dr != r || dc != c) && current <= matrix[dr * cols + dc])
        {
          return false;
        }
      }
    }
    return true;
  }

  std::size_t countLocalMax(const int *matrix, std::size_t rows, std::size_t cols)
  {
    if (rows < 3 || cols < 3)
    {
      return 0;
    }

    std::size_t count = 0;
    for (std::size_t r = 1; r + 1 < rows; ++r)
    {
      for (std::size_t c = 1; c + 1 < cols; ++c)
      {
        if (isLocalMax(matrix, cols, r, c))
        {
          ++count;
        }
      }
    }
    return count;
  }
}

int main(int argc, char *argv[])
{
  if (argc != 4)
  {
    std::cerr << "Error: invalid number of arguments\n";
    return 1;
  }

  int mode = 0;
  if (pingol::isEqualStr(argv[1], "1"))
  {
    mode = 1;
  }
  else if (pingol::isEqualStr(argv[1], "2"))
  {
    mode = 2;
  }
  else
  {
    std::cerr << "Error: invalid task mode parameter\n";
    return 1;
  }

  std::ifstream input(argv[2]);
  if (!input.is_open())
  {
    std::cerr << "Error: cannot open input file\n";
    return 2;
  }

  std::size_t rows = 0;
  std::size_t cols = 0;
  if (!(input >> rows >> cols))
  {
    std::cerr << "Error: invalid matrix dimensions\n";
    return 2;
  }

  if (cols != 0 && rows > std::numeric_limits< std::size_t >::max() / cols)
  {
    std::cerr << "Error: matrix size overflow\n";
    return 2;
  }

  const std::size_t total = rows * cols;
  constexpr std::size_t max_static_size = 10000;

  if (mode == 1 && total > max_static_size)
  {
    std::cerr << "Error: matrix exceeds static array limit\n";
    return 2;
  }

  std::size_t result = 0;

  if (mode == 1)
  {
    int static_matrix[max_static_size] = {};
    if (!pingol::readMatrixData(input, static_matrix, total))
    {
      std::cerr << "Error: invalid matrix elements\n";
      return 2;
    }
    result = pingol::countLocalMax(static_matrix, rows, cols);
  }
  else
  {
    int *dynamic_matrix = nullptr;
    try
    {
      dynamic_matrix = total > 0 ? new int[total] : nullptr;
    }
    catch (const std::bad_alloc &)
    {
      std::cerr << "Error: memory allocation failed\n";
      return 2;
    }

    if (!pingol::readMatrixData(input, dynamic_matrix, total))
    {
      delete[] dynamic_matrix;
      std::cerr << "Error: invalid matrix elements\n";
      return 2;
    }

    result = pingol::countLocalMax(dynamic_matrix, rows, cols);
    delete[] dynamic_matrix;
  }

  std::ofstream output(argv[3]);
  if (!output.is_open())
  {
    std::cerr << "Error: cannot open output file\n";
    return 2;
  }

  output << result << "\n";
  return 0;
}
