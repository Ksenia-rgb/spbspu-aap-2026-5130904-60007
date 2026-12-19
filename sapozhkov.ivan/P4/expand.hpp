#ifndef EXPAND_HPP
#define EXPAND_HPP
#include <cstddef>

namespace sapozhkov
{
  class AsciiString;
  char* expand(const char* str, size_t size, size_t capacity);
  AsciiString* expand(AsciiString* words, size_t size, AsciiString&& last);
}

#endif
