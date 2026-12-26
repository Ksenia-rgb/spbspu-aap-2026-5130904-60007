#ifndef MESSAGE_DATABASE_HPP
#define MESSAGE_DATABASE_HPP

#include <string>

namespace messenger {
  struct Message {
    std::string text;
    bool is_mine;
  };

  class MessageDatabase {
  public:
    MessageDatabase();

    bool addMessage(const std::string& text, bool is_mine);
    int getLineCount() const;
    bool getLineAt(int line_index, std::string& line, bool& is_mine) const;

  private:
    static const int max_messages = 10;

    Message messages_[max_messages];
    int message_count_;
  };
}

#endif
