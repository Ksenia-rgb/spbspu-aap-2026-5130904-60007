#include "matrix_ops.hpp"

#include <istream>
#include <ostream>

namespace krasilov
{
  bool readElements(std::istream & in, Elem * const data, std::size_t n)
  {
    for (std::size_t i{0}; i < n; ++i)
    {
      int v{0};
      if (!(in >> v))
      {
        return false;
      }
      data[i] = v;
    }
    in >> std::ws;
    return in.eof();
  }

  void applySpiralStep(Elem * const m, std::size_t rows, std::size_t cols)
  {
    if ((rows == 0) || (cols == 0) || (m == nullptr))
    {
      return;
    }
    long long top{0};
    long long bottom{static_cast< long long >(rows) - 1};
    long long left{0};
    long long right{static_cast< long long >(cols) - 1};
    Elem k{1};

    while ((top <= bottom) && (left <= right))
    {
      for (long long i{top}; i <= bottom; ++i)
      {
        m[i * cols + left] += k++;
      }
      ++left;
      if (left > right)
      {
        break;
      }

      for (long long j{left}; j <= right; ++j)
      {
        m[bottom * cols + j] += k++;
      }
      --bottom;
      if (top > bottom)
      {
        break;
      }

      for (long long i{bottom}; i >= top; --i)
      {
        m[i * cols + right] += k++;
      }
      --right;
      if (left > right)
      {
        break;
      }

      for (long long j{right}; j >= left; --j)
      {
        m[top * cols + j] += k++;
      }
      ++top;
    }
  }

  void printMatrix(std::ostream & out, const Elem * const m, std::size_t rows, std::size_t cols)
  {
    out << rows << ' ' << cols;
    for (std::size_t i{0}; i < rows * cols; ++i)
    {
      out << ' ' << m[i];
    }
    out << '\n';
  }
}
