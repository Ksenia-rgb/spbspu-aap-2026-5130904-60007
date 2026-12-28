#include "iseq-property.hpp"

std::size_t pingol::ISeqProperty::operator()() const
{
  return doResult();
}

void pingol::ISeqProperty::operator()(int val)
{
  doNext(val);
}
