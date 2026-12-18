#include "expand.hpp"
#include <utility>
#include "ascii-string.hpp"

char* sapozhkov::expand(const char* str, size_t size, size_t capacity)
{
  char* const bigger = new char[capacity];
  for (size_t i = 0; i < size; ++i)
  {
    bigger[i] = str[i];
  }
  return bigger;
}

sapozhkov::AsciiString* sapozhkov::expand(AsciiString* words, size_t size, AsciiString&& last)
{
  AsciiString* const bigger = new AsciiString[size + 1];
  for (size_t i = 0; i < size; ++i)
  {
    bigger[i] = std::move(words[i]);
  }
  bigger[size] = std::move(last);
  delete[] words;
  return bigger;
}
