#ifndef MATRIX_IO_HPP
#define MATRIX_IO_HPP

#include <cstddef>
#include <istream>

namespace pingol
{
  bool isEqualStr(const char * lhs, const char * rhs);
  bool readMatrixData(std::istream & in, int * data, std::size_t total);
}

#endif
