#include <cstdlib>
#include <fstream>
#include <iostream>
#include "cnt-loc-max.hpp"
#include "matrix-io.hpp"

int main(int argc, char **argv)
{
  if (argc != 4)
  {
    std::cerr << "Error: expected 3 arguments\n";
    return 1;
  }

  char *end_ptr = nullptr;
  long mode = std::strtol(argv[1], &end_ptr, 10);
  if (*argv[1] == '\0' || *end_ptr != '\0' || (mode != 1 && mode != 2))
  {
    std::cerr << "Error: first parameter must be 1 or 2\n";
    return 1;
  }

  std::ifstream input(argv[2]);
  if (!input.is_open())
  {
    std::cerr << "Error: cannot open input file\n";
    return 2;
  }

  long long rows_raw = 0;
  long long cols_raw = 0;
  if (!(input >> rows_raw >> cols_raw) || rows_raw < 0 || cols_raw < 0)
  {
    std::cerr << "Error: invalid matrix dimensions\n";
    return 2;
  }

  size_t rows = static_cast< size_t >(rows_raw);
  size_t cols = static_cast< size_t >(cols_raw);
  constexpr size_t MAX_STATIC_SIZE = 10000;

  if (mode == 1 && rows * cols > MAX_STATIC_SIZE)
  {
    std::cerr << "Error: matrix size exceeds static buffer\n";
    return 2;
  }

  int static_matrix[MAX_STATIC_SIZE] = {};
  int *dynamic_matrix = nullptr;
  int *matrix = static_matrix;

  if (mode == 2 && rows * cols > 0)
  {
    try
    {
      dynamic_matrix = new int[rows * cols];
      matrix = dynamic_matrix;
    }
    catch (const std::bad_alloc &)
    {
      std::cerr << "Error: memory allocation failed\n";
      return 2;
    }
  }

  if (!pingol::readMatrix(input, matrix, rows, cols))
  {
    delete[] dynamic_matrix;
    std::cerr << "Error: invalid matrix elements\n";
    return 2;
  }

  int extra = 0;
  if (input >> extra)
  {
    delete[] dynamic_matrix;
    std::cerr << "Error: extra data in input file\n";
    return 2;
  }

  std::ofstream output(argv[3]);
  if (!output.is_open())
  {
    delete[] dynamic_matrix;
    std::cerr << "Error: cannot open output file\n";
    return 2;
  }

  size_t result = pingol::countLocalMax(matrix, rows, cols);
  pingol::printResult(output, result);

  delete[] dynamic_matrix;
  return 0;
}
