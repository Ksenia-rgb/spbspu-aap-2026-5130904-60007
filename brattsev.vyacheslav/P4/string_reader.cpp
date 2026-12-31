#include "string_reader.hpp"

#include <ios>
#include <istream>

namespace
{
  constexpr char NEWLINE = '\n';
}

std::istream& brattsev::operator>>(std::istream& in, AsciiString& str)
{
  str.clear();
  in >> std::noskipws;
  try
  {
    char ch = 0;
    while (in.get(ch) && ch != NEWLINE)
    {
      str.insert(str.size(), ch);
    }
  }
  catch (...)
  {
    in >> std::skipws;
    throw;
  }
  in >> std::skipws;
  return in;
}
