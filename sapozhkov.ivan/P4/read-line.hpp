#ifndef READ_LINE_HPP
#define READ_LINE_HPP
#include <cstddef>
#include <istream>
#include "ascii-string.hpp"

namespace sapozhkov
{
  AsciiString* readWords(std::istream& in, size_t& count, bool (*is_separator)(char));
}

#endif
