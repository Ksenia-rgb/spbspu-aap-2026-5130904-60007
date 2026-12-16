#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>
#include <utility>
#include "ascii-string.hpp"

namespace baskakov {
  char* replaceSymbol(char* dest, const char* src, char old_char, char new_char) noexcept
  {
    if ((dest == nullptr) || (src == nullptr)) {
      return dest;
    }

    char* target = dest;
    while (*src != '\0') {
      if (*src == old_char) {
        *target = new_char;
      } else {
        *target = *src;
      }
      ++src;
      ++target;
    }
    *target = '\0';

    return dest;
  }

  AsciiString replaceSymbol(const AsciiString& src, char old_char, char new_char)
  {
    AsciiString result(src);
    for (std::size_t i = 0; i < result.size(); ++i) {
      if (result[i] == old_char) {
        result[i] = new_char;
      }
    }
    return result;
  }

  std::size_t getLength(const char* str) noexcept
  {
    if (str == nullptr) {
      return 0;
    }
    std::size_t length = 0;
    while (str[length] != '\0') {
      ++length;
    }
    return length;
  }
}

int main()
{
  constexpr char target_char = 'c';
  constexpr char replacement_char = 'b';

  try {
    baskakov::AsciiString input_str;
    if (!baskakov::readLine(std::cin, input_str) || input_str.empty()) {
      std::cerr << "Empty input\n";
      return 1;
    }

    const baskakov::AsciiString result_str = baskakov::replaceSymbol(input_str, target_char, replacement_char);
    std::cout << result_str.c_str() << '\n';
    return 0;
  } catch (const std::bad_alloc&) {
    std::cerr << "Unable to allocate dynamic memory\n";
    return 1;
  } catch (const std::exception&) {
    std::cerr << "Error\n";
    return 1;
  }
}
