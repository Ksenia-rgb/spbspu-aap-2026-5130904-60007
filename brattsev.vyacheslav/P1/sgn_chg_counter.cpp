#include "sgn_chg_counter.hpp"

namespace
{
  constexpr int POSITIVE_SIGN = 1;
  constexpr int NEGATIVE_SIGN = -1;
}

brattsev::SgnChgCounter::SgnChgCounter():
  has_prev_(false),
  prev_sign_(0),
  changes_(0)
{}

void brattsev::SgnChgCounter::operator()(int value)
{
  if (value == 0)
  {
    return;
  }
  const int sign = (value > 0) ? POSITIVE_SIGN : NEGATIVE_SIGN;
  if (has_prev_ && sign != prev_sign_)
  {
    ++changes_;
  }
  prev_sign_ = sign;
  has_prev_ = true;
}

std::size_t brattsev::SgnChgCounter::operator()() const
{
  return changes_;
}
