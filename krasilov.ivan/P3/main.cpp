#include "matrix_ops.hpp"
#include "variants.hpp"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <new>

#define ERROR_BAD_ARGS 1
#define ERROR_BAD_DATA 2
#define FIXED_CAPACITY 10000

namespace krasilov
{
  int parseMode(const char * const s)
  {
    if ((s[0] == '1' || s[0] == '2') && (s[1] == '\0'))
    {
      return s[0] - '0';
    }
    return 0;
  }

  int process(std::istream & in, const char * const out_name, Elem * const data, std::size_t rows, std::size_t cols)
  {
    if (!readElements(in, data, rows * cols))
    {
      std::cerr << "Incorrect matrix" << '\n';
      return ERROR_BAD_DATA;
    }
    runVariantTransform(data, rows, cols);

    std::ofstream out(out_name);
    if (!out)
    {
      std::cerr << "Cannot open output file" << '\n';
      return ERROR_BAD_DATA;
    }
    printMatrix(out, data, rows, cols);
    return 0;
  }
}

int main(int argc, char * argv[])
{
  if (argc != 4)
  {
    std::cerr << "Usage: ./lab num input output" << '\n';
    return ERROR_BAD_ARGS;
  }

  const int mode{krasilov::parseMode(argv[1])};
  if (mode == 0)
  {
    std::cerr << "First parameter must be 1 or 2" << '\n';
    return ERROR_BAD_ARGS;
  }

  std::ifstream in(argv[2]);
  if (!in)
  {
    std::cerr << "Cannot open input file" << '\n';
    return ERROR_BAD_DATA;
  }

  int r{0};
  int c{0};
  if (!(in >> r >> c) || (r < 0) || (c < 0))
  {
    std::cerr << "Incorrect matrix" << '\n';
    return ERROR_BAD_DATA;
  }
  const std::size_t rows{static_cast< std::size_t >(r)};
  const std::size_t cols{static_cast< std::size_t >(c)};
  const std::size_t total{rows * cols};

  if (mode == 1)
  {
    if (total > FIXED_CAPACITY)
    {
      std::cerr << "Matrix is too large" << '\n';
      return ERROR_BAD_DATA;
    }
    krasilov::Elem data[FIXED_CAPACITY] = {};
    return krasilov::process(in, argv[3], data, rows, cols);
  }

  krasilov::Elem * const data{new (std::nothrow) krasilov::Elem[total]};
  if (data == nullptr)
  {
    std::cerr << "Not enough memory" << '\n';
    return ERROR_BAD_DATA;
  }
  const int code{krasilov::process(in, argv[3], data, rows, cols)};
  delete[] data;
  return code;
}
