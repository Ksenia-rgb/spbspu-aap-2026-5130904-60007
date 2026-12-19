#ifndef MESSAGE_DATABASE_HPP
#define MESSAGE_DATABASE_HPP

#include <cstddef>

namespace krasilov
{
  struct Line
  {
    bool mine;
    const char* text;
    std::size_t length;
  };

  class MessageDatabase
  {
  public:
    static std::size_t lineCount() noexcept;
    static const Line& at(std::size_t index);
  };
}

#endif
