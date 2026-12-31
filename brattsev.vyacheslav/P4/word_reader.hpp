#ifndef WORD_READER_HPP
#define WORD_READER_HPP

#include <cstddef>
#include <iosfwd>

#include "ascii_string.hpp"

namespace brattsev
{
  using DelimiterPredicate = bool (*)(char);

  int readWords(std::istream& in, AsciiString*& words, std::size_t& count, DelimiterPredicate is_delimiter);
}

#endif
