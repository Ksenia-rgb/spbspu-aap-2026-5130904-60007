#include <cstddef>
#include <iostream>

#include "sgn_chg_counter.hpp"

int main()
{
  brattsev::SgnChgCounter counter;
  int value = 0;
  while (std::cin >> value)
  {
    if (value == 0)
    {
      break;
    }
    counter(value);
  }
  if (!std::cin.eof() && std::cin.fail())
  {
    std::cerr << "Error: invalid input\n";
    return 1;
  }
  std::cout << counter() << "\n";
  return 0;
}
