#include "seq_property.hpp"

std::size_t brattsev::ISeqProperty::operator()() const
{
  return result();
}

void brattsev::ISeqProperty::operator()(int value)
{
  next(value);
}
