#include "grt-lss.hpp"
#include <limits>
#include <stdexcept>

pingol::GrtLss::GrtLss():
  count_(0),
  seen_(0),
  prev_prev_(0),
  prev_(0)
{}

std::size_t pingol::GrtLss::doResult() const
{
  return count_;
}

void pingol::GrtLss::doNext(int val)
{
  if (seen_ >= 2 && prev_ < prev_prev_ && prev_ > val)
  {
    if (count_ == std::numeric_limits< std::size_t >::max())
    {
      throw std::overflow_error("Sequence counter overflow");
    }
    ++count_;
  }
  prev_prev_ = prev_;
  prev_ = val;
  if (seen_ < 2)
  {
    ++seen_;
  }
}
