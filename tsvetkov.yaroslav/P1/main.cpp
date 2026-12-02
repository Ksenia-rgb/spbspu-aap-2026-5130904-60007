#include <iostream>
#include <stdexcept>

namespace tsvetkov
{
  struct Max
  {
    int value;
    bool has_value;

    Max():
      value(0),
      has_value(false)
    {}

    void operator()(int next)
    {
      if (!has_value || next > value)
      {
        value = next;
        has_value = true;
      }
    }

    int operator()() const
    {
      if (!has_value)
      {
        throw std::logic_error("Последовательность пуста");
      }
      return value;
    }
  };

  struct SubMax
  {
    Max max;
    int value;
    bool has_value;

    SubMax():
      value(0),
      has_value(false)
    {}

    void operator()(int next)
    {
      if (!max.has_value)
      {
        max(next);
      }
      else if (next > max.value)
      {
        value = max.value;
        has_value = true;
        max(next);
      }
      else if (!has_value || next > value)
      {
        value = next;
        has_value = true;
      }
    }

    int operator()() const
    {
      if (!has_value)
      {
        throw std::logic_error("Последовательность слишком короткая");
      }
      return value;
    }
  };
}

int main()
{
  tsvetkov::SubMax sub_max;
  int value = 0;
  while ((std::cin >> value) && (value != 0))
  {
    sub_max(value);
  }
  if (!std::cin)
  {
    std::cerr << "Некорректные входные данные\n";
    return 1;
  }
  try
  {
    std::cout << sub_max() << "\n";
  }
  catch (const std::logic_error& e)
  {
    std::cerr << e.what() << "\n";
    return 2;
  }
  return 0;
}
