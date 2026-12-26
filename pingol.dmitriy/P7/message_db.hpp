#ifndef MESSAGE_DB_HPP
#define MESSAGE_DB_HPP

#include <cstddef>

namespace pingol
{
  struct Message
  {
    bool is_mine;
    const char * text;
  };

  struct DisplayLine
  {
    bool is_mine;
    const char * begin;
    std::size_t length;
  };

  class MessageDb
  {
  public:
    MessageDb();
    ~MessageDb();

    MessageDb(const MessageDb &) = delete;
    MessageDb & operator=(const MessageDb &) = delete;

    std::size_t lineCount() const noexcept;
    const DisplayLine & getLine(std::size_t index) const noexcept;

  private:
    static constexpr std::size_t msg_count_ = 10;
    Message messages_[msg_count_];
    DisplayLine * lines_;
    std::size_t line_count_;

    void buildLines();
  };
}

#endif
