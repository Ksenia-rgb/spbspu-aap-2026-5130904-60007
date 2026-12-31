#include "sequence-property.hpp"
#include <istream>

void semenov::SequenceProperty::operator()(int value)
{
  next(value);
}

std::size_t semenov::SequenceProperty::operator()() const
{
  return result();
}

std::istream& semenov::readSequence(std::istream& input, SequenceProperty& property)
{
  int value = 0;
  while (input >> value && value != 0)
  {
    property(value);
  }
  return input;
}
