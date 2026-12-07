#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>
#include <cstddef>
#include <istream>

bool readMatrix(std::istream & input, int * matrix, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    if (!(input >> matrix[i]))
    {
      return false;
    }
  }
  input >> std::ws;
  return input.eof() && !input.bad();
}

namespace
{
  bool noZeros(const int * matrix, std::size_t rows, std::size_t cols,
      std::size_t row, std::size_t col)
  {
    while (row < rows && col < cols)
    {
      if (matrix[row * cols + col] == 0)
      {
        return false;
      }
      ++row;
      ++col;
    }
    return true;
  }
}

std::size_t countDiagonals(const int * matrix, std::size_t rows, std::size_t cols)
{
  if (rows == 0 || cols == 0)
  {
    return 0;
  }
  std::size_t result = 0;
  for (std::size_t col = 1; col < cols; ++col)
  {
    if (noZeros(matrix, rows, cols, 0, col))
    {
      ++result;
    }
  }
  for (std::size_t row = 1; row < rows; ++row)
  {
    if (noZeros(matrix, rows, cols, row, 0))
    {
      ++result;
    }
  }
  return result;
}

int main(int argc, char * argv[])
{
  if (argc != 4 || (std::strcmp(argv[1], "1") != 0 && std::strcmp(argv[1], "2") != 0))
  {
    std::cerr << "Invalid arguments\n";
    return 1;
  }
  std::ifstream input(argv[2]);
  long long r = 0;
  long long c = 0;
  if (!(input >> r >> c) || r < 0 || c < 0)
  {
    std::cerr << "Invalid matrix dimensions\n";
    return 2;
  }
  const auto max_size = std::numeric_limits<std::size_t>::max() / sizeof(int);
  if (static_cast<unsigned long long>(r) > max_size ||
      static_cast<unsigned long long>(c) > max_size ||
      (c != 0 && static_cast<unsigned long long>(r) > max_size / c))
  {
    std::cerr << "Matrix is too large\n";
    return 2;
  }
  const auto rows = static_cast<std::size_t>(r);
  const auto cols = static_cast<std::size_t>(c);
  const std::size_t count = rows * cols;
  std::size_t result = 0;
  if (std::strcmp(argv[1], "1") == 0)
  {
    int matrix[10000];
    if (count > 10000 || !readMatrix(input, matrix, count))
    {
      std::cerr << "Invalid matrix\n";
      return 2;
    }
    result = countDiagonals(matrix, rows, cols);
  }
  else
  {
    int * matrix = nullptr;
    try
    {
      matrix = new int[count];
    }
    catch (const std::bad_alloc &)
    {
      std::cerr << "Memory allocation failed\n";
      return 2;
    }
    if (!readMatrix(input, matrix, count))
    {
      delete[] matrix;
      std::cerr << "Invalid matrix\n";
      return 2;
    }
    result = countDiagonals(matrix, rows, cols);
    delete[] matrix;
  }
  std::ofstream output(argv[3]);
  output << result << '\n';
  output.close();
  if (!output)
  {
    std::cerr << "Cannot write output file\n";
    return 2;
  }
  return 0;
}
