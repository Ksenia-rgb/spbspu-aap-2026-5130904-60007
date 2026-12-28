#include <cstddef>
#include <iostream>
#include <new>
#include "ascii-string.hpp"
#include "exc-snd.hpp"

int main()
{
  char * input_str = nullptr;
  try
  {
    input_str = pingol::readLine(std::cin);
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Error: memory allocation failed while reading input\n";
    return 1;
  }

  if (input_str == nullptr)
  {
    std::cerr << "Error: empty or invalid input\n";
    return 1;
  }

  const std::size_t input_len = pingol::getStrLength(input_str);
  char * result_str = nullptr;
  try
  {
    result_str = new char[input_len + 1];
  }
  catch (const std::bad_alloc &)
  {
    delete[] input_str;
    std::cerr << "Error: memory allocation failed for result buffer\n";
    return 1;
  }

  const char * excluded_chars = "abc";
  pingol::excludeChars(result_str, input_str, excluded_chars);

  std::cout << result_str << "\n";

  delete[] input_str;
  delete[] result_str;
  return 0;
}
