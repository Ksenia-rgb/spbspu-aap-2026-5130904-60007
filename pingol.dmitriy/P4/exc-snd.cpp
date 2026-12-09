#include "exc-snd.hpp"

namespace
{
  int containsChar(const char * str, char target) noexcept
  {
    if (str == nullptr)
    {
      return 0;
    }
    for (const char * p = str; *p != '\0'; ++p)
    {
      if (*p == target)
      {
        return 1;
      }
    }
    return 0;
  }
}

char * pingol::excludeSecond(char * dest, const char * str1, const char * str2) noexcept
{
  if (dest == nullptr)
  {
    return nullptr;
  }
  if (str1 == nullptr)
  {
    dest[0] = '\0';
    return dest;
  }

  char * out = dest;
  for (const char * p = str1; *p != '\0'; ++p)
  {
    if (containsChar(str2, *p) == 0)
    {
      *out = *p;
      ++out;
    }
  }
  *out = '\0';
  return dest;
}
