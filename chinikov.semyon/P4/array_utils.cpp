#include "array_utils.hpp"

#include <new>
#include <utility>

#include "ascii_string.hpp"

namespace chinikov
{
  char* expandCharBuffer(const char* src, std::size_t size, std::size_t new_capacity) noexcept
  {
    if (new_capacity <= size)
    {
      return nullptr;
    }
    char* const new_buffer = new (std::nothrow) char[new_capacity];
    if (!new_buffer)
    {
      return nullptr;
    }
    if (src)
    {
      for (std::size_t i = 0; i < size; ++i)
      {
        new_buffer[i] = src[i];
      }
    }
    new_buffer[size] = '\0';
    return new_buffer;
  }

  AsciiString* expandStringArray(AsciiString* src, std::size_t old_size, std::size_t new_size)
  {
    if (new_size < old_size)
    {
      return nullptr;
    }
    AsciiString* const new_array = new (std::nothrow) AsciiString[new_size];
    if (!new_array)
    {
      return nullptr;
    }
    if (src)
    {
      for (std::size_t i = 0; i < old_size; ++i)
      {
        new_array[i] = std::move(src[i]);
      }
      delete[] src;
    }
    return new_array;
  }
}
