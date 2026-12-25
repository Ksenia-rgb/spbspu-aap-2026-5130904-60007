#ifndef ARRAY_UTILS_HPP
#define ARRAY_UTILS_HPP

#include <cstddef>

namespace chinikov
{
  class AsciiString;

  char* expandCharBuffer(const char* src, std::size_t size, std::size_t new_capacity) noexcept;
  AsciiString* expandStringArray(AsciiString* src, std::size_t old_size, std::size_t new_size);
}

#endif
