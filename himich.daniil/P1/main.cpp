#include <iostream>
#include <stdexcept>
#include <cstddef>

struct MaxValue
{
  MaxValue();
  void operator()(int next);
  int operator()() const;
  bool empty() const;
private:
  int max_;
  bool has_elements_;
};

MaxValue::MaxValue():
  max_(0),
  has_elements_(false)
{}

void MaxValue::operator()(int next)
{
  if (!has_elements_ || (next > max_))
  {
    max_ = next;
    has_elements_ = true;
  }
}

int MaxValue::operator()() const
{
  if (!has_elements_)
  {
    throw std::logic_error("Sequence is too short");
  }
  return max_;
}

bool MaxValue::empty() const
{
  return !has_elements_;
}

struct CountAfterMax
{
  CountAfterMax();
  void operator()(int next);
  size_t operator()() const;
private:
  MaxValue max_;
  size_t count_;
};

CountAfterMax::CountAfterMax():
  max_(),
  count_(0)
{}

void CountAfterMax::operator()(int next)
{
  if (max_.empty() || (next > max_()))
  {
    max_(next);
    count_ = 0;
  }
  else
  {
    ++count_;
  }
}

size_t CountAfterMax::operator()() const
{
  if (max_.empty())
  {
    throw std::logic_error("Sequence is too short");
  }
  return count_;
}

int main()
{
  CountAfterMax counter;
  int number = 0;

  while ((std::cin >> number) && (number != 0))
  {
    counter(number);
  }

  if (std::cin.fail())
  {
    std::cerr << "Invalid input\n";
    return 1;
  }

  try
  {
    std::cout << counter() << '\n';
  }
  catch (const std::logic_error & e)
  {
    std::cerr << e.what() << '\n';
    return 2;
  }
  return 0;
}
