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
  catch (const std::bad_alloc&)
  {
    std::cerr << "Error: memory allocation failed\n";
    return 1;
  }
  const int result = brattsev::countDistinctLatin(str.c_str());
  std::cout << result << "\n";
  return 0;
}
