#include "read-line.hpp"
#include <utility>
#include "expand.hpp"

sapozhkov::AsciiString* sapozhkov::readWords(std::istream& in, size_t& count, bool (*is_separator)(char))
{
  AsciiString* words = nullptr;
  AsciiString word;
  char c = 0;
  in >> std::noskipws;
  try
  {
    while (in >> c && c != '\n')
    {
      if (!is_separator(c))
      {
        word.pushBack(c);
      }
      else if (!word.empty())
      {
        words = expand(words, count, std::move(word));
        ++count;
      }
    }
    if (!word.empty())
    {
      words = expand(words, count, std::move(word));
      ++count;
    }
  }
  catch (...)
  {
    delete[] words;
    throw;
  }
  return words;
}
