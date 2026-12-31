#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <cstddef>
#include <string>

namespace himich
{
  struct Line
  {
    std::string text;
    bool is_mine;
  };

  class Database
  {
  public:
    std::size_t getLineCount() const;
    Line getLine(std::size_t index) const;
  };
}

#endif
