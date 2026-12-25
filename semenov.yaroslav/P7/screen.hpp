#ifndef SCREEN_HPP
#define SCREEN_HPP

#include <cstddef>
#include "chat.hpp"

namespace semenov
{
  class Screen
  {
  public:
    explicit Screen(const Chat& chat);
    void show() const;
    void scrollUp();
    void scrollDown();

  private:
    static constexpr std::size_t HEIGHT = 6;
    const Chat& chat_;
    std::size_t total_;
    std::size_t first_;
  };
}

#endif
