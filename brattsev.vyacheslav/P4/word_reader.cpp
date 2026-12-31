#include "word_reader.hpp"

#include <ios>
#include <istream>
#include <new>

#include "array_utils.hpp"

namespace
{
  constexpr char NEWLINE = '\n';
}

int brattsev::readWords(std::istream& in, AsciiString*& words, std::size_t& count, DelimiterPredicate is_delimiter)
{
  words = nullptr;
  count = 0;
  if (is_delimiter == nullptr)
  {
    return 1;
  }
  in >> std::noskipws;
  AsciiString current;
  bool in_word = false;
  char ch = 0;
  while (in.get(ch))
  {
    if (ch == NEWLINE)
    {
      break;
    }
    if (is_delimiter(ch))
    {
      if (in_word)
      {
        if (!appendWord(words, count, current))
        {
          in >> std::skipws;
          delete[] words;
          words = nullptr;
          count = 0;
          return 1;
        }
        current.clear();
        in_word = false;
      }
    }
    else
    {
      try
      {
        current.insert(current.size(), ch);
      }
      catch (const std::bad_alloc& error)
      {
        (void)error;
        in >> std::skipws;
        delete[] words;
        words = nullptr;
        count = 0;
        return 1;
      }
      in_word = true;
    }
  }
  if (in_word)
  {
    if (!appendWord(words, count, current))
    {
      in >> std::skipws;
      delete[] words;
      words = nullptr;
      count = 0;
      return 1;
    }
  }
  in >> std::skipws;
  return 0;
}
