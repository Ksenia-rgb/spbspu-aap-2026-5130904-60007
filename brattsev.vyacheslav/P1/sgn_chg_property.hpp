#ifndef SGN_CHG_PROPERTY_HPP
#define SGN_CHG_PROPERTY_HPP

#include <cstddef>

#include "seq_property.hpp"

namespace brattsev
{
  class SgnChgProperty: public ISeqProperty
  {
  public:
    SgnChgProperty();

  private:
    std::size_t result() const override;
    void next(int value) override;

    bool has_prev_;
    int prev_sign_;
    std::size_t changes_;
  };
}

#endif
