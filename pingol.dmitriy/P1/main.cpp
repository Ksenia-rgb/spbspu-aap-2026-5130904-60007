#include <iostream>
#include <stdexcept>
#include "grt-lss.hpp"

int main()
{
  pingol::ISeqProperty * prop = nullptr;
  try
  {
    prop = new pingol::GrtLss();
    pingol::ISeqProperty & grt_lss = *prop;

    int value = 0;
    bool has_zero_terminator = false;

    while (std::cin >> value)
    {
      if (value == 0)
      {
        has_zero_terminator = true;
        break;
      }
      grt_lss(value);
    }

    if (!has_zero_terminator)
    {
      delete prop;
      std::cerr << "Error: invalid sequence input\n";
      return 1;
    }

    std::cout << grt_lss() << "\n";
  }
  catch (const std::logic_error & e)
  {
    delete prop;
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  }
  catch (const std::exception & e)
  {
    delete prop;
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  delete prop;
  return 0;
}
