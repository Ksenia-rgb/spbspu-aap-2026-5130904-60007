#ifndef STRING_IO_HPP
#define STRING_IO_HPP

#include <cstddef>
#include <istream>

#include "ascii_string.hpp"

namespace chinikov
{
  bool isSpaceDelimiter(char ch) noexcept;
  std::istream& getline(std::istream& in, AsciiString& str, char delim = '\n');
  std::istream& readWord(std::istream& in, AsciiString& word, bool (*is_delimiter)(char));
  AsciiString* readWords(std::istream& in, std::size_t& word_count, bool (*is_delimiter)(char));
}

#endif
