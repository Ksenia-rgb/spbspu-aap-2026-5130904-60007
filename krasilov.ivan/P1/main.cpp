#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace
{
  const int end_marker{0};
  const std::size_t zero_count{0};
  const std::size_t min_seq_len{2};
}

struct ISeqProperty
{
  std::size_t operator()() const
  {
    return result();
  }

  void operator()(int i)
  {
    next(i);
  }

  virtual ~ISeqProperty() = default;

private:
  virtual std::size_t result() const = 0;
  virtual void next(int i) = 0;
};

class IncSeqCounter: public ISeqProperty
{
public:
  IncSeqCounter():
    count_{zero_count},
    total_seen_{zero_count},
    prev_{end_marker}
  {
  }

private:
  std::size_t count_;
  std::size_t total_seen_;
  int prev_;

  std::size_t result() const override
  {
    if (total_seen_ < min_seq_len)
    {
      throw std::underflow_error("Sequence is too short for INC-SEQ");
    }
    return count_;
  }

  void next(int i) override
  {
    if (total_seen_ > zero_count && i > prev_)
    {
      ++count_;
    }
    prev_ = i;
    ++total_seen_;
  }
};

void free_props(ISeqProperty* const* props, std::size_t n)
{
  if (!props)
  {
    return;
  }
  for (std::size_t i{zero_count}; i < n; ++i)
  {
    delete props[i];
  }
}

int main()
{
  const std::size_t prop_count{1};
  ISeqProperty* props[prop_count]{nullptr};

  try
  {
    props[zero_count] = new IncSeqCounter();
  }
  catch (const std::exception& e)
  {
    std::cerr << "Cannot create property: " << e.what() << "\n";
    free_props(props, prop_count);
    return 1;
  }

  ISeqProperty& inc_seq{*props[zero_count]};
  int value{end_marker};
  bool found_zero{false};

  while (std::cin >> value)
  {
    if (value == end_marker)
    {
      found_zero = true;
      break;
    }
    inc_seq(value);
  }

  if (!found_zero)
  {
    std::cerr << "Invalid input sequence\n";
    free_props(props, prop_count);
    return 1;
  }

  std::size_t answer{zero_count};
  bool has_error{false};

  try
  {
    answer = inc_seq();
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    has_error = true;
  }

  std::cout << answer << "\n";
  free_props(props, prop_count);

  if (has_error)
  {
    return 2;
  }
  return 0;
}
