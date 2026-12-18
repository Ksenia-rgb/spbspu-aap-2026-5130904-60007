#include <cstddef>
#include <iostream>

int main()
{
  int curr = 0;
  int prev = 0;
  std::size_t cur_len = 0;
  std::size_t max_len = 0;

  while (std::cin >> curr)
  {
    if (curr == 0)
    {
      std::cout << max_len << '\n';
      return 0;
    }

    if (cur_len != 0 && curr <= prev)
    {
      ++cur_len;
    }
    else
    {
      cur_len = 1;
    }

    if (cur_len > max_len)
    {
      max_len = cur_len;
    }
    prev = curr;
  }

  std::cerr << "Incorrect input\n";
  return 1;
}
