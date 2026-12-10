#include "grt-lss.hpp"
#include <limits>
#include <stdexcept>

pingol::GrtLss::GrtLss():
  count_(0),
  seen_(0),
  prev_prev_(0),
  prev_(0)
{}

size_t pingol::GrtLss::result() const
{
  return count_;
}

void pingol::GrtLss::next(int current)
{
  if (seen_ >= 2)
  {
    if (prev_prev_ > prev_ && prev_ > current)
    {
      if (count_ == std::numeric_limits< size_t >::max())
      {
        throw std::overflow_error("Sequence counter overflow");
      }
      ++count_;
    }
  }

  prev_prev_ = prev_;
  prev_ = current;
  if (seen_ < 2)
  {
    ++seen_;
  }
}
