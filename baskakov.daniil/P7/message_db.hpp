#ifndef MESSAGE_DB_HPP
#define MESSAGE_DB_HPP

#include <cstddef>

namespace baskakov {
  struct Message {
    bool is_mine;
    const char* text;
  };

  struct MessageLine {
    bool is_mine;
    const char* start;
    std::size_t length;
  };

  class MessageDb {
  public:
    MessageDb() noexcept;

    std::size_t lineCount() const noexcept;
    const MessageLine& getLine(std::size_t index) const;

  private:
    static constexpr std::size_t message_count = 10;
    static constexpr std::size_t max_lines = 64;
    static const Message messages[message_count];

    MessageLine lines_[max_lines];
    std::size_t line_count_;

    void appendMessage(const Message& message) noexcept;
  };
}

#endif
