#include <iostream>
#include <stdexcept>
#include "div-rem.hpp"

int main()
{
  const int not_enough_code = 2;
  sapozhkov::DivRem div_rem;
  int value = 0;
  while ((std::cin >> value) && (value != 0))
  {
    div_rem(value);
  }
  if (!std::cin)
  {
    std::cerr << "Incorrect input" << '\n';
    return 1;
  }
  try
  {
    std::cout << div_rem() << '\n';
  }
  catch (const std::logic_error& e)
  {
    std::cerr << e.what() << '\n';
    return not_enough_code;
  }
  return 0;
}
