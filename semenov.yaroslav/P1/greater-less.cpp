#include "greater-less.hpp"
#include <limits>
#include <stdexcept>

void semenov::GreaterLess::next(int value)
{
  if (seen_ == 2 && older_ > previous_ && previous_ > value)
  {
    if (count_ == std::numeric_limits< std::size_t >::max())
    {
      throw std::overflow_error("Sequence count overflow");
    }
    ++count_;
  }
  if (seen_ < 2)
  {
    ++seen_;
  }
  older_ = previous_;
  previous_ = value;
}

std::size_t semenov::GreaterLess::result() const
{
  return count_;
}
