#include <cctype>
#include <cstddef>
#include <iostream>

#include "ascii_string.hpp"
#include "distinct_latin.hpp"
#include "word_reader.hpp"

namespace
{
  constexpr int BYTE_MASK = 0xFF;

  bool isWhitespace(char ch)
  {
    return std::isspace(ch & BYTE_MASK) != 0;
  }
}

int main()
{
  brattsev::AsciiString* words = nullptr;
  std::size_t count = 0;
  const int status = brattsev::readWords(std::cin, words, count, isWhitespace);
  if (status != 0 || count == 0)
  {
    std::cerr << "Error: invalid input or memory allocation failed\n";
    delete[] words;
    return 1;
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    std::cout << brattsev::countDistinctLatin(words[i].cStr()) << "\n";
  }
  delete[] words;
  return 0;
}
