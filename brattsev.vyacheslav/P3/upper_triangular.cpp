#include "upper_triangular.hpp"

namespace brattsev
{
  bool isUpperTriangular(const int* matrix, int rows, int cols)
  {
    if (rows <= 0 || cols <= 0)
    {
      return false;
    }
    const int side = (rows < cols) ? rows : cols;
    for (int i = 0; i < side; ++i)
    {
      for (int j = 0; j < i; ++j)
      {
        if (matrix[i * cols + j] != 0)
        {
          return false;
        }
      }
    }
    return true;
  }
}
