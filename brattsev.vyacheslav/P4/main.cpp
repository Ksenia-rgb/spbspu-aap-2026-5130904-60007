#include <iostream>
#include <new>

#include "ascii_string.hpp"
#include "distinct_latin.hpp"
#include "string_reader.hpp"

int main()
{
  brattsev::AsciiString str;
  try
  {
    std::cin >> str;
  }
  catch (const std::bad_alloc& error)
  {
    std::cerr << "Error: memory allocation failed: " << error.what() << "\n";
    return 1;
  }
  if (!std::cin || str.empty())
  {
    std::cerr << "Error: empty input\n";
    return 1;
  }
  const int result = brattsev::countDistinctLatin(str.cStr());
  std::cout << result << "\n";
  return 0;
}
