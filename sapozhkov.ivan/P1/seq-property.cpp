#include "seq-property.hpp"

size_t sapozhkov::ISeqProperty::operator()() const
{
  return result();
}

void sapozhkov::ISeqProperty::operator()(int value)
{
  next(value);
}
