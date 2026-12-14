#include "digits.hpp"
#include "read_string.hpp"

#include <iostream>

int main()
{
  const char * const buffer = krasilov::readString(std::cin);
  if (buffer == nullptr) {
    std::cerr << "Out of memory or input error!" << '\n';
    return 1;
  }

  if (buffer[0] == '\0') {
    std::cerr << "Empty input!" << '\n';
    delete[] buffer;
    return 1;
  }

  std::cout << krasilov::hasRepeatingDigits(buffer) << '\n';
  delete[] buffer;
  return 0;
}
