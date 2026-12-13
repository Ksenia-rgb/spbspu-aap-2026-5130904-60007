#include "digits_variant.hpp"

#include <cctype>

namespace krasilov
{
  int hasRepeatingDigits(const char * const str, int * const scratch10, std::size_t max_len) noexcept
  {
    if (str == nullptr || scratch10 == nullptr)
    {
      return 0;
    }
    for (int d{0}; d < 10; ++d)
    {
      scratch10[d] = 0;
    }
    for (std::size_t i{0}; i < max_len && str[i] != '\0'; ++i)
    {
      const unsigned char uch{static_cast< unsigned char >(str[i])};
      if (std::isdigit(uch) != 0)
      {
        const int d{str[i] - '0'};
        if (scratch10[d] != 0)
        {
          return 1;
        }
        scratch10[d] = 1;
      }
    }
    return 0;
  }
}
