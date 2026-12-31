#ifndef STRING_READER_HPP
#define STRING_READER_HPP

#include <iosfwd>

#include "ascii_string.hpp"

namespace brattsev
{
  std::istream& operator>>(std::istream& in, AsciiString& str);
}

#endif
