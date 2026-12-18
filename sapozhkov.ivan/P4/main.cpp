#include <cctype>
#include <cstddef>
#include <iostream>
#include <new>
#include "ascii-string.hpp"
#include "has-same.hpp"
#include "read-line.hpp"

namespace
{
  bool isSpace(char c)
  {
    return std::isspace(static_cast< unsigned char >(c)) != 0;
  }
}

int main()
{
  const char* const second = "abs";
  size_t count = 0;
  sapozhkov::AsciiString* words = nullptr;
  try
  {
    words = sapozhkov::readWords(std::cin, count, isSpace);
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Not enough memory" << '\n';
    return 1;
  }
  if (count == 0 && std::cin.eof())
  {
    delete[] words;
    std::cerr << "No input\n";
    return 1;
  }
  for (size_t i = 0; i < count; ++i)
  {
    std::cout << sapozhkov::hasSame(words[i].cStr(), second) << '\n';
  }
  delete[] words;
}
