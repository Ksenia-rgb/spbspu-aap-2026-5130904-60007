#include "array-growth.hpp"

#include <limits>
#include <new>
#include <utility>
#include "ascii-string.hpp"

namespace kugushev {
  constexpr std::size_t capacity = 16;
  constexpr std::size_t coef = 2;

  std::size_t nextCapacity(std::size_t cap)
  {
    if (cap > std::numeric_limits< std::size_t >::max() / coef) {
      return 0;
    }
    return cap == 0 ? capacity : cap * coef;
  }

  bool growCharacters(char*& buf, std::size_t size, std::size_t& cap)
  {
    const std::size_t next = nextCapacity(cap);
    if (next == 0) {
      return false;
    }
    char* const bigger = new (std::nothrow) char[next];
    if (!bigger) {
      return false;
    }
    for (std::size_t i = 0; i < size; ++i) {
      bigger[i] = buf[i];
    }
    delete[] buf;
    buf = bigger;
    cap = next;
    return true;
  }

  bool growWords(AString*& words, std::size_t count, std::size_t& cap)
  {
    const std::size_t next = nextCapacity(cap);
    if (next == 0) {
      return false;
    }
    AString* const bigger = new (std::nothrow) AString[next];
    if (!bigger) {
      return false;
    }
    for (std::size_t i = 0; i < count; ++i) {
      bigger[i] = std::move(words[i]);
    }
    delete[] words;
    words = bigger;
    cap = next;
    return true;
  }
}
