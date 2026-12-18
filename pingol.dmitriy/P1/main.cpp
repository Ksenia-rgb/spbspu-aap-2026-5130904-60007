#include <cstddef>
#include <cstdio>
#include <iostream>

namespace pingol
{
  bool isDelimiter(int ch)
  {
    return ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r' || ch == '\v' || ch == '\f';
  }
}

int main()
{
  using namespace pingol;

  int prev2 = 0;
  int prev1 = 0;
  int curr = 0;
  std::size_t count_nums = 0;
  std::size_t grt_lss_count = 0;
  bool has_zero = false;

  while (std::cin >> curr)
  {
    const int next_char = std::cin.peek();
    if (next_char != EOF && !isDelimiter(next_char))
    {
      std::cerr << "Error: invalid input format\n";
      return 1;
    }

    if (curr == 0)
    {
      has_zero = true;
      break;
    }

    if (count_nums >= 2)
    {
      if (prev2 > prev1 && prev1 > curr)
      {
        ++grt_lss_count;
      }
    }

    prev2 = prev1;
    prev1 = curr;
    ++count_nums;
  }

  if (!has_zero)
  {
    std::cerr << "Error: invalid sequence or missing terminating zero\n";
    return 1;
  }

  std::cout << grt_lss_count << "\n";
  return 0;
}
