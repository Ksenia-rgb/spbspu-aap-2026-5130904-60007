#include "io_words.hpp"

#include <cctype>
#include <new>

namespace krasilov
{
  bool isSpaceDelimiter(char ch)
  {
    return std::isspace(static_cast< unsigned char >(ch)) != 0;
  }

  AsciiString *readWords(std::istream &in, bool (*const is_delim)(char), std::size_t &out_count, bool &out_mem_err)
  {
    out_count = 0;
    out_mem_err = false;
    if (is_delim == nullptr)
    {
      return nullptr;
    }

    std::size_t words_cap{4};
    AsciiString *words{new (std::nothrow) AsciiString[words_cap]};
    if (words == nullptr)
    {
      out_mem_err = true;
      return nullptr;
    }

    AsciiString current;
    if (current.data() == nullptr)
    {
      delete[] words;
      out_mem_err = true;
      return nullptr;
    }

    in >> std::noskipws;
    char ch{};
    while (in.get(ch) && ch != '\n')
    {
      if (is_delim(ch))
      {
        if (current.size() > 0)
        {
          if (out_count == words_cap)
          {
            const std::size_t next_cap{words_cap * 2};
            AsciiString *const next_words{new (std::nothrow) AsciiString[next_cap]};
            if (next_words == nullptr)
            {
              delete[] words;
              out_mem_err = true;
              in >> std::skipws;
              return nullptr;
            }
            for (std::size_t i{0}; i < out_count; ++i)
            {
              next_words[i] = static_cast< AsciiString && >(words[i]);
            }
            delete[] words;
            words = next_words;
            words_cap = next_cap;
          }
          words[out_count] = static_cast< AsciiString && >(current);
          ++out_count;
          current.clear();
        }
      }
      else
      {
        current.pushBack(ch);
        if (current.data() == nullptr)
        {
          delete[] words;
          out_mem_err = true;
          in >> std::skipws;
          return nullptr;
        }
      }
    }

    if (current.size() > 0)
    {
      if (out_count == words_cap)
      {
        const std::size_t next_cap{words_cap * 2};
        AsciiString *const next_words{new (std::nothrow) AsciiString[next_cap]};
        if (next_words == nullptr)
        {
          delete[] words;
          out_mem_err = true;
          in >> std::skipws;
          return nullptr;
        }
        for (std::size_t i{0}; i < out_count; ++i)
        {
          next_words[i] = static_cast< AsciiString && >(words[i]);
        }
        delete[] words;
        words = next_words;
      }
      words[out_count] = static_cast< AsciiString && >(current);
      ++out_count;
    }

    in >> std::skipws;
    return words;
  }

  void freeWords(AsciiString const *const words, std::size_t count)
  {
    (void)count;
    delete[] words;
  }
}
