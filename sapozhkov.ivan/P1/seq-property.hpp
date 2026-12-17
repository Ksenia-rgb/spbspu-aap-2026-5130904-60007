#ifndef SEQ_PROPERTY_HPP
#define SEQ_PROPERTY_HPP
#include <cstddef>

namespace sapozhkov
{
  struct ISeqProperty
  {
    size_t operator()() const;
    void operator()(int value);
    virtual ~ISeqProperty() = default;
  private:
    virtual size_t result() const = 0;
    virtual void next(int value) = 0;
  };
}

#endif
