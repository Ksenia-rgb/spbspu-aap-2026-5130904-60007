#include <exception>
#include <iostream>

#include "sgn_chg_property.hpp"
#include "seq_property.hpp"

int main()
{
  brattsev::ISeqProperty* const prop = new brattsev::SgnChgProperty();
  try
  {
    int value = 0;
    while (std::cin >> value)
    {
      if (value == 0)
      {
        break;
      }
      (*prop)(value);
    }
    if (!std::cin.eof() && std::cin.fail())
    {
      std::cerr << "Error: invalid input\n";
      delete prop;
      return 1;
    }
    std::cout << (*prop)() << "\n";
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    delete prop;
    return 2;
  }
  delete prop;
  return 0;
}
