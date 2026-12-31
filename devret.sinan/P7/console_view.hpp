#ifndef CONSOLE_VIEW_HPP
#define CONSOLE_VIEW_HPP

#include <cstddef>
#include <iosfwd>

#include "message_database.hpp"

namespace devret
{
  const size_t window_size = 6;

  class ConsoleView
  {
  public:
    ConsoleView(const MessageDatabase &database, size_t window);
    void show(std::ostream &out) const;
    void scrollUp();
    void scrollDown();
    void run(std::istream &in, std::ostream &out);

  private:
    const MessageDatabase &database_;
    size_t window_;
    size_t top_;
  };
}

#endif
