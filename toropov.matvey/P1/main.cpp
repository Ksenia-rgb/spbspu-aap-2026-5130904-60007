#include <iostream>
#include <cstddef>

int main()
{
  int curr = 0;
  int prev = 0;
  std::size_t count = 0;
  std::size_t cur_len = 0;
  std::size_t max_len = 0;

  while ((std::cin >> curr) && (curr != 0))
  {
    if (count == 0)
    {
      cur_len = 0;
      max_len = 0;
    }
    else
    {
      if (curr < prev)
      {
        ++cur_len;
      }
      else
      {
        cur_len = 0;
      }

      if (cur_len > max_len)
      {
        max_len = cur_len;
      }
    }

    prev = curr;
    ++count;
  }

  if (std::cin.fail() && !std::cin.eof())
  {
    std::cerr << "Incorrect input\n";
    return 1;
  }

  if (count == 0)
  {
    std::cerr << "Not enough data\n";
    return 2;
  }

  std::cout << max_len << '\n';
  return 0;
}