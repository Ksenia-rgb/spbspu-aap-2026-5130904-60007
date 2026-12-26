#include "greater-less.hpp"
#include <exception>
#include <iostream>

int main()
{
  semenov::GreaterLess counter;
  semenov::SequenceProperty& property = counter;
  try
  {
    if (!semenov::readSequence(std::cin, property))
    {
      std::cerr << "Incorrect input\n";
      return 1;
    }
    std::cout << property() << '\n';
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
