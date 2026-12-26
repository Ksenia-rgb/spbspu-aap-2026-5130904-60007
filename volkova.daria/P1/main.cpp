#include <iostream>
#include <stdexcept>

namespace volkova
{
  class ISeqProperty
  {
  public:
    size_t operator()() const
    {
      return result();
    }

    void operator()(int value)
    {
      next(value);
    }

    virtual ~ISeqProperty() = default;

  private:
    virtual size_t result() const = 0;
    virtual void next(int value) = 0;
  };

  class DivRemCounter: public ISeqProperty
  {
  public:
    DivRemCounter():
      prev_(0),
      count_(0),
      has_prev_(false)
    {}

  private:
    size_t result() const override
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

    void next(int value) override
    {
      if (has_prev_)
      {
        if (prev_ != 0 && value % prev_ == 0)
        {
          ++count_;
        }
      }
      prev_ = value;
      has_prev_ = true;
    }

    int prev_;
    size_t count_;
    bool has_prev_;
  };
}

int main()
{
  volkova::ISeqProperty* const prop = new volkova::DivRemCounter();
  int value = 0;

  try
  {
    while (std::cin >> value && value != 0)
    {
      (*prop)(value);
    }

    std::cout << (*prop)() << "\n";
  }
  catch (const std::exception&)
  {
    delete prop;
    return 2;
  }

  delete prop;
  return 0;
}
