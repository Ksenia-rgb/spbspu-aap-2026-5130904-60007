#ifndef READ_LINE_HPP
#define READ_LINE_HPP
#include <cstddef>
#include <istream>
#include "ascii-string.hpp"

namespace sapozhkov
{
  char* readLine(std::istream& in, size_t& size);
  std::istream& readLine(std::istream& in, AsciiString& str);
}

#endif
