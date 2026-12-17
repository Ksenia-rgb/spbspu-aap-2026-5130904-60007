#include "seq-counter.hpp"

sapozhkov::SeqCounter::SeqCounter():
  count_(0)
{}

void sapozhkov::SeqCounter::operator()(int)
{
  ++count_;
}

size_t sapozhkov::SeqCounter::operator()() const
{
  return count_;
}
