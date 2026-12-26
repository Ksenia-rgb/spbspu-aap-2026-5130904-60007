#include "matrix-io.hpp"

bool pingol::isEqualStr(const char * lhs, const char * rhs)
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

bool pingol::readMatrixData(std::istream & in, int * data, std::size_t total)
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
