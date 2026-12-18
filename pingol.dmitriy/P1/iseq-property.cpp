#include "iseq-property.hpp"

size_t pingol::ISeqProperty::operator()() const
{
  return result();
}

void pingol::ISeqProperty::operator()(int next_val)
{
  next(next_val);
}
