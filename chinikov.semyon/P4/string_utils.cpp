#include "string_utils.hpp"

#include <cctype>
#include <cstddef>

namespace chinikov
{
  char* formatString(const char* first_string, const char* second_string, char* new_string) noexcept
  {
    if (!first_string || !second_string || !new_string)
    {
      return nullptr;
    }
    constexpr std::size_t alphabet_size = 26;
    bool present[alphabet_size] = {false};

    for (std::size_t i = 0; first_string[i] != '\0'; ++i)
    {
      const unsigned char ch = static_cast< unsigned char >(first_string[i]);
      if (std::isalpha(ch) != 0)
      {
        const char lower = static_cast< char >(std::tolower(ch));
        present[lower - 'a'] = true;
      }
    }

    for (std::size_t i = 0; second_string[i] != '\0'; ++i)
    {
      const unsigned char ch = static_cast< unsigned char >(second_string[i]);
      if (std::isalpha(ch) != 0)
      {
        const char lower = static_cast< char >(std::tolower(ch));
        present[lower - 'a'] = true;
      }
    }

    std::size_t pos = 0;
    for (std::size_t i = 0; i < alphabet_size; ++i)
    {
      if (present[i])
      {
        new_string[pos++] = static_cast< char >('a' + i);
      }
    }
    new_string[pos] = '\0';

    return new_string;
  }
}
