#include "sign-counter.hpp"
#include <iostream>

int main()
{
  shibaev::SignCounter counter;
  int value = 0;
  while ((std::cin >> value) && (value != 0)) {
    counter(value);
  }

  if (!std::cin) {
    std::cerr << "Incorrect input" << '\n';
    return 1;
  }

  std::cout << counter() << '\n';
  return 0;
}
