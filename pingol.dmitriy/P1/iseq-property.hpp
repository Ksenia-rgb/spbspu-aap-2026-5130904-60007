#ifndef ISEQ_PROPERTY_HPP
#define ISEQ_PROPERTY_HPP
#include <cstddef>
namespace pingol
{
  struct ISeqProperty
  {
    std::size_t operator()() const;
    void operator()(int val);
    virtual ~ISeqProperty() = default;
  private:
    virtual std::size_t doResult() const = 0;
    virtual void doNext(int val) = 0;
  };
}
#endif
