#ifndef CONSOLE_UI_HPP
#define CONSOLE_UI_HPP

#include <cstddef>
#include <iosfwd>

#include "message_db.hpp"

namespace messenger
{
  class ConsoleUi
  {
  public:
    explicit ConsoleUi(const MessageDatabase& db);

    void show(std::ostream& out) const;
    void scrollUp();
    void scrollDown();
    void run(std::istream& in, std::ostream& out);

  private:
    const MessageDatabase& db_;
    std::size_t top_line_;
  };
}

#endif