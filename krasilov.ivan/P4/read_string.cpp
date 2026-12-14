#include "read_string.hpp"

#include "char_buffer.hpp"

#include <istream>
#include <limits>

namespace krasilov {

  char * readString(std::istream & in)
  {
    char * buffer = nullptr;
    std::size_t capacity = 0;
    std::size_t length = 0;

    if (!reserveBuffer(buffer, capacity, length, 1)) {
      return nullptr;
    }

    char current = '\0';
    while (in.get(current) && current != '\n') {
      const std::size_t max_length = std::numeric_limits< std::size_t >::max() - 2;
      if (length > max_length) {
        delete[] buffer;
        return nullptr;
      }

      const std::size_t required = length + 2;
      if (!reserveBuffer(buffer, capacity, length, required)) {
        delete[] buffer;
        return nullptr;
      }

      buffer[length] = current;
      ++length;
    }

    if (in.bad() || (in.fail() && !in.eof())) {
      delete[] buffer;
      return nullptr;
    }

    buffer[length] = '\0';
    return buffer;
  }

}
