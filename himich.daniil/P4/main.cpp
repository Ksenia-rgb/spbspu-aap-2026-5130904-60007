#include <iostream>
#include <new>

#include "ascii-string.hpp"
#include "frequent-top.hpp"

int main()
{
  himich::String input_str;

  try {
    if (!himich::getline(std::cin, input_str) || input_str.empty()) {
      std::cerr << "Empty input\n";
      return 1;
    }
  } catch (const std::bad_alloc&) {
    std::cerr << "Unable to allocate dynamic memory\n";
    return 1;
  }

  char result[himich::top_size + 1] = {};
  himich::getFrequentTop(result, input_str.c_str());

  std::cout << result << '\n';
  return 0;
}
