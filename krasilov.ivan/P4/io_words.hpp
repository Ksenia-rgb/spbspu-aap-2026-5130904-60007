#ifndef IO_WORDS_HPP
#define IO_WORDS_HPP

#include "ascii_string.hpp"
#include <cstddef>
#include <istream>

namespace krasilov
{
  bool isSpaceDelimiter(char ch);
  AsciiString * readWords(std::istream & in, bool (*is_delim)(char), std::size_t & out_count, bool & out_mem_err);
  void freeWords(AsciiString * words, std::size_t count);
}

#endif
