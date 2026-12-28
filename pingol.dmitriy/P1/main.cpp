#include <iostream>
#include <limits>
#include <stdexcept>

namespace pingol
{
  size_t countGrtLss(std::istream & in)
  {
    int prev = 0;
    int curr = 0;
    int next = 0;

    if (!(in >> prev) || prev == 0)
    {
      return 0;
    }

    if (!(in >> curr) || curr == 0)
    {
      return 0;
    }

    size_t count = 0;
    while ((in >> next) && (next != 0))
    {
      if (curr < prev && curr > next)
      {
        if (count == std::numeric_limits< size_t >::max())
        {
          throw std::overflow_error("Sequence counter overflow");
        }
        ++count;
      }
      prev = curr;
      curr = next;
    }

    return count;
  }
}

int main()
{
  size_t result = 0;
  try
  {
    result = pingol::countGrtLss(std::cin);
  }
  catch (const std::overflow_error & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  }

  if (!std::cin && !std::cin.eof())
  {
    std::cerr << "Error: invalid input\n";
    return 1;
  }

  std::cout << result << "\n";
  return 0;
}
