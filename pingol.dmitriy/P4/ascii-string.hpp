#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>
#include <istream>

namespace pingol
{
  std::size_t getStrLength(const char * str) noexcept;
  char * readLine(std::istream & in);
}

#endif
