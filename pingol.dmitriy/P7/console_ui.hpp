#ifndef CONSOLE_UI_HPP
#define CONSOLE_UI_HPP

#include <cstddef>
#include <ostream>
#include "message_db.hpp"

namespace pingol
{
  class ConsoleUi
  {
  public:
    ConsoleUi(const MessageDb & db, std::size_t window_size);

    void scrollUp();
    void scrollDown();
    void render(std::ostream & out) const;

  private:
    const MessageDb & db_;
    std::size_t window_size_;
    std::size_t top_index_;
  };
}

#endif
