#include "read-line.hpp"

#include <iostream>
#include "array-growth.hpp"

int kugushev::readline(AString*& words, std::size_t& count, int (*is_delimiter)(int))
{
  if (!is_delimiter) {
    return inputerr;
  }
  count = 0;
  std::size_t cap = 0;
  bool in_word = false;
  char c = 0;
  while (std::cin.get(c) && c != '\n') {
    if (is_delimiter(static_cast< unsigned char >(c))) {
      in_word = false;
      continue;
    }
    if (!in_word) {
      if (count == cap && !growWords(words, count, cap)) {
        return memerr;
      }
      ++count;
      in_word = true;
    }
    AString& word = words[count - 1];
    const int error = word.insert(word.size(), c);
    if (error) {
      return error;
    }
  }
  return std::cin.bad() || count == 0 ? inputerr : 0;
}
