#ifndef CONSOLE_UI_HPP
#define CONSOLE_UI_HPP

#include <cstddef>
#include <iosfwd>
#include "database.hpp"

namespace himich
{
  class ConsoleUI
  {
  public:
    explicit ConsoleUI(const Database& database);
    void run(std::istream& in, std::ostream& out);

  private:
    const Database& database_;
    std::size_t top_;

    void show(std::ostream& out) const;
    void scrollUp();
    void scrollDown();
  };
}

#endif
