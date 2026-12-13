#include "ascii-string.hpp"
#include <istream>

namespace shibaev {
  std::istream &getline(std::istream &input, AsciiString &line)
  {
    const std::istream::sentry guard(input, true);
    if (!guard) {
      return input;
    }

    line = AsciiString{};
    char ch = {};
    while (input.get(ch) && ch != '\n') {
      line.insert(line.size(), ch);
    }

    if (input.eof() && !input.bad() && line.size() != 0) {
      input.clear(input.rdstate() & ~std::ios::failbit);
    }

    return input;
  }
}
