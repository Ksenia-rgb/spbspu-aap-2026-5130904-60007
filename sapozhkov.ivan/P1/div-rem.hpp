#ifndef DIV_REM_HPP
#define DIV_REM_HPP
#include <cstddef>
#include "seq-counter.hpp"

namespace sapozhkov
{
  class DivRem
  {
  public:
    DivRem();
    void operator()(int next);
    size_t operator()() const;
  private:
    SeqCounter counter_;
    int previous_;
    size_t result_;
  };
}

#endif
