#include "div-rem.hpp"
#include <stdexcept>

sapozhkov::DivRem::DivRem():
  counter_(),
  previous_(0),
  result_(0)
{}

void sapozhkov::DivRem::operator()(int next)
{
  if (counter_() != 0 && (previous_ == -1 || next % previous_ == 0))
  {
    ++result_;
  }
  previous_ = next;
  counter_(next);
}

size_t sapozhkov::DivRem::operator()() const
{
  if (counter_() < 2)
  {
    throw std::logic_error("Not enough data");
  }
  return result_;
}
