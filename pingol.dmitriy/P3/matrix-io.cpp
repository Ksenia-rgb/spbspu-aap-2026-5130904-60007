#include "matrix-io.hpp"
#include <iostream>

std::istream & pingol::readMatrix(std::istream & in, int * matrix, size_t rows, size_t cols)
{
  size_t total = rows * cols;
  for (size_t i = 0; i < total; ++i)
  {
    if (!(in >> matrix[i]))
    {
      return in;
    }
  }
  return in;
}

void pingol::printResult(std::ostream & out, size_t count)
{
  out << count << "\n";
}
