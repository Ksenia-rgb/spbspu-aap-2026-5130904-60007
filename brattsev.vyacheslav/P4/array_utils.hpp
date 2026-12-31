#ifndef ARRAY_UTILS_HPP
#define ARRAY_UTILS_HPP

#include <cstddef>

#include "ascii_string.hpp"

namespace brattsev
{
  bool appendWord(AsciiString*& words, std::size_t& count, const AsciiString& word);
}

#endif
