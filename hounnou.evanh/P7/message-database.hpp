#ifndef MESSAGE_DATABASE_HPP
#define MESSAGE_DATABASE_HPP

#include <string>

namespace messenger {
  struct Message {
    std::string text;
    bool isMine;
  };

  class MessageDatabase {
  public:
    MessageDatabase();

    bool addMessage(const std::string& text, bool isMine);
    int getLineCount() const;
    bool getLineAt(int lineIndex, std::string& line, bool& isMine) const;

  private:
    static const int maxMessages = 10;

    Message messages_[maxMessages];
    int messageCount_;
  };
}

#endif
