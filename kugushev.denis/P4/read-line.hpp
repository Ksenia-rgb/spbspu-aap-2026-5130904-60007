#ifndef READ_LINE_HPP
#define READ_LINE_HPP

#include "ascii-string.hpp"

namespace kugushev {
  int readline(AString*& words, std::size_t& count, int (*is_delimiter)(int));
}

#endif
