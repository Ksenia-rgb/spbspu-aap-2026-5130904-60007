#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace pingol
{
  struct GrtLssCounter
  {
    GrtLssCounter():
      count_(0),
      seen_(0),
      prev_prev_(0),
      prev_(0)
    {}

    void operator()(int next)
    {
      if (seen_ >= 2 && prev_ < prev_prev_ && prev_ > next)
      {
        if (count_ == std::numeric_limits< std::size_t >::max())
        {
          throw std::overflow_error("Sequence counter overflow");
        }
        ++count_;
      }

      prev_prev_ = prev_;
      prev_ = next;
      if (seen_ < 2)
      {
        ++seen_;
      }
    }

    std::size_t operator()() const noexcept
    {
      return count_;
    }

  private:
    std::size_t count_;
    std::size_t seen_;
    int prev_prev_;
    int prev_;
  };
}

int main()
{
  pingol::GrtLssCounter counter;
  int value = 0;

  try
  {
    while ((std::cin >> value) && (value != 0))
    {
      counter(value);
    }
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

  std::cout << counter() << "\n";
  return 0;
}
