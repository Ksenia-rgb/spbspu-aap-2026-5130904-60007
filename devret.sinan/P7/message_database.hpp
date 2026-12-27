#ifndef MESSAGE_DATABASE_HPP
#define MESSAGE_DATABASE_HPP

#include <cstddef>
#include <string>

namespace devret
{
  struct Message
  {
    const char *text;
    bool is_mine;
  };

  struct Line
  {
    std::string text;
    bool is_mine;
  };

  class MessageDatabase
  {
  public:
    MessageDatabase();
    size_t lineCount() const;
    bool getLine(size_t index, Line &line) const;

  private:
    const Message *messages_;
    size_t message_count_;
    size_t line_count_;
  };
}

#endif
