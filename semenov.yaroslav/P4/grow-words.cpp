#include "grow-words.hpp"

#include <limits>
#include <new>
#include <utility>

void semenov::appendWord(
    std::unique_ptr< AsciiString[] >& words, std::size_t& count, std::size_t& capacity, AsciiString&& word)
{
  if (count == capacity)
  {
    if (capacity > std::numeric_limits< std::size_t >::max() / 2)
    {
      throw std::bad_alloc();
    }
    const std::size_t expanded = capacity ? capacity * 2 : 1;
    std::unique_ptr< AsciiString[] > next(new AsciiString[expanded]);
    for (std::size_t i = 0; i < count; ++i)
    {
      next[i] = std::move(words[i]);
    }
    words = std::move(next);
    capacity = expanded;
  }
  words[count] = std::move(word);
  ++count;
}
