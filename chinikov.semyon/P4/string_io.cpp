#include "string_io.hpp"

#include <cctype>
#include <ios>
#include <istream>
#include <new>
#include <utility>

#include "array_utils.hpp"

namespace chinikov
{
  bool isSpaceDelimiter(char ch) noexcept
  {
    return std::isspace(static_cast< unsigned char >(ch)) != 0;
  }

  std::istream& getline(std::istream& in, AsciiString& str, char delim)
  {
    str.clear();
    in >> std::noskipws;
    char ch = 0;
    while (in.get(ch) && ch != delim)
    {
      str.pushBack(ch);
    }
    in >> std::skipws;
    return in;
  }

  std::istream& readWord(std::istream& in, AsciiString& word, bool (*is_delimiter)(char))
  {
    word.clear();
    if (!is_delimiter)
    {
      return in;
    }
    in >> std::noskipws;
    char ch = 0;
    while (in.get(ch))
    {
      if (ch == '\n')
      {
        if (!word.empty())
        {
          in.unget();
        }
        break;
      }
      if (is_delimiter(ch))
      {
        if (!word.empty())
        {
          break;
        }
      }
      else
      {
        word.pushBack(ch);
      }
    }
    in >> std::skipws;
    return in;
  }

  AsciiString* readWords(std::istream& in, std::size_t& word_count, bool (*is_delimiter)(char))
  {
    word_count = 0;
    AsciiString* words = nullptr;
    try
    {
      AsciiString current_word;
      while (readWord(in, current_word, is_delimiter) && !current_word.empty())
      {
        AsciiString* const expanded = expandStringArray(words, word_count, word_count + 1);
        if (!expanded)
        {
          throw std::bad_alloc();
        }
        words = expanded;
        words[word_count] = std::move(current_word);
        ++word_count;
      }
    }
    catch (...)
    {
      delete[] words;
      word_count = 0;
      throw;
    }
    return words;
  }
}
