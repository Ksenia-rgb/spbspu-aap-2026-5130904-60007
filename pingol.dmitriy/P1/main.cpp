#include <iostream>
#include <stdexcept>
#include "grt-lss.hpp"

int main()
{
  pingol::ISeqProperty * prop = nullptr;
  try
  {
    prop = new pingol::GrtLss();
    int value = 0;
    while ((std::cin >> value) && (value != 0))
    {
      (*prop)(value);
    }
    if (!std::cin && !std::cin.eof())
    {
      delete prop;
      std::cerr << "Error: invalid input\n";
      return 1;
    }
    std::cout << (*prop)() << "\n";
  }
  catch (const std::overflow_error & e)
  {
    delete prop;
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  }
  catch (...)
  {
    delete prop;
    std::cerr << "Error: unexpected exception\n";
    return 1;
  }
  delete prop;
  return 0;
}
