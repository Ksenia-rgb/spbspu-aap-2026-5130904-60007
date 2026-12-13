#include <cctype>
#include <new>
#include <iostream>
#include <cstddef>
#include "ascii-string.hpp"

namespace shibaev {
  const std::size_t alphabet_size = 26;
  const int error_code = 1;

  std::size_t distinctLetters(const char *str);
}

int main()
{
  shibaev::AsciiString source;

  try {
    if (!(shibaev::getline(std::cin, source))) {
      std::cerr << "Invalid input\n";
      return shibaev::error_code;
    }
  } catch (const std::bad_alloc &) {
    std::cerr << "Memory allocation failed\n";
    return shibaev::error_code;
  }

  const std::size_t count = shibaev::distinctLetters(source.data());

  std::cout << count << '\n';
  std::cout.flush();

  if (!std::cout) {
    std::cerr << "Output error\n";
    return shibaev::error_code;
  }

  return 0;
}

std::size_t shibaev::distinctLetters(const char *const str)
{
  if (str == nullptr) {
    return 0;
  }

  bool letters[shibaev::alphabet_size]{};
  std::size_t i = 0;

  while (str[i] != '\0') {
    const char c = static_cast< char >(std::tolower(static_cast< unsigned char >(str[i])));
    if ((c >= 'a') && (c <= 'z')) {
      letters[c - 'a'] = true;
    }
    i++;
  }

  std::size_t count = 0;
  for (i = 0; i < shibaev::alphabet_size; i++) {
    if (letters[i]) {
      count++;
    }
  }

  return count;
}
