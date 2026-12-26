#ifndef ARRAY_IO_HPP
#define ARRAY_IO_HPP

#include <cstddef>
#include <istream>

namespace chinikov {
  std::istream& readArray(std::istream& in, int* array, std::size_t size);
}

#endif
