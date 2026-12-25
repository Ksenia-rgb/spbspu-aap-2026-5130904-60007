#include <cstddef>
#include <iostream>
#include <new>

#include "ascii_string.hpp"
#include "string_io.hpp"
#include "string_utils.hpp"

int main()
{
  constexpr const char* second_string = "def_ghk";
  constexpr std::size_t max_alphabet_size = 27;

  try
  {
    std::size_t word_count = 0;
    chinikov::AsciiString* const words = chinikov::readWords(std::cin, word_count, chinikov::isSpaceDelimiter);

    if (word_count == 0)
    {
      delete[] words;
      std::cerr << "Unable to read input stream\n";
      return 1;
    }

    char* const new_string = new (std::nothrow) char[max_alphabet_size];
    if (!new_string)
    {
      delete[] words;
      std::cerr << "Unable to allocate memory\n";
      return 1;
    }

    for (std::size_t i = 0; i < word_count; ++i)
    {
      std::cout << chinikov::formatString(words[i].cStr(), second_string, new_string) << '\n';
    }

    delete[] new_string;
    delete[] words;
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Unable to allocate dynamic memory\n";
    return 1;
  }

  return 0;
}
