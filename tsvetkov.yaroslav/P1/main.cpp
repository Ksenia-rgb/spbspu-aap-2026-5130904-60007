#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace tsvetkov
{
  struct ISeqProperty
  {
    int operator()() const
    {
      return result();
    }

    void operator()(int i)
    {
      next(i);
    }

    virtual ~ISeqProperty() = default;

  private:
    virtual int result() const = 0;
    virtual void next(int i) = 0;
  };

  struct Max: ISeqProperty
  {
    int value = 0;
    bool ready = false;

  private:
    int result() const override
    {
      if (!ready)
      {
        throw std::logic_error("Последовательность пуста");
      }
      return value;
    }

    void next(int i) override
    {
      if (!ready || i > value)
      {
        value = i;
        ready = true;
      }
    }
  };

  struct SubMax: ISeqProperty
  {
    Max max;
    int value = 0;
    bool ready = false;

  private:
    int result() const override
    {
      if (!ready)
      {
        throw std::logic_error("Последовательность слишком короткая");
      }
      return value;
    }

    void next(int i) override
    {
      if (!max.ready)
      {
        max(i);
      }
      else if (i > max.value)
      {
        value = max.value;
        ready = true;
        max(i);
      }
      else if (!ready || i > value)
      {
        value = i;
        ready = true;
      }
    }
  };
}

int main()
{
  tsvetkov::SubMax sub_max;
  constexpr std::size_t n = 1;
  tsvetkov::ISeqProperty* const props[n] = {&sub_max};

  int value = 0;
  while ((std::cin >> value) && (value != 0))
  {
    for (std::size_t i = 0; i < n; i++)
    {
      (*props[i])(value);
    }
  }
  if (!std::cin)
  {
    std::cerr << "Некорректные входные данные\n";
    return 1;
  }

  int code = 0;
  for (std::size_t i = 0; i < n; i++)
  {
    try
    {
      std::cout << (*props[i])() << "\n";
    }
    catch (const std::logic_error& e)
    {
      std::cerr << e.what() << "\n";
      code = 2;
    }
  }
  return code;
}
