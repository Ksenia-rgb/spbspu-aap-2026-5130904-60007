#ifndef SIGN_COUNTER_HPP
#define SIGN_COUNTER_HPP

#include <cstddef>

namespace shibaev {
  class SignCounter {
  public:
    SignCounter();
    void operator()(int value);
    std::size_t operator()() const;
  private:
    int last_sign_;
    std::size_t count_;
  };
}

#endif
