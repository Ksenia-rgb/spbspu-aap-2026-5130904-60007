#ifndef MESSAGE_DB_HPP
#define MESSAGE_DB_HPP

#include <cstddef>
#include <string>

namespace messenger
{
  struct Message
  {
    std::string text;
    bool is_mine;
  };

  class MessageDatabase
  {
  public:
    MessageDatabase();

    std::size_t getMessageCount() const;
    const Message& getMessage(std::size_t index) const;
    std::size_t getLineCount() const;
    void getLine(std::size_t line_index, std::string& out_text, bool& out_is_mine) const;

  private:
    void addMessage(const std::string& text, bool is_mine);

    static constexpr std::size_t MAX_MESSAGES = 12;
    Message messages_[MAX_MESSAGES];
    std::size_t message_count_;
  };
}

#endif