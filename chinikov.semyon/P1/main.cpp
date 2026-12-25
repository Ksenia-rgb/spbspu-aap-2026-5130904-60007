#include <iostream>

namespace chinikov
{
  struct SequenceCounter
  {
    SequenceCounter();
    void operator()(int next);
    size_t operator()() const;

  private:
    size_t count_;
    int max_;
  };

  void findCntMax(int& exit_code);
}

int main()
{
  int exit_code = 0;
  chinikov::findCntMax(exit_code);

  if (exit_code == 1)
  {
    std::cerr << "Input data cannot be identified" << "\n";
    return 1;
  }
  else if (exit_code == 2)
  {
    return 2;
  }
  else
  {
    return 0;
  }
}

chinikov::SequenceCounter::SequenceCounter():
  count_{0},
  max_{0}
{}

void chinikov::SequenceCounter::operator()(int next)
{
  if (count_ == 0 || next > max_)
  {
    max_ = next;
    count_ = 1;
  }
  else if (next == max_)
  {
    count_++;
  }
}

size_t chinikov::SequenceCounter::operator()() const
{
  return count_;
}

void chinikov::findCntMax(int& exit_code)
{
  SequenceCounter counter;
  int i = 0;

  while ((std::cin >> i) && (i != 0))
  {
    counter(i);
  }

  if (std::cin.fail() && !std::cin.eof())
  {
    exit_code = 1;
    return;
  }

  if (counter() == 0)
  {
    if (std::cin.eof())
    {
      exit_code = 1;
      return;
    }
    std::cerr << "Error: not enough numbers" << "\n";
    exit_code = 2;
    return;
  }
  std::cout << counter() << "\n";
}
