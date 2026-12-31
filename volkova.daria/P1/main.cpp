#include <iostream>
#include <stdexcept>

namespace volkova
{
  class DivRemCounter
  {
  public:
    DivRemCounter():
      prev_(0),
      count_(0),
      has_prev_(false)
    {}

    void operator()(int next)
    {
      if (has_prev_)
      {
        if (prev_ != 0 && next % prev_ == 0)
        {
          ++count_;
        }
      }
      prev_ = next;
      has_prev_ = true;
    }

    size_t operator()() const
    {
      if (!has_prev_)
      {
        throw std::logic_error("Sequence is empty");
      }
      if (count_ == 0)
      {
        throw std::logic_error("No elements divisible by previous");
      }
      return count_;
    }

  private:
    int prev_;
    size_t count_;
    bool has_prev_;
  };
}

int main()
{
  volkova::DivRemCounter counter;
  int value = 0;

  while (std::cin >> value && value != 0)
  {
    counter(value);
  }

  try
  {
    std::cout << counter() << "\n";
  }
  catch (const std::exception &)
  {
    return 2;
  }

  return 0;
}
