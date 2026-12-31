#ifndef SGN_CHG_COUNTER_HPP
#define SGN_CHG_COUNTER_HPP

#include <cstddef>

namespace brattsev
{
  class SgnChgCounter
  {
  public:
    SgnChgCounter();
    void operator()(int value);
    std::size_t operator()() const;

  private:
    bool has_prev_;
    int prev_sign_;
    std::size_t changes_;
  };
}

#endif
