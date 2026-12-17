#include "div-rem.hpp"
#include <stdexcept>

sapozhkov::DivRem::DivRem():
  counter_(),
  previous_(0),
  result_(0)
{}

void sapozhkov::DivRem::next(int value)
{
  if (counter_() != 0 && (previous_ == -1 || value % previous_ == 0))
  {
    ++result_;
  }
  previous_ = value;
  counter_(value);
}

size_t sapozhkov::DivRem::result() const
{
  if (counter_() < 2)
  {
    throw std::logic_error("Not enough data");
  }
  return result_;
}
