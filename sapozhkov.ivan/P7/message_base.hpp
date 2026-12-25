#ifndef MESSAGE_BASE_HPP
#define MESSAGE_BASE_HPP
#include <cstddef>

namespace sapozhkov
{
  struct message_t
  {
    const char* text;
    bool mine;
  };

  struct line_t
  {
    const char* begin;
    size_t length;
    bool mine;
  };

  class MessageBase
  {
  public:
    MessageBase();
    MessageBase(const message_t* messages, size_t count);
    size_t lineCount() const noexcept;
    const line_t& line(size_t index) const;
  private:
    static const size_t capacity = 128;
    line_t lines_[capacity];
    size_t count_;
    void addMessage(const message_t& message);
  };
}

#endif
