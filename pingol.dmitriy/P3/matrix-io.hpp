#ifndef MATRIX_IO_HPP
#define MATRIX_IO_HPP

#include <cstddef>
#include <iosfwd>

namespace pingol
{
  std::istream & readMatrix(std::istream & in, int * matrix, size_t rows, size_t cols);
  void printResult(std::ostream & out, size_t count);
}

#endif
