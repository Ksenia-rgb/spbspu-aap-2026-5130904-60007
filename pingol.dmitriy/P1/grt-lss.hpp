#ifndef GRT_LSS_HPP
#define GRT_LSS_HPP

#include "iseq-property.hpp"

namespace pingol
{
  struct GrtLss final: public ISeqProperty
  {
    GrtLss();

  private:
    size_t count_;
    size_t seen_;
    int prev_prev_;
    int prev_;

    size_t result() const override;
    void next(int i) override;
  };
}

#endif
