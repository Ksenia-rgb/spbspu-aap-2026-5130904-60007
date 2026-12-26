#ifndef GRT_LSS_HPP
#define GRT_LSS_HPP

#include "iseq-property.hpp"

namespace pingol
{
  struct GrtLss final: public ISeqProperty
  {
    GrtLss();
  private:
    std::size_t count_;
    std::size_t seen_;
    int prev_prev_;
    int prev_;

    std::size_t doResult() const override;
    void doNext(int val) override;
  };
}
#endif
