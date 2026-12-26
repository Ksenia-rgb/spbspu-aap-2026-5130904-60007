#include <cstddef>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace kugushev
{
  class Prop
  {
  public:
    virtual ~Prop() = default;
    virtual void operator()(int current) = 0;
    virtual std::size_t operator()() const = 0;
  };

  class Run final: public Prop
  {
  public:
    void operator()(int current) override;
    std::size_t operator()() const noexcept override;

  private:
    std::size_t run_ = 0;
    std::size_t max_run_ = 0;
  };

  int process(std::istream& input, Prop& property);
}

int main()
{
  kugushev::Run even_run;
  return kugushev::process(std::cin, even_run);
}

int kugushev::process(std::istream& input, Prop& property)
{
  int current = 0;
  try
  {
    while (input >> current && current != 0)
    {
      property(current);
    }
    if (!input)
    {
      std::cerr << "Incorrect data\n";
      return 1;
    }
    std::cout << property() << '\n';
  }
  catch (const std::exception&)
  {
    std::cerr << "Cannot calculate EVN-CNT\n";
    return 2;
  }
  return 0;
}

void kugushev::Run::operator()(int current)
{
  if (current % 2 != 0)
  {
    run_ = 0;
    return;
  }

  if (run_ == std::numeric_limits< std::size_t >::max())
  {
    throw std::runtime_error("Too many numbers");
  }

  ++run_;
  if (run_ > max_run_)
  {
    max_run_ = run_;
  }
}

std::size_t kugushev::Run::operator()() const noexcept
{
  return max_run_;
}
