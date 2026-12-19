#include <iostream>
#include "console.hpp"

int main()
{
  krasilov::Console console;
  console.run(std::cin, std::cout);
  return 0;
}
