#include "cnt-loc-max.hpp"

namespace
{
  bool isLocalMax(const int * matrix, size_t cols, size_t r, size_t c)
  {
    int center = matrix[r * cols + c];
    for (size_t dr = 0; dr < 3; ++dr)
    {
      for (size_t dc = 0; dc < 3; ++dc)
      {
        if (dr == 1 && dc == 1)
        {
          continue;
        }
        size_t nr = r + dr - 1;
        size_t nc = c + dc - 1;
        if (center <= matrix[nr * cols + nc])
        {
          return false;
        }
      }
    }
    return true;
  }
}

size_t pingol::countLocalMax(const int * matrix, size_t rows, size_t cols)
{
  if (rows < 3 || cols < 3)
  {
    return 0;
  }

  size_t count = 0;
  for (size_t r = 1; r + 1 < rows; ++r)
  {
    for (size_t c = 1; c + 1 < cols; ++c)
    {
      if (isLocalMax(matrix, cols, r, c))
      {
        ++count;
      }
    }
  }
  return count;
}
