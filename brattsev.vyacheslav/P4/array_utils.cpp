#include "array_utils.hpp"

#include <new>

bool brattsev::appendWord(AsciiString*& words, std::size_t& count, const AsciiString& word)
{
  AsciiString* new_words = nullptr;
  try
  {
    new_words = new AsciiString[count + 1];
    for (std::size_t i = 0; i < count; ++i)
    {
      new_words[i] = words[i];
    }
    new_words[count] = word;
  }
  catch (const std::bad_alloc& error)
  {
    (void)error;
    delete[] new_words;
    return false;
  }
  delete[] words;
  words = new_words;
  ++count;
  return true;
}
