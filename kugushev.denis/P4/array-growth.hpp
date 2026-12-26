#ifndef ARRAY_GROWTH_HPP
#define ARRAY_GROWTH_HPP

#include <cstddef>

namespace kugushev {
  class AString;
  bool growCharacters(char*& buf, std::size_t size, std::size_t& cap);
  bool growWords(AString*& words, std::size_t count, std::size_t& cap);
}

#endif
