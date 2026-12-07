#include <cstddef>
#include <iostream>

int main()
{
  int curr = 0;
  int prev = 0;
  std::size_t curLen = 0;
  std::size_t maxLen = 0;

  while (std::cin >> curr)
  {
    if (curr == 0)
    {
      std::cout << maxLen << '\n';
      return 0;
    }

    if (curLen != 0 && curr <= prev)
    {
      ++curLen;
    }
    else
    {
      curLen = 1;
    }

    if (curLen > maxLen)
    {
      maxLen = curLen;
    }
    prev = curr;
  }

  std::cerr << "Incorrect input\n";
  return 1;
}
