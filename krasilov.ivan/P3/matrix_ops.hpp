#ifndef MATRIX_OPS_HPP
#define MATRIX_OPS_HPP

#include <cstddef>
#include <iosfwd>

namespace krasilov
{
  using Elem = long long;

  bool readElements(std::istream & in, Elem * data, std::size_t n);
  void applySpiralStep(Elem * m, std::size_t rows, std::size_t cols);
  void printMatrix(std::ostream & out, const Elem * m, std::size_t rows, std::size_t cols);
}

#endif
