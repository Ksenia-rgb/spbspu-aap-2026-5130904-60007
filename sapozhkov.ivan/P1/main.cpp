#include <iostream>
#include <cstddef>
#include <new>
#include <stdexcept>
#include "div-rem.hpp"
#include "seq-property.hpp"

namespace sapozhkov
{
  void destroy(ISeqProperty** props, size_t count);
}

int main()
{
  const size_t count = 1;
  const int not_enough_code = 2;
  sapozhkov::ISeqProperty* props[count] = {};
  try
  {
    props[0] = new sapozhkov::DivRem();
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Not enough memory" << '\n';
    return 1;
  }
  int value = 0;
  while ((std::cin >> value) && (value != 0))
  {
    for (size_t i = 0; i < count; ++i)
    {
      (*props[i])(value);
    }
  }
  if (!std::cin)
  {
    std::cerr << "Incorrect input" << '\n';
    sapozhkov::destroy(props, count);
    return 1;
  }
  int code = 0;
  for (size_t i = 0; i < count; ++i)
  {
    try
    {
      std::cout << (*props[i])() << '\n';
    }
    catch (const std::logic_error& e)
    {
      std::cerr << e.what() << '\n';
      code = not_enough_code;
    }
  }
  sapozhkov::destroy(props, count);
  return code;
}

void sapozhkov::destroy(ISeqProperty** props, size_t count)
{
  for (size_t i = 0; i < count; ++i)
  {
    delete props[i];
  }
}
