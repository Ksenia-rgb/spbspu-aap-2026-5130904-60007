#include <iostream>
#include <new>
#include "ascii-string.hpp"
#include "exc-snd.hpp"

int main()
{
  const char *second_str = "abc";
  size_t words_count = 0;
  pingol::AsciiString *words = nullptr;

  try
  {
    words = pingol::readWords(std::cin, words_count, pingol::isSpaceDelim);
    for (size_t i = 0; i < words_count; ++i)
    {
      char *buffer = new char[words[i].size() + 1];
      pingol::excludeSecond(buffer, words[i].cStr(), second_str);
      std::cout << buffer << "\n";
      delete[] buffer;
    }
  }
  catch (const std::bad_alloc &)
  {
    delete[] words;
    std::cerr << "Error: memory allocation failed\n";
    return 1;
  }
  catch (const std::exception &e)
  {
    delete[] words;
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  delete[] words;
  return 0;
}
