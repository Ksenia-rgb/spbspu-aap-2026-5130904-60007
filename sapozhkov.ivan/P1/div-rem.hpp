#ifndef DIV_REM_HPP
#define DIV_REM_HPP
#include <cstddef>
#include "seq-counter.hpp"
#include "seq-property.hpp"

namespace sapozhkov
{
  class DivRem: public ISeqProperty
  {
  public:
    DivRem();
  private:
    SeqCounter counter_;
    int previous_;
    size_t result_;
    size_t result() const override;
    void next(int value) override;
  };
}

#endif
