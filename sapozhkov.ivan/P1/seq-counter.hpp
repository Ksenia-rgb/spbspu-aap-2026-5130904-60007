#ifndef SEQ_COUNTER_HPP
#define SEQ_COUNTER_HPP
#include <cstddef>

namespace sapozhkov
{
  class SeqCounter
  {
  public:
    SeqCounter();
    void operator()(int next);
    size_t operator()() const;
  private:
    size_t count_;
  };
}

#endif
