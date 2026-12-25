#include "sgn_chg_property.hpp"

namespace
{
  constexpr int POSITIVE_SIGN = 1;
  constexpr int NEGATIVE_SIGN = -1;
}

brattsev::SgnChgProperty::SgnChgProperty():
  has_prev_(false),
  prev_sign_(0),
  changes_(0)
{}

std::size_t brattsev::SgnChgProperty::result() const
{
  return changes_;
}

void brattsev::SgnChgProperty::next(int value)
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
