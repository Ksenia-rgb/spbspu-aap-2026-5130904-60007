#include "distinct_latin.hpp"

#include <cctype>

namespace
{
  constexpr int ALPHABET_SIZE = 26;
  constexpr char LOWER_A = 'a';
  constexpr char LOWER_Z = 'z';
  constexpr char NULL_CHAR = '\0';
  constexpr int BYTE_MASK = 0xFF;
}

int brattsev::countDistinctLatin(const char* str) noexcept
{
  if (str == nullptr)
  {
    return 0;
  }
  int seen[ALPHABET_SIZE] = {0};
  int result = 0;
  for (int i = 0; str[i] != NULL_CHAR; ++i)
  {
    const int ch = str[i] & BYTE_MASK;
    if (std::isalpha(ch) != 0)
    {
      const int lower = std::tolower(ch);
      if (lower >= LOWER_A && lower <= LOWER_Z)
      {
        const int index = lower - LOWER_A;
        if (seen[index] == 0)
        {
          seen[index] = 1;
          ++result;
        }
      }
    }
  }
  return result;
}
