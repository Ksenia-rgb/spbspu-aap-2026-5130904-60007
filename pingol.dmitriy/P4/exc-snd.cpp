#include "exc-snd.hpp"
#include <cstddef>

namespace
{
  int containsChar(const char * str, char ch) noexcept
  {
    for (std::size_t i = 0; str[i] != '\0'; ++i)
    {
      if (str[i] == ch)
      {
        return 1;
      }
    }
    return 0;
  }
}

char * pingol::excludeChars(char * dest, const char * src1, const char * src2) noexcept
{
  std::size_t write_idx = 0;
  for (std::size_t read_idx = 0; src1[read_idx] != '\0'; ++read_idx)
  {
    if (containsChar(src2, src1[read_idx]) == 0)
    {
      dest[write_idx] = src1[read_idx];
      ++write_idx;
    }
  }
  dest[write_idx] = '\0';
  return dest;
}
