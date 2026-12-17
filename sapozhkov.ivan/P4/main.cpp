#include <iostream>
#include <new>
#include "ascii-string.hpp"
#include "has-same.hpp"
#include "read-line.hpp"

int main()
{
  const char* const second = "abs";
  sapozhkov::AsciiString str;
  try
  {
    sapozhkov::readLine(std::cin, str);
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Not enough memory" << '\n';
    return 1;
  }
  if (str.empty() && std::cin.eof())
  {
    std::cerr << "No input\n";
    return 1;
  }
  std::cout << sapozhkov::hasSame(str.cStr(), second) << '\n';
}
