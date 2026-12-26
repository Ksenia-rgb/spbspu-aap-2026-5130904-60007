#include <cctype>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <new>
#include "read-line.hpp"
#include "variant.hpp"

namespace kugushev {
  bool printResult(const AString& input)
  {
    const char* const second = "def ";
    const std::size_t extra = std::strlen(second) + 1;
    if (input.size() > std::numeric_limits< std::size_t >::max() - extra) {
      return false;
    }
    char* const result = new (std::nothrow) char[input.size() + extra];
    if (!result) {
      return false;
    }
    uniteTwo(input.cStr(), second, result);
    std::cout << result << "\n";
    delete[] result;
    return true;
  }
}

int main()
{
  std::size_t count = 0;
  kugushev::AString* words = nullptr;
  int error = kugushev::readline(words, count, std::isspace);
  for (std::size_t i = 0; i < count && !error; ++i) {
    if (!kugushev::printResult(words[i])) {
      error = kugushev::memerr;
    }
  }
  delete[] words;
  if (error == kugushev::memerr) {
    std::cerr << "Not enough memory\n";
  } else if (error == kugushev::inputerr) {
    std::cerr << "Empty or invalid input\n";
  }
  return error;
}
