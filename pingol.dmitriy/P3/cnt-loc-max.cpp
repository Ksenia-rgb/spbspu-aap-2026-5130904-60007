#include "cnt-loc-max.hpp"

namespace
{
  bool isLocalMax(const int * matrix, std::size_t cols, std::size_t r, std::size_t c)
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
}

std::size_t pingol::countLocalMax(const int * matrix, std::size_t rows, std::size_t cols)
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
