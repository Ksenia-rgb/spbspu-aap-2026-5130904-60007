#include "array_io.hpp"
#include <cstddef>
#include <istream>

std::istream& chinikov::readArray(std::istream& in, int* array, std::size_t size)
{
  for (std::size_t i = 0; i < size; ++i) {
    if (!(in >> array[i])) {
      return in;
    }
  }
  return in;
}
