#ifndef ISEQ_PROPERTY_HPP
#define ISEQ_PROPERTY_HPP

#include <cstddef>

namespace pingol
{
  struct ISeqProperty
  {
    size_t operator()() const;
    void operator()(int next);
    virtual ~ISeqProperty() = default;

  private:
    virtual size_t result() const = 0;
    virtual void next(int i) = 0;
  };
}

#endif
