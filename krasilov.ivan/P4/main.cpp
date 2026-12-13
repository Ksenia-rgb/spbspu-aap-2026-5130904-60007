#include "ascii_string.hpp"
#include "digits_variant.hpp"
#include "io_words.hpp"

#include <cstddef>
#include <iostream>

int main()
{
  std::size_t count{0};
  bool mem_err{false};
  krasilov::AsciiString * const words{krasilov::readWords(std::cin, krasilov::isSpaceDelimiter, count, mem_err)};
  if (mem_err)
  {
    std::cerr << "Out of memory!\n";
    return 1;
  }
  if (count == 0)
  {
    std::cerr << "Empty input!\n";
    krasilov::freeWords(words, count);
    return 1;
  }

  int seen_digits[10]{};
  for (std::size_t i{0}; i < count; ++i)
  {
    const int res{krasilov::hasRepeatingDigits(words[i].c_str(), seen_digits, words[i].size())};
    std::cout << res << '\n';
  }

  krasilov::freeWords(words, count);
  return 0;
}
